#include "FlexLayout.h"
#include "BoxModel.h"
namespace layout
{
namespace
{
struct FlexItem
{
    Item item;
    float basis, main, cross, mainMargin, crossMargin, minimum, maximum;
    bool frozen = false;
};
struct Line
{
    std::vector<FlexItem> items;
    float main = 0, cross = 0;
};
struct Spacing
{
    float offset, gap;
};
Spacing distribute(Align align, float free, size_t count, float gap)
{
    free = std::max(0.f, free);
    if (align == Align::Center)
        return {free / 2, gap};
    if (align == Align::End)
        return {free, gap};
    if (align == Align::Between && count > 1)
        return {0, gap + free / (count - 1)};
    if (align == Align::Around && count)
        return {free / (2 * count), gap + free / count};
    if (align == Align::Evenly)
        return {free / (count + 1), gap + free / (count + 1)};
    return {0, gap};
}
// Freeze constrained items, then redistribute the remaining space.
void flexLine(Line &line, float extent, float gap)
{
    float room = extent - gap * (line.items.size() - 1);
    for (auto &i : line.items)
        room -= i.mainMargin;
    for (;;)
    {
        float free = room;
        for (auto &i : line.items)
            free -= i.frozen ? i.main : i.basis;
        auto weight = [free](const FlexItem &i) {
            auto &s = i.item.node.layoutStyle();
            return free >= 0 ? s.grow : s.shrink * i.basis;
        };
        float total = 0;
        for (auto &i : line.items)
            if (!i.frozen)
                total += weight(i);
        bool clamped = false;
        for (auto &i : line.items)
            if (!i.frozen)
            {
                float proposed = i.basis + (total > 0 ? free * weight(i) / total : 0);
                i.main = std::clamp(proposed, i.minimum, i.maximum);
                if (i.main != proposed)
                {
                    i.frozen = true;
                    clamped = true;
                }
            }
        if (!clamped)
            break;
    }
    line.main = gap * (line.items.size() - 1);
    for (auto &i : line.items)
        line.main += i.main + i.mainMargin;
}
Size flex(LayoutNode &node, LayoutConstraints a, const Rect *bounds, LayoutContext &ctx)
{
    auto &s = node.layoutStyle();
    bool row = s.row;
    float main = row ? a.width : a.height, cross = row ? a.height : a.width;
    float gap = row ? s.columnGap : s.rowGap, lineGap = row ? s.rowGap : s.columnGap;
    std::vector<Line> lines;
    for (auto child : node.getChildren())
        if (inFlow(*child))
        {
            auto item = measureItem(*child, a, ctx);
            auto &cs = child->layoutStyle();
            float basis = cs.basis.resolve(main, row ? item.size.width : item.size.height);
            float margin = row ? item.margin.horizontal() : item.margin.vertical();
            float crossMargin = row ? item.margin.vertical() : item.margin.horizontal();
            float minimum = std::max(0.f, (row ? cs.minWidth : cs.minHeight).resolve(main));
            float maximum = std::max(minimum, (row ? cs.maxWidth : cs.maxHeight).resolve(main, unbounded));
            float hypothetical = std::clamp(basis, minimum, maximum);
            if (lines.empty() || (s.wrap && lines.back().main + gap + hypothetical + margin > main))
                lines.emplace_back();
            auto &line = lines.back();
            line.main += hypothetical + margin + (line.items.empty() ? 0 : gap);
            float naturalCross = row ? item.size.height : item.size.width;
            line.cross = std::max(line.cross, naturalCross + crossMargin);
            line.items.push_back(
                {item, basis, hypothetical, naturalCross, margin, crossMargin, minimum, maximum});
        }
    float totalCross = 0, naturalMain = 0;
    for (auto &line : lines)
    {
        naturalMain = std::max(naturalMain, line.main);
        if (std::isfinite(main))
        {
            flexLine(line, main, gap);
            line.cross = 0;
            for (auto &item : line.items)
            {
                const auto &childStyle = item.item.node.layoutStyle();
                const float measuredMain = row ? item.item.size.width : item.item.size.height;
                if (item.main != measuredMain &&
                    (row ? childStyle.height : childStyle.width).unit == Length::Auto)
                {
                    // The assigned main size can change wrapping and therefore the cross size.
                    auto constrained = a;
                    if (row)
                    {
                        constrained.width = item.main;
                        constrained.exactWidth = true;
                    }
                    else
                    {
                        constrained.height = item.main;
                        constrained.exactHeight = true;
                    }
                    const Size resized = ctx.engine.measure(item.item.node, constrained, ctx);
                    item.cross = row ? resized.height : resized.width;
                }
                line.cross = std::max(line.cross, item.cross + item.crossMargin);
            }
        }
        totalCross += line.cross;
    }
    if (!lines.empty())
        totalCross += (lines.size() - 1) * lineGap;
    if (!bounds || lines.empty())
        return row ? Size{naturalMain, totalCross} : Size{totalCross, naturalMain};
    auto spacing = s.wrap ? distribute(s.content, cross - totalCross, lines.size(), lineGap) : Spacing{0, 0};
    float lineStart = spacing.offset;
    for (auto &line : lines)
    {
        if (!s.wrap)
            line.cross = cross;
        else if (s.content == Align::Stretch)
            line.cross += std::max(0.f, cross - totalCross) / lines.size();
        auto packing = distribute(s.justify, main - line.main, line.items.size(), gap);
        float cursor = packing.offset;
        for (auto &i : line.items)
        {
            auto &cs = i.item.node.layoutStyle();
            Align align = cs.self == Align::Auto ? s.items : cs.self;
            if (align == Align::Stretch && (row ? cs.height : cs.width).unit == Length::Auto)
                i.cross = limit(line.cross - i.crossMargin, row ? cs.minHeight : cs.minWidth,
                                row ? cs.maxHeight : cs.maxWidth, cross);
            float outerMain = i.main + i.mainMargin, outerCross = i.cross + i.crossMargin;
            float m = s.reverse ? main - cursor - outerMain : cursor;
            float c = (s.wrapReverse ? cross - lineStart - line.cross : lineStart) +
                      distribute(align, line.cross - outerCross, 1, 0).offset;
            placeItem(i.item,
                      {bounds->x + (row ? m : c), bounds->y + (row ? c : m), row ? outerMain : outerCross,
                       row ? outerCross : outerMain},
                      ctx);
            cursor += outerMain + packing.gap;
        }
        lineStart += line.cross + spacing.gap;
    }
    return {};
}
} // namespace
Size FlexLayout::measure(LayoutNode &n, LayoutConstraints a, LayoutContext &ctx) const
{
    return flex(n, a, nullptr, ctx);
}
void FlexLayout::arrange(LayoutNode &n, Rect r, LayoutContext &ctx) const
{
    flex(n, {r.width, r.height}, &r, ctx);
}
} // namespace layout

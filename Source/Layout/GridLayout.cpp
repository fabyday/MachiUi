#include "GridLayout.h"
#include "BoxModel.h"
namespace layout
{
namespace
{
Size grid(LayoutNode &node, LayoutConstraints a, const Rect *bounds, LayoutContext &ctx)
{
    auto &s = node.layoutStyle();
    unsigned columns = std::max(1u, s.columns);
    float gaps = (columns - 1) * s.columnGap;
    float track = std::max(0.f, (a.width - gaps) / columns);
    Size size;
    std::vector<Item> row;
    float rowHeight = 0;
    bool first = true;
    auto flush = [&] {
        if (!first)
            size.height += s.rowGap;
        if (bounds)
        {
            float x = bounds->x;
            for (const auto &item : row)
            {
                const auto &style = item.node.layoutStyle();
                placeItem(item,
                          {x, bounds->y + size.height,
                           style.width.unit == Length::Auto ? track : item.width(),
                           style.height.unit == Length::Auto ? rowHeight : item.height()},
                          ctx);
                x += track + s.columnGap;
            }
        }
        size.height += rowHeight;
        first = false;
        row.clear();
        rowHeight = 0;
    };
    for (auto child : node.getChildren())
        if (inFlow(*child))
        {
            auto item = measureItem(*child, {track, a.height}, ctx);
            size.width = std::max(size.width, item.width() * columns + gaps);
            rowHeight = std::max(rowHeight, item.height());
            row.push_back(item);
            if (row.size() == columns)
                flush();
        }
    if (!row.empty())
        flush();
    return size;
}
} // namespace
Size GridLayout::measure(LayoutNode &n, LayoutConstraints a, LayoutContext &c) const
{
    return grid(n, a, nullptr, c);
}
void GridLayout::arrange(LayoutNode &n, Rect r, LayoutContext &c) const
{
    grid(n, {r.width, r.height}, &r, c);
}
} // namespace layout

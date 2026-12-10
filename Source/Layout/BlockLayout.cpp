#include "BlockLayout.h"
#include "BoxModel.h"
namespace layout
{
Size BlockLayout::measure(LayoutNode &node, LayoutConstraints a, LayoutContext &ctx) const
{
    Size size;
    bool first = true;
    for (auto child : node.getChildren())
        if (inFlow(*child))
        {
            auto item = measureItem(*child, a, ctx);
            size.width = std::max(size.width, item.width());
            size.height += item.height() + (first ? 0 : node.layoutStyle().rowGap);
            first = false;
        }
    return size;
}
void BlockLayout::arrange(LayoutNode &node, Rect r, LayoutContext &ctx) const
{
    float y = r.y;
    for (auto child : node.getChildren())
        if (inFlow(*child))
        {
            auto item = measureItem(*child, {r.width, r.height}, ctx);
            const auto &s = child->layoutStyle();
            float width = s.width.unit == Length::Auto
                              ? limit(r.width - item.margin.horizontal(), s.minWidth, s.maxWidth, r.width) +
                                    item.margin.horizontal()
                              : item.width();
            placeItem(item, {r.x, y, width, item.height()}, ctx);
            y += item.height() + node.layoutStyle().rowGap;
        }
}
} // namespace layout

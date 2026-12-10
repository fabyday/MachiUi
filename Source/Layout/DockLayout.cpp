#include "DockLayout.h"
#include "BoxModel.h"
namespace layout
{
Size DockLayout::measure(LayoutNode &node, LayoutConstraints a, LayoutContext &ctx) const
{
    Size size, consumed;
    for (auto child : node.getChildren())
        if (inFlow(*child))
        {
            auto item = measureItem(*child, a, ctx);
            size.width = std::max(size.width, consumed.width + item.width());
            size.height = std::max(size.height, consumed.height + item.height());
            auto side = child->layoutStyle().dock;
            if (side == Side::Left || side == Side::Right)
                consumed.width += item.width();
            if (side == Side::Top || side == Side::Bottom)
                consumed.height += item.height();
        }
    return size;
}
void DockLayout::arrange(LayoutNode &node, Rect remaining, LayoutContext &ctx) const
{
    for (auto child : node.getChildren())
        if (inFlow(*child))
        {
            auto item = measureItem(*child, {remaining.width, remaining.height}, ctx);
            auto side = child->layoutStyle().dock;
            Rect box = remaining;
            if (side == Side::Left || side == Side::Right)
            {
                box.width = std::clamp(item.width(), 0.f, remaining.width);
                remaining.width -= box.width;
                if (side == Side::Left)
                    remaining.x += box.width;
                else
                    box.x += remaining.width;
            }
            if (side == Side::Top || side == Side::Bottom)
            {
                box.height = std::clamp(item.height(), 0.f, remaining.height);
                remaining.height -= box.height;
                if (side == Side::Top)
                    remaining.y += box.height;
                else
                    box.y += remaining.height;
            }
            placeItem(item, box, ctx);
        }
}
} // namespace layout

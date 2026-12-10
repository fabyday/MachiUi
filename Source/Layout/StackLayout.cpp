#include "StackLayout.h"
#include "BoxModel.h"
namespace layout
{
Size StackLayout::measure(LayoutNode &node, LayoutConstraints a, LayoutContext &ctx) const
{
    Size size;
    for (auto child : node.getChildren())
        if (inFlow(*child))
        {
            auto item = measureItem(*child, a, ctx);
            size.width = std::max(size.width, item.width());
            size.height = std::max(size.height, item.height());
        }
    return size;
}
void StackLayout::arrange(LayoutNode &node, Rect r, LayoutContext &ctx) const
{
    for (auto child : node.getChildren())
        if (inFlow(*child))
        {
            auto item = measureItem(*child, {r.width, r.height}, ctx);
            const auto &s = child->layoutStyle();
            placeItem(item,
                      {r.x, r.y, s.width.unit == Length::Auto ? r.width : item.width(),
                       s.height.unit == Length::Auto ? r.height : item.height()},
                      ctx);
        }
}
} // namespace layout

#include "BoxModel.h"
namespace layout
{
Insets resolveEdges(const Edges &e, float width)
{
    return {e.left.resolve(width), e.top.resolve(width), e.right.resolve(width), e.bottom.resolve(width)};
}
Rect inset(Rect r, Insets e)
{
    return {r.x + e.left, r.y + e.top, std::max(0.f, r.width - e.horizontal()),
            std::max(0.f, r.height - e.vertical())};
}
float limit(float v, Length min, Length max, float available)
{
    return std::max({0.f, min.resolve(available), std::min(v, max.resolve(available, unbounded))});
}
bool inFlow(const LayoutNode &child)
{
    const auto &s = child.layoutStyle();
    return !s.hidden && !s.absolute;
}
Item measureItem(LayoutNode &child, LayoutConstraints available, LayoutContext &context)
{
    auto margin = resolveEdges(child.layoutStyle().margin, available.width);
    return {child, margin, context.engine.measure(child, available, context)};
}
void placeItem(const Item &item, Rect outer, LayoutContext &context)
{
    context.engine.arrange(item.node, inset(outer, item.margin), context);
}
} // namespace layout

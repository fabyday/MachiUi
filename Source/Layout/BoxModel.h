#pragma once
#include "Core/Element.h"
#include "LayoutEngine.h"
namespace layout
{
struct Insets
{
    float left, top, right, bottom;
    float horizontal() const
    {
        return left + right;
    }
    float vertical() const
    {
        return top + bottom;
    }
};
Insets resolveEdges(const Edges &edges, float containingWidth);
Rect inset(Rect rect, Insets edges);
float limit(float value, Length min, Length max, float available);
bool inFlow(const LayoutNode &child);
struct Item
{
    LayoutNode &node;
    Insets margin;
    Size size;
    float width() const
    {
        return size.width + margin.horizontal();
    }
    float height() const
    {
        return size.height + margin.vertical();
    }
};
Item measureItem(LayoutNode &child, LayoutConstraints available, LayoutContext &context);
void placeItem(const Item &item, Rect outer, LayoutContext &context);
} // namespace layout

#pragma once
#include "ILayout.h"
#include "LayoutContext.h"
#include "LayoutStyle.h"
namespace layout
{
class LayoutEngine
{
  public:
    void calculate(LayoutNode &root, Rect bounds) const;
    Size measure(LayoutNode &node, LayoutConstraints available, LayoutContext &context) const;
    void arrange(LayoutNode &node, Rect bounds, LayoutContext &context) const;
};
} // namespace layout

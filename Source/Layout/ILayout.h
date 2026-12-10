#pragma once
#include "LayoutConstraints.h"
namespace layout
{
struct LayoutContext;
class ILayout
{
  public:
    virtual ~ILayout() = default;
    virtual Size measure(LayoutNode &node, LayoutConstraints available, LayoutContext &context) const = 0;
    virtual void arrange(LayoutNode &node, Rect content, LayoutContext &context) const = 0;
};
} // namespace layout

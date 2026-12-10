#pragma once
#include "ILayout.h"
namespace layout
{
class BlockLayout final : public ILayout
{
  public:
    Size measure(LayoutNode &, LayoutConstraints, LayoutContext &) const override;
    void arrange(LayoutNode &, Rect, LayoutContext &) const override;
};
} // namespace layout

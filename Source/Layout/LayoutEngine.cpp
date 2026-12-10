#include "BoxModel.h"
#include "AbsolutePosition.h"
#include "BlockLayout.h"
#include "FlexLayout.h"
#include "DockLayout.h"
#include "GridLayout.h"
#include "StackLayout.h"
namespace layout
{
namespace
{
void clearSubtree(LayoutNode &node)
{
    node.layoutResult().bounds = {};
    for (auto child : node.getChildren())
        clearSubtree(*child);
}
const ILayout &algorithm(Kind kind)
{
    static const BlockLayout block;
    static const FlexLayout flex;
    static const GridLayout grid;
    static const StackLayout stack;
    static const DockLayout dock;
    switch (kind)
    {
    case Kind::Block:
        return block;
    case Kind::Grid:
        return grid;
    case Kind::Stack:
        return stack;
    case Kind::Dock:
        return dock;
    default:
        return flex;
    }
}
} // namespace
void LayoutEngine::calculate(LayoutNode &root, Rect bounds) const
{
    LayoutContext context{*this, {}};
    arrange(root, bounds, context);
}
Size LayoutEngine::measure(LayoutNode &node, LayoutConstraints available, LayoutContext &ctx) const
{
    Size size;
    if (ctx.cache.lookup(node, available, size))
        return size;
    const auto &s = node.layoutStyle();
    if (s.hidden)
        return {};
    auto pad = resolveEdges(s.padding, available.width);
    float width = available.exactWidth ? available.width : s.width.resolve(available.width, unbounded);
    float height = available.exactHeight ? available.height : s.height.resolve(available.height, unbounded);
    LayoutConstraints inner{
        std::max(0.f, (std::isfinite(width) ? width : available.width) - pad.horizontal()),
        std::max(0.f, (std::isfinite(height) ? height : available.height) - pad.vertical())};
    if (!std::isfinite(width) || !std::isfinite(height))
    {
        size = node.getChildren().empty() ? node.measureContent(inner)
                                          : algorithm(s.kind).measure(node, inner, ctx);
        if (s.aspectRatio > 0 && std::isfinite(width))
            height = width / s.aspectRatio;
        else if (s.aspectRatio > 0 && std::isfinite(height))
            width = height * s.aspectRatio;
    }
    size.width = limit(std::isfinite(width) ? width : size.width + pad.horizontal(), s.minWidth, s.maxWidth,
                       available.width);
    size.height = limit(std::isfinite(height) ? height : size.height + pad.vertical(), s.minHeight,
                        s.maxHeight, available.height);
    ctx.cache.store(node, available, size);
    return size;
}
void LayoutEngine::arrange(LayoutNode &node, Rect bounds, LayoutContext &ctx) const
{
    const auto &s = node.layoutStyle();
    if (s.hidden)
    {
        clearSubtree(node);
        return;
    }
    node.layoutResult().bounds = bounds;
    auto content = inset({0, 0, bounds.width, bounds.height}, resolveEdges(s.padding, bounds.width));
    algorithm(s.kind).arrange(node, content, ctx);
    for (auto child : node.getChildren())
    {
        if (child->layoutStyle().hidden)
            arrange(*child, {}, ctx);
        else if (child->layoutStyle().absolute)
            arrangeAbsolute(*child, content, ctx);
    }
}
} // namespace layout

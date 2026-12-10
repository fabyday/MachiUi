#include "AbsolutePosition.h"
#include "BoxModel.h"
namespace layout
{
namespace
{
void positionAxis(float origin, float extent, Length start, Length end, Length dimension, Length min,
                  Length max, float margins, float &position, float &size)
{
    if (dimension.unit == Length::Auto && start.unit != Length::Auto && end.unit != Length::Auto)
        size =
            limit(extent - start.resolve(extent) - end.resolve(extent) - margins, min, max, extent) + margins;
    position = origin + (start.unit != Length::Auto ? start.resolve(extent)
                         : end.unit != Length::Auto ? extent - end.resolve(extent) - size
                                                    : 0);
}
} // namespace
void arrangeAbsolute(LayoutNode &node, Rect r, LayoutContext &context)
{
    auto item = measureItem(node, {r.width, r.height}, context);
    const auto &s = node.layoutStyle();
    Rect box{0, 0, item.width(), item.height()};
    positionAxis(r.x, r.width, s.inset.left, s.inset.right, s.width, s.minWidth, s.maxWidth,
                 item.margin.horizontal(), box.x, box.width);
    positionAxis(r.y, r.height, s.inset.top, s.inset.bottom, s.height, s.minHeight, s.maxHeight,
                 item.margin.vertical(), box.y, box.height);
    placeItem(item, box, context);
}
} // namespace layout

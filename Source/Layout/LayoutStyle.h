#pragma once
#include "LayoutTypes.h"
#include <string>
namespace layout
{
struct LayoutStyle
{
    Kind kind = Kind::Flex;
    bool hidden = false, absolute = false, row = false, reverse = false;
    bool wrap = false, wrapReverse = false;
    Length width, height, minWidth, minHeight, maxWidth, maxHeight, basis;
    Edges margin, padding, inset;
    float grow = 0, shrink = 0, rowGap = 0, columnGap = 0, aspectRatio = 0;
    Align justify = Align::Start, items = Align::Stretch, self = Align::Auto, content = Align::Start;
    unsigned columns = 1;
    Side dock = Side::Fill;
    bool set(const std::string &key, const std::string &value);
};
} // namespace layout

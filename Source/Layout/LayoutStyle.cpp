#include "LayoutStyle.h"
#include <cstdlib>
#include <limits>
namespace layout
{
namespace
{
Length length(const std::string &s)
{
    char *end = nullptr;
    float number = std::strtof(s.c_str(), &end);
    if (end == s.c_str() || !std::isfinite(number))
        return {};
    std::string suffix(end);
    if (suffix == "%")
        return {Length::Percent, number};
    if (suffix.empty() || suffix == "px")
        return {Length::Points, number};
    return {};
}
Align alignment(const std::string &s)
{
    if (s == "auto")
        return Align::Auto;
    if (s == "center")
        return Align::Center;
    if (s == "end" || s == "flex-end")
        return Align::End;
    if (s == "stretch")
        return Align::Stretch;
    if (s == "space-between")
        return Align::Between;
    if (s == "space-around")
        return Align::Around;
    if (s == "space-evenly")
        return Align::Evenly;
    return Align::Start;
}
bool setEdge(Edges &edges, const std::string &name, Length v)
{
    if (name.empty())
        edges = {v, v, v, v};
    else if (name == "Horizontal")
        edges.left = edges.right = v;
    else if (name == "Vertical")
        edges.top = edges.bottom = v;
    else if (name == "Left")
        edges.left = v;
    else if (name == "Right")
        edges.right = v;
    else if (name == "Top")
        edges.top = v;
    else if (name == "Bottom")
        edges.bottom = v;
    else
        return false;
    return true;
}
} // namespace
bool LayoutStyle::set(const std::string &key, const std::string &value)
{
    auto v = length(value);
    float n = std::max(0.f, v.value);
    if (key == "width")
        width = v;
    else if (key == "height")
        height = v;
    else if (key == "minWidth")
        minWidth = v;
    else if (key == "maxWidth")
        maxWidth = v;
    else if (key == "minHeight")
        minHeight = v;
    else if (key == "maxHeight")
        maxHeight = v;
    else if (key == "aspectRatio")
        aspectRatio = n;
    else if (key == "display")
    {
        hidden = value == "none";
        if (value == "block")
            kind = Kind::Block;
        else if (value == "grid")
            kind = Kind::Grid;
        else if (value == "stack")
            kind = Kind::Stack;
        else if (value == "dock")
            kind = Kind::Dock;
        else
            kind = Kind::Flex;
    }
    else if (key == "flexDirection")
    {
        row = value == "row" || value == "row-reverse";
        reverse = value == "row-reverse" || value == "column-reverse";
    }
    else if (key == "flexWrap")
    {
        wrapReverse = value == "wrap-reverse";
        wrap = value == "wrap" || wrapReverse;
    }
    else if (key == "flexGrow")
        grow = n;
    else if (key == "flexShrink")
        shrink = n;
    else if (key == "flexBasis")
        basis = v;
    else if (key == "flex")
    {
        grow = n;
        shrink = std::max(0.f, -v.value);
        basis = n > 0 ? Length{Length::Points, 0} : Length{};
    }
    else if (key == "alignItems")
        items = alignment(value);
    else if (key == "alignSelf")
        self = alignment(value);
    else if (key == "alignContent")
        content = alignment(value);
    else if (key == "justifyContent")
        justify = alignment(value);
    else if (key == "gap")
        rowGap = columnGap = n;
    else if (key == "rowGap")
        rowGap = n;
    else if (key == "columnGap")
        columnGap = n;
    else if (key == "gridColumns")
        columns = static_cast<double>(n) >= std::numeric_limits<unsigned>::max()
                      ? std::numeric_limits<unsigned>::max()
                      : std::max(1u, static_cast<unsigned>(n));
    else if (key == "dock")
    {
        if (value == "left")
            dock = Side::Left;
        else if (value == "right")
            dock = Side::Right;
        else if (value == "top")
            dock = Side::Top;
        else if (value == "bottom")
            dock = Side::Bottom;
        else
            dock = Side::Fill;
    }
    else if (key == "position")
        absolute = value == "absolute";
    else if (key == "left")
        inset.left = v;
    else if (key == "top")
        inset.top = v;
    else if (key == "right")
        inset.right = v;
    else if (key == "bottom")
        inset.bottom = v;
    else if (key.compare(0, 6, "margin") == 0)
        return setEdge(margin, key.substr(6), v);
    else if (key.compare(0, 7, "padding") == 0)
        return setEdge(padding, key.substr(7), v);
    else
        return false;
    return true;
}
} // namespace layout

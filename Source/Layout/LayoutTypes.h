#pragma once
#include "Core/Types.h"
#include <algorithm>
#include <cmath>
#include <limits>

class Element;
namespace layout
{
using LayoutNode = Element;
constexpr float unbounded = std::numeric_limits<float>::infinity();
struct Size
{
    float width = 0, height = 0;
};
enum class Kind
{
    Flex,
    Block,
    Grid,
    Stack,
    Dock
};
enum class Side
{
    Left,
    Top,
    Right,
    Bottom,
    Fill
};
enum class Align
{
    Auto,
    Start,
    Center,
    End,
    Stretch,
    Between,
    Around,
    Evenly
};
struct Length
{
    enum Unit
    {
        Auto,
        Points,
        Percent
    } unit = Auto;
    float value = 0;
    float resolve(float available, float fallback = 0) const
    {
        if (unit == Points)
            return value;
        if (unit == Percent && std::isfinite(available))
            return available * value / 100;
        return fallback;
    }
};
struct Edges
{
    Length left, top, right, bottom;
};
} // namespace layout

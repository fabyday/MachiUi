#pragma once
#include "LayoutTypes.h"
namespace layout
{
// Available containing-block dimensions. Infinity represents an indefinite axis.
struct LayoutConstraints
{
    float width = unbounded, height = unbounded;
    bool exactWidth = false, exactHeight = false;
};
} // namespace layout

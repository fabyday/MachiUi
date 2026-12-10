#pragma once
#include "LayoutCache.h"
namespace layout
{
class LayoutEngine;
// One context per immutable measure/arrange pass.
struct LayoutContext
{
    const LayoutEngine &engine;
    LayoutCache cache;
};
} // namespace layout

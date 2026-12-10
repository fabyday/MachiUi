#pragma once
#include "LayoutConstraints.h"
#include <unordered_map>
namespace layout
{
class LayoutCache
{
    struct Entry
    {
        LayoutConstraints available;
        Size size;
    };
    std::unordered_map<const LayoutNode *, Entry> entries;

  public:
    bool lookup(const LayoutNode &node, LayoutConstraints available, Size &out) const;
    void store(const LayoutNode &node, LayoutConstraints available, Size size);
};
} // namespace layout

#include "LayoutCache.h"
namespace layout
{
bool LayoutCache::lookup(const LayoutNode &node, LayoutConstraints available, Size &out) const
{
    auto it = entries.find(&node);
    if (it == entries.end() || it->second.available.width != available.width ||
        it->second.available.height != available.height ||
        it->second.available.exactWidth != available.exactWidth ||
        it->second.available.exactHeight != available.exactHeight)
        return false;
    out = it->second.size;
    return true;
}
void LayoutCache::store(const LayoutNode &node, LayoutConstraints available, Size size)
{
    entries.insert_or_assign(&node, Entry{available, size});
}
} // namespace layout

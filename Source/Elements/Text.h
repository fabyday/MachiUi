#pragma once
#include "Core/Element.h"

class TextElement : public Element
{
public:
    using Element::Element;
    layout::Size measureContent(layout::LayoutConstraints available) const override
    {
        float font = metric("fontSize", 16);
        return {std::min(available.width, std::max(1.f, getText().size() * font * 0.56f)),
                std::min(available.height, std::max(1.f, metric("lineHeight", font * 1.35f)))};
    }
private:
    float metric(const char *name, float fallback) const
    {
        if (auto v = getAttribute(name))
        {
            if (auto i = std::get_if<int>(v)) return static_cast<float>(*i);
            if (auto f = std::get_if<float>(v)) return *f;
            if (auto s = std::get_if<std::string>(v))
            {
                try { return std::stof(*s); } catch (const std::exception &) {}
            }
        }
        return fallback;
    }
};

#include "Core/Element.h"
#include "Layout/LayoutEngine.h"
#include "Elements/Text.h"
#include <gtest/gtest.h>
#include <array>
#include <future>
#include <functional>
#include <thread>

namespace
{
using namespace layout;
void style(Element &element, std::initializer_list<std::pair<const char *, const char *>> values)
{
    for (auto [key, value] : values)
        element.SetProperty(key, value);
}
void expectRect(Element &e, float x, float y, float w, float h)
{
    const auto &r = e.layoutResult().bounds;
    EXPECT_FLOAT_EQ(r.x, x);
    EXPECT_FLOAT_EQ(r.y, y);
    EXPECT_FLOAT_EQ(r.width, w);
    EXPECT_FLOAT_EQ(r.height, h);
}
Size desired(LayoutEngine &engine, Element &root)
{
    LayoutContext ctx{engine, {}};
    return engine.measure(root, {100, 80}, ctx);
}
TEST(BlockLayoutTest, VerticalFlowWithPaddingMarginsAndGap)
{
    Element root(1), first(2), second(3);
    style(root, {{"display", "block"}, {"padding", "5"}, {"gap", "2"}});
    style(first, {{"height", "8"}, {"marginTop", "3"}});
    style(second, {{"width", "50%"}, {"height", "10"}});
    root.appendChild(&first);
    root.appendChild(&second);
    LayoutEngine engine;
    EXPECT_FLOAT_EQ(desired(engine, root).height, 33);
    engine.calculate(root, {8, 9, 100, 80});
    expectRect(first, 5, 8, 90, 8);
    expectRect(second, 5, 18, 45, 10);
}
TEST(FlexLayoutTest, DistributesFreeSpaceAndHonorsLimits)
{
    Element root(1), a(2), b(3);
    style(root, {{"flexDirection", "row"}, {"gap", "4"}, {"alignItems", "center"}});
    style(a, {{"flex", "1"}, {"maxWidth", "20"}, {"height", "8"}});
    style(b, {{"flex", "1"}, {"height", "10"}});
    root.appendChild(&a);
    root.appendChild(&b);
    LayoutEngine{}.calculate(root, {0, 0, 100, 40});
    expectRect(a, 0, 16, 20, 8);
    expectRect(b, 24, 15, 76, 10);
}
TEST(FlexLayoutTest, ShrinksProportionallyAndWrapsInReverseDirection)
{
    Element root(1), a(2), b(3);
    style(root, {{"flexDirection", "row-reverse"}});
    style(a, {{"width", "60"}, {"height", "12"}, {"flexShrink", "1"}});
    style(b, {{"width", "40"}, {"height", "10"}, {"flexShrink", "1"}});
    root.appendChild(&a);
    root.appendChild(&b);
    LayoutEngine engine;
    engine.calculate(root, {0, 0, 80, 50});
    expectRect(a, 32, 0, 48, 12);
    expectRect(b, 0, 0, 32, 10);
    style(root, {{"flexWrap", "wrap"}, {"rowGap", "3"}});
    engine.calculate(root, {0, 0, 80, 50});
    expectRect(a, 20, 0, 60, 12);
    expectRect(b, 40, 15, 40, 10);
}
TEST(FlexLayoutTest, RemeasuresWrappedChildAfterShrink)
{
    Element root(1), wrapped(2), sibling(3), first(4), second(5);
    style(root, {{"flexDirection", "row"}, {"alignItems", "flex-start"}});
    style(wrapped, {{"width", "80"}, {"flexDirection", "row"}, {"flexWrap", "wrap"}, {"flexShrink", "1"}});
    style(sibling, {{"width", "40"}});
    for (auto child : {&first, &second})
    {
        style(*child, {{"width", "35"}, {"height", "12"}});
        wrapped.appendChild(child);
    }
    root.appendChild(&wrapped);
    root.appendChild(&sibling);
    LayoutEngine{}.calculate(root, {0, 0, 100, 80});
    expectRect(wrapped, 0, 0, 60, 24);
    expectRect(second, 0, 12, 35, 12);
}
TEST(GridLayoutTest, AutoPlacesChildrenInEqualColumnsAndContentSizedRows)
{
    Element root(1), a(2), b(3), c(4);
    style(root, {{"display", "grid"}, {"gridColumns", "2"}, {"gap", "4"}});
    style(a, {{"height", "12"}});
    style(b, {{"height", "20"}});
    style(c, {{"height", "7"}});
    root.appendChild(&a);
    root.appendChild(&b);
    root.appendChild(&c);
    LayoutEngine engine;
    EXPECT_FLOAT_EQ(desired(engine, root).height, 31);
    engine.calculate(root, {0, 0, 100, 80});
    expectRect(a, 0, 0, 48, 12);
    expectRect(b, 52, 0, 48, 20);
    expectRect(c, 0, 24, 48, 7);
}
TEST(StackLayoutTest, OverlaysChildrenAndMeasuresLargestExtent)
{
    Element root(1), a(2), b(3);
    style(root, {{"display", "stack"}});
    style(a, {{"width", "10"}, {"height", "40"}});
    style(b, {{"width", "20"}, {"height", "5"}, {"margin", "2"}});
    root.appendChild(&a);
    root.appendChild(&b);
    LayoutEngine engine;
    auto size = desired(engine, root);
    EXPECT_FLOAT_EQ(size.width, 24);
    EXPECT_FLOAT_EQ(size.height, 40);
    engine.calculate(root, {0, 0, 100, 80});
    expectRect(a, 0, 0, 10, 40);
    expectRect(b, 2, 2, 20, 5);
}
TEST(DockLayoutTest, ConsumesEdgesInDocumentOrder)
{
    Element root(1), top(2), left(3), right(4), bottom(5), fill(6);
    style(root, {{"display", "dock"}});
    style(top, {{"dock", "top"}, {"height", "10"}});
    style(left, {{"dock", "left"}, {"width", "16"}});
    style(right, {{"dock", "right"}, {"width", "8"}});
    style(bottom, {{"dock", "bottom"}, {"height", "4"}});
    for (auto child : {&top, &left, &right, &bottom, &fill})
        root.appendChild(child);
    LayoutEngine engine;
    auto size = desired(engine, root);
    EXPECT_FLOAT_EQ(size.width, 24);
    EXPECT_FLOAT_EQ(size.height, 14);
    engine.calculate(root, {0, 0, 100, 80});
    expectRect(left, 0, 10, 16, 70);
    expectRect(right, 92, 10, 8, 70);
    expectRect(bottom, 16, 76, 76, 4);
    expectRect(fill, 16, 10, 76, 66);
}
TEST(AbsolutePositionTest, AnchoredChildExcludedFromAllFlowAlgorithms)
{
    for (auto display : {"flex", "block", "grid", "stack", "dock"})
    {
        SCOPED_TRACE(display);
        Element root(1), overlay(2), hidden(3), descendant(4);
        style(root, {{"display", display}, {"padding", "5"}});
        style(overlay,
              {{"position", "absolute"}, {"left", "10%"}, {"right", "3"}, {"bottom", "2"}, {"height", "10"}});
        style(hidden, {{"display", "none"}});
        style(descendant, {{"height", "42"}});
        root.appendChild(&overlay);
        root.appendChild(&hidden);
        hidden.appendChild(&descendant);
        LayoutEngine engine;
        EXPECT_FLOAT_EQ(desired(engine, root).height, 10);
        engine.calculate(root, {0, 0, 110, 80});
        expectRect(overlay, 15, 63, 87, 10);
        expectRect(descendant, 0, 0, 0, 0);
    }
}
TEST(LayoutExecutionTest, IndependentJobsMatchSequentialGeometry)
{
    const LayoutEngine engine;
    auto job = [&](int width) {
        Element root(1), panel(2);
        TextElement text(3);
        style(root, {{"display", "block"}, {"padding", "2"}});
        style(panel, {{"display", "stack"}, {"width", "50%"}});
        text.setText("abc");
        root.appendChild(&panel);
        panel.appendChild(&text);
        engine.calculate(root, {0, 0, static_cast<float>(width), 100});
        auto r = text.layoutResult().bounds;
        return std::array<float, 4>{r.x, r.y, r.width, r.height};
    };
    const auto small = job(64), large = job(200);
    EXPECT_NE(small, large);
    std::packaged_task<std::array<float, 4>()> single([&] { return job(64); });
    auto result = single.get_future();
    std::thread worker(std::move(single));
    worker.join();
    EXPECT_EQ(result.get(), small);
    auto other = std::async(std::launch::async, job, 200);
    auto first = std::async(std::launch::async, job, 64);
    EXPECT_EQ(other.get(), large);
    EXPECT_EQ(first.get(), small);
    std::vector<std::function<void()>> scheduled;
    scheduled.push_back([&] { EXPECT_EQ(job(64), small); });
    scheduled.push_back([&] { EXPECT_EQ(job(200), large); });
    for (auto i = scheduled.rbegin(); i != scheduled.rend(); ++i)
        (*i)();
}
} // namespace

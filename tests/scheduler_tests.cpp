#include <lib/scheduler.h>
#include <gtest/gtest.h>
#include <cmath>

TEST(SchedulerTestSuite, AddTest) {
    Scheduler s;
    EXPECT_NO_THROW(s.add<float>([](float a, float c){return -4 * a * c;}, 10.0, 9.1));
}

TEST(SchedulerTestSuite, GetResultTest) {
    Scheduler s;
    auto id1 = s.add<float>([](float a, float c){return -4 * a * c;}, 10.2, 9.1);
    EXPECT_NEAR(s.GetResult<float>(id1), -371.28, 0.1);
}

TEST(SchedulerTestSuite, GetResultSomeTasksTest) {
    float a = -1;
    float b = -0.025;
    float c = 1000;
    Scheduler scheduler;
    auto id1 = scheduler.add<float>([](float a, float c){return -4 * a * c;}, a, c);

    auto id2 = scheduler.add<float>([](float b, float v){return b * b + v;}, b, scheduler.GetFutureResult(id1));

    auto id3 = scheduler.add<float>([](float b, float d){return -b + std::sqrt(d);}, b, scheduler.GetFutureResult(id2));

    auto id5 = scheduler.add<float>([](float a, float v){return v/(2*a);}, a, scheduler.GetFutureResult(id3));

    auto id7 = scheduler.add<float>([](float a){return a+a;}, scheduler.GetFutureResult(id5));

    EXPECT_NEAR(scheduler.GetResult<float>(id7), -63.2706, 0.1);
}

TEST(SchedulerTestSuite, READMETest) {
    float a = 1;
    float b = -2;
    float c = 0;
    Scheduler scheduler;
    auto id1 = scheduler.add<float>([](float a, float c){return -4 * a * c;}, a, c);

    auto id2 = scheduler.add<float>([](float b, float v){return b * b + v;}, b, scheduler.GetFutureResult(id1));

    auto id3 = scheduler.add<float>([](float b, float d){return -b + std::sqrt(d);}, b, scheduler.GetFutureResult(id2));

    auto id4 = scheduler.add<float>([](float b, float d){return -b - std::sqrt(d);}, b, scheduler.GetFutureResult(id2));

    auto id5 = scheduler.add<float>([](float a, float v){return v/(2*a);}, a, scheduler.GetFutureResult(id3));

    auto id6 = scheduler.add<float>([](float a, float v){return v/(2*a);},a, scheduler.GetFutureResult(id4));

    EXPECT_NEAR(scheduler.GetResult<float>(id5), 2.0, 0.1);
    EXPECT_NEAR(scheduler.GetResult<float>(id6), 0.0, 0.1);
}

TEST(SchedulerTestSuite, DifferentResultTypeTest) {
    float a = 1;
    float b = -2;
    float c = 0;
    Scheduler scheduler;
    auto id1 = scheduler.add<float>([](float a, float c){return -4 * a * c;}, a, c);

    auto id2 = scheduler.add<float>([](float b, float v){return b * b + v;}, b, scheduler.GetFutureResult(id1));

    auto id3 = scheduler.add<float>([](float b, float d){return -b + std::sqrt(d);}, b, scheduler.GetFutureResult(id2));

    auto id4 = scheduler.add<float>([](float b, float d){return -b - std::sqrt(d);}, b, scheduler.GetFutureResult(id2));

    auto id5 = scheduler.add<float>([](float a, float v){return v/(2*a);}, a, scheduler.GetFutureResult(id3));

    auto id6 = scheduler.add<float>([](float a, float v){return v/(2*a);},a, scheduler.GetFutureResult(id4));

    EXPECT_EQ(scheduler.GetResult<int>(id5), 2);
    EXPECT_EQ(scheduler.GetResult<int>(id6), 0);
}

TEST(SchedulerTestSuite, ExecuteAllTest) {
    float a = 1;
    float b = -2;
    float c = 0;
    Scheduler scheduler;
    auto id1 = scheduler.add<float>([](float a, float c){return -4 * a * c;}, a, c);

    auto id2 = scheduler.add<float>([](float b, float v){return b * b + v;}, b, scheduler.GetFutureResult(id1));

    auto id3 = scheduler.add<float>([](float b, float d){return -b + std::sqrt(d);}, b, scheduler.GetFutureResult(id2));

    auto id4 = scheduler.add<float>([](float b, float d){return -b - std::sqrt(d);}, b, scheduler.GetFutureResult(id2));

    auto id5 = scheduler.add<float>([](float a, float v){return v/(2*a);}, a, scheduler.GetFutureResult(id3));

    auto id6 = scheduler.add<float>([](float a, float v){return v/(2*a);},a, scheduler.GetFutureResult(id4));

    scheduler.ExecuteAll();

    EXPECT_EQ(scheduler.GetResult<int>(id1), 0);
    EXPECT_EQ(scheduler.GetResult<int>(id2), 4);
    EXPECT_EQ(scheduler.GetResult<int>(id3), 4);
    EXPECT_EQ(scheduler.GetResult<int>(id4), 0);
    EXPECT_EQ(scheduler.GetResult<int>(id5), 2);
    EXPECT_EQ(scheduler.GetResult<int>(id6), 0);
}


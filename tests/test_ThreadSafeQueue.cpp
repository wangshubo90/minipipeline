#include <gtest/gtest.h>
#include "ThreadSafeQueue.h"

TEST(ThreadSafeQueueTest, PushAndPop) {
    ThreadSafeQueue<int> queue;
    queue.push(42);
    int value;
    queue.pop(value);
    ASSERT_EQ(value, 42);
}

TEST(ThreadSafeQueueTest, Empty) {
    ThreadSafeQueue<int> queue;
    ASSERT_TRUE(queue.empty());
    queue.push(1);
    ASSERT_FALSE(queue.empty());
    int value;
    queue.pop(value);
    ASSERT_TRUE(queue.empty());
}

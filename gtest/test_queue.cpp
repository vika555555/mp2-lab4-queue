#include "pch.h"

#include "D:\Git\tmp\mp2-lab4-queue\lab4\queue.h"

TEST(Queue, can_create_queue_with_positive_size) {
    ASSERT_NO_THROW(Queue<int> q(5));
}

TEST(Queue, throws_when_create_queue_with_zero_or_negative_size) {
    ASSERT_ANY_THROW(Queue<int> q(0));
    ASSERT_ANY_THROW(Queue<int> q(-3));
}

TEST(Queue, can_copy_queue_and_changes_are_independent) {
    Queue<int> q1(3);
    q1.push(10);
    q1.push(20);
    q1.pop();       
    q1.push(30);
    q1.push(40);    

    Queue<int> q2(q1);
    EXPECT_EQ(q1, q2);

    q2.pop();
    q2.push(99);
    EXPECT_NE(q1, q2);
    EXPECT_EQ(20, q1.top_front());
    EXPECT_EQ(30, q2.top_front());
}

TEST(Queue, new_queue_is_empty_and_not_full) {
    Queue<int> q(3);
    EXPECT_TRUE(q.IsEmpty());
    EXPECT_FALSE(q.IsFull());
}

TEST(Queue, is_full_returns_true_when_queue_reached_max_size) {
    Queue<int> q(2);
    q.push(1);
    EXPECT_FALSE(q.IsFull());
    q.push(2);
    EXPECT_TRUE(q.IsFull());
    EXPECT_FALSE(q.IsEmpty());
}

TEST(Queue, clr_makes_queue_empty_and_reusable) {
    Queue<int> q(3);
    q.push(1);
    q.push(2);
    q.push(3);

    q.Clr();
    EXPECT_TRUE(q.IsEmpty());
    EXPECT_FALSE(q.IsFull());
    ASSERT_ANY_THROW(q.top_front());

    ASSERT_NO_THROW(q.push(10));
    ASSERT_NO_THROW(q.push(20));
    ASSERT_NO_THROW(q.push(30));
    EXPECT_EQ(10, q.top_front());
    EXPECT_EQ(30, q.top_back());
}

TEST(Queue, can_push_and_pop_elements_in_fifo_order) {
    Queue<int> q(3);
    q.push(10);
    q.push(20);
    q.push(30);

    EXPECT_EQ(10, q.pop());
    EXPECT_EQ(20, q.pop());
    EXPECT_EQ(30, q.pop());
    EXPECT_TRUE(q.IsEmpty());
}

TEST(Queue, top_front_and_top_back_return_ends_without_removing) {
    Queue<int> q(4);
    q.push(100);
    EXPECT_EQ(100, q.top_front());
    EXPECT_EQ(100, q.top_back());

    q.push(200);
    q.push(300);
    EXPECT_EQ(100, q.top_front());
    EXPECT_EQ(300, q.top_back());
    EXPECT_FALSE(q.IsEmpty());
}

TEST(Queue, throws_on_overflow_and_underflow) {
    Queue<int> q(2);
    ASSERT_ANY_THROW(q.pop());
    ASSERT_ANY_THROW(q.top_front());
    ASSERT_ANY_THROW(q.top_back());

    q.push(1);
    q.push(2);
    ASSERT_ANY_THROW(q.push(3));
}

TEST(Queue, handles_circular_wrap_around_correctly) {
    Queue<int> q(3);
    q.push(1);
    q.push(2);
    q.push(3);

    EXPECT_EQ(1, q.pop());
    EXPECT_EQ(2, q.pop());

    q.push(4);
    q.push(5);

    EXPECT_TRUE(q.IsFull());
    EXPECT_EQ(3, q.top_front());
    EXPECT_EQ(5, q.top_back());

    EXPECT_EQ(3, q.pop());
    EXPECT_EQ(4, q.pop());
    EXPECT_EQ(5, q.pop());
    EXPECT_TRUE(q.IsEmpty());
}

TEST(Queue, can_assign_queues_of_same_and_different_sizes) {
    Queue<int> q1(4);
    q1.push(5);
    q1.push(10);
    q1.pop();
    q1.push(15);

    Queue<int> q2(2); 
    q2 = q1;
    EXPECT_EQ(q1, q2);
        
    q2 = q2;
    EXPECT_EQ(q1, q2);
}

TEST(Queue, compares_queues_with_different_internal_offsets_as_equal) {
    Queue<int> q1(3);
    q1.push(10);
    q1.push(20);

    Queue<int> q2(3);
    q2.push(99);
    q2.pop(); 
    q2.push(10);
    q2.push(20);

    EXPECT_TRUE(q1 == q2);
    EXPECT_FALSE(q1 != q2);
}

TEST(Queue, queues_with_different_sizes_or_elements_are_not_equal) {
    Queue<int> q1(3);
    q1.push(1);
    q1.push(2);

    Queue<int> q2(4); 
    q2.push(1);
    q2.push(2);

    Queue<int> q3(3); 
    q3.push(2);
    q3.push(1);

    EXPECT_TRUE(q1 != q2);
    EXPECT_TRUE(q1 != q3);
}
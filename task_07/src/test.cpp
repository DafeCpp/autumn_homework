#include <gtest/gtest.h>
#include "../../lib/src/util.hpp"
#include <vector>

TEST(SegmentTree, ExampleFromStatement) {
    std::vector<long long> a = {0, 5, 3, 7, 3, 2}; // 1-индексация, 0-й элемент игнорируется
    SegmentTree st(a);

    EXPECT_EQ(st.Query(2, 5), 2);
    st.Update(3, 1);
    EXPECT_EQ(st.Query(1, 3), 1);
    EXPECT_EQ(st.Query(3, 3), 1);
    st.Update(5, 10);
    EXPECT_EQ(st.Query(4, 5), 3);
}

TEST(SegmentTree, SingleElement) {
    std::vector<long long> a = {0, 42};
    SegmentTree st(a);

    EXPECT_EQ(st.Query(1, 1), 42);
    st.Update(1, 10);
    EXPECT_EQ(st.Query(1, 1), 10);
}

TEST(SegmentTree, FullRange) {
    std::vector<long long> a = {0, 10, 20, 30, 40, 50};
    SegmentTree st(a);

    EXPECT_EQ(st.Query(1, 5), 10);
    st.Update(1, 100);
    EXPECT_EQ(st.Query(1, 5), 20);
    st.Update(3, -5);
    EXPECT_EQ(st.Query(1, 5), -5);
}

TEST(SegmentTree, MultipleUpdates) {
    std::vector<long long> a = {0, 1, 2, 3, 4, 5};
    SegmentTree st(a);

    st.Update(3, 10);
    EXPECT_EQ(st.Query(1, 5), 1);
    
    st.Update(1, 100);
    EXPECT_EQ(st.Query(1, 5), 2);
    
    st.Update(2, 0);
    EXPECT_EQ(st.Query(1, 5), 0);
}

TEST(SegmentTree, NegativeNumbers) {
    std::vector<long long> a = {0, -5, -10, 0, 5, 10};
    SegmentTree st(a);

    EXPECT_EQ(st.Query(1, 5), -10);
    st.Update(2, -100);
    EXPECT_EQ(st.Query(1, 5), -100);
}

TEST(SegmentTree, LargeValues) {
    std::vector<long long> a = {0, 1'000'000'000, -1'000'000'000};
    SegmentTree st(a);

    EXPECT_EQ(st.Query(1, 2), -1'000'000'000);
    st.Update(2, -2'000'000'000LL);
    EXPECT_EQ(st.Query(1, 2), -2'000'000'000LL);
}
#include "array_ops.h"

#include <gtest/gtest.h>
#include <algorithm>

TEST(Array, CreatesZeroInitializedMemory) {
    int* data = array_create(3);
    EXPECT_EQ(data[0], 0);
    EXPECT_EQ(data[2], 0);
    array_delete(data);
}

TEST(Array, DeletionClearsPointer) {
    int* data = array_create(1);
    array_delete(data);
    EXPECT_EQ(data, nullptr);
    array_delete(data);
}

TEST(Array, ZeroSize) {
    EXPECT_EQ(array_create(0), nullptr);
    array_quick_sort(nullptr, 0);
    EXPECT_EQ(array_kth_smallest(nullptr, 0, 1), 0);
}

TEST(Array, ResizePreservesPrefixAndInitializesTail) {
    int* data = array_create(1);
    data[0] = 9;
    data = array_resize(data, 1, 3);
    EXPECT_EQ(data[0], 9);
    EXPECT_EQ(data[2], 0);
    data = array_resize(data, 3, 0);
    EXPECT_EQ(data, nullptr);
}

TEST(Array, InsertInMiddle) {
    std::size_t size = 2;
    int* data = array_create(size);
    data[0] = 4;
    data[1] = 7;
    data = array_insert(data, size, 1, 5);
    EXPECT_EQ(size, 3u);
    EXPECT_EQ(data[0], 4);
    EXPECT_EQ(data[1], 5);
    EXPECT_EQ(data[2], 7);
    array_delete(data);
}

TEST(Array, InsertInEmptyArray) {
    std::size_t size = 0;
    int* data = array_insert(nullptr, size, 0, -3);
    EXPECT_EQ(size, 1u);
    EXPECT_EQ(data[0], -3);
    array_delete(data);
}

TEST(Array, RemoveShiftsRemainingItems) {
    std::size_t size = 3;
    int* data = new int[3]{1, 5, 9};
    data = array_remove(data, size, 1);
    EXPECT_EQ(size, 2u);
    EXPECT_EQ(data[1], 9);
    array_delete(data);
}

TEST(Array, RemoveMissingThenLast) {
    std::size_t size = 1;
    int* data = array_create(size);
    EXPECT_EQ(array_remove(data, size, 1), data);
    EXPECT_EQ(size, 1u);
    data = array_remove(data, size, 0);
    EXPECT_EQ(size, 0u);
    EXPECT_EQ(data, nullptr);
}

TEST(Variant7, QuicksortOrdersDuplicatesAndNegatives) {
    int data[]{5, -2, 5, 0, -2, 1};
    const int expected[]{-2, -2, 0, 1, 5, 5};
    array_quick_sort(data, 6);
    EXPECT_TRUE(std::equal(data, data + 6, expected));
}

TEST(Variant7, SearchFindsFirstOccurrence) {
    const int data[]{1, 3, 3, 7};
    std::size_t index = 99;
    EXPECT_TRUE(array_binary_search(data, 4, 3, index));
    EXPECT_EQ(index, 1u);
}

TEST(Variant7, UnsuccessfulSearchKeepsOutParameter) {
    const int data[]{1, 3};
    std::size_t index = 99;
    EXPECT_FALSE(array_binary_search(data, 2, 4, index));
    EXPECT_FALSE(array_binary_search(nullptr, 0, 9, index));
    EXPECT_EQ(index, 99u);
}

TEST(Variant7, KthSmallestIsOneBasedAndPreservesInput) {
    int data[]{4, 2, 7, 1, 9, 3};
    const int original[]{4, 2, 7, 1, 9, 3};
    EXPECT_EQ(array_kth_smallest(data, 6, 3), 3);
    EXPECT_EQ(array_kth_smallest(data, 6, 1), 1);
    EXPECT_EQ(array_kth_smallest(data, 6, 6), 9);
    EXPECT_EQ(array_kth_smallest(data, 6, 7), 0);
    EXPECT_EQ(array_kth_smallest(data, 6, 0), 0);
    EXPECT_TRUE(std::equal(data, data + 6, original));
}

TEST(Variant7, KthSmallestOnSortedInputIncludesDuplicates) {
    int data[]{-5, -2, -2, 0, 7};
    EXPECT_EQ(array_kth_smallest(data, 5, 1), -5);
    EXPECT_EQ(array_kth_smallest(data, 5, 3), -2);
    EXPECT_EQ(array_kth_smallest(data, 5, 5), 7);
}

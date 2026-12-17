#include <gtest/gtest.h>

#include "sort.hpp"

TEST(HeapSort, sorted_array) {
    int actual[] = {0, 1, 2, 3, 4, 5};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {0, 1, 2, 3, 4, 5};

    biv::heap_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(HeapSort, reverse_array) {
    int actual[] = {10, 8, 6, 4, 2};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {2, 4, 6, 8, 10};

    biv::heap_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(HeapSort, with_duplicates) {
    int actual[] = {7, 2, 7, -1, 2, 0};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {-1, 0, 2, 2, 7, 7};

    biv::heap_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

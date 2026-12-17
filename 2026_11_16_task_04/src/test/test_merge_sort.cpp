#include <gtest/gtest.h>

#include "sort.hpp"

TEST(MergeSort, sorted_array) {
    int actual[] = {-3, -1, 0, 2, 4};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {-3, -1, 0, 2, 4};

    biv::merge_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(MergeSort, reverse_array) {
    int actual[] = {8, 6, 4, 2, 0};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {0, 2, 4, 6, 8};

    biv::merge_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(MergeSort, with_duplicates) {
    int actual[] = {5, 1, 5, -2, 1, 3};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {-2, 1, 1, 3, 5, 5};

    biv::merge_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

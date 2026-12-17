#include <gtest/gtest.h>

#include "sort.hpp"

TEST(Introsort, sorted_array) {
    int actual[] = {1, 3, 5, 7, 9};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {1, 3, 5, 7, 9};

    biv::introsort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(Introsort, reverse_array) {
    int actual[] = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    biv::introsort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(Introsort, with_duplicates) {
    int actual[] = {6, -2, 6, 3, -2, 0};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {-2, -2, 0, 3, 6, 6};

    biv::introsort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

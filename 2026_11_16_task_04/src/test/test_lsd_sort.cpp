#include <gtest/gtest.h>

#include "sort.hpp"

TEST(LsdSort, sorted_array) {
    int actual[] = {-1000000000, -1, 0, 1, 1000000000};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {-1000000000, -1, 0, 1, 1000000000};

    biv::lsd_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(LsdSort, reverse_array) {
    int actual[] = {1000000000, 5, -5, -1000000000};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {-1000000000, -5, 5, 1000000000};

    biv::lsd_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(LsdSort, with_duplicates) {
    int actual[] = {-3, 7, -3, 7, 0, -3};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {-3, -3, -3, 0, 7, 7};

    biv::lsd_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(LsdSort, same_digits_length) {
    int actual[] = {982, 123, 456, 789, 321};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {123, 321, 456, 789, 982};

    biv::lsd_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

TEST(LsdSort, different_digits_length) {
    int actual[] = {5, 1234, 22, 98765, 0, 100, 1};
    const int size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {0, 1, 5, 22, 100, 1234, 98765};

    biv::lsd_sort(actual, size);

    for (int i = 0; i < size; i++) {
        ASSERT_EQ(expected[i], actual[i])
            << "Массив отсортирован неправильно в элементе " << i;
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

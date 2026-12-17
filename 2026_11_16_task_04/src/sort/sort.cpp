#include "sort.hpp"

namespace {

void swap_elements(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int partition_median_of_three(int* arr, int left, int right) {
    int middle = left + (right - left) / 2;

    if (arr[left] > arr[middle]) {
        swap_elements(arr[left], arr[middle]);
    }
    if (arr[left] > arr[right]) {
        swap_elements(arr[left], arr[right]);
    }
    if (arr[middle] > arr[right]) {
        swap_elements(arr[middle], arr[right]);
    }

    int pivot = arr[middle];
    int i = left - 1;
    int j = right + 1;

    while (true) {
        do {
            i++;
        } while (arr[i] < pivot);
        do {
            j--;
        } while (arr[j] > pivot);
        if (i >= j) {
            return j;
        }
        swap_elements(arr[i], arr[j]);
    }
}

void quick_sort_rec(int* arr, int left, int right) {
    if (left < right) {
        int border = partition_median_of_three(arr, left, right);
        quick_sort_rec(arr, left, border);
        quick_sort_rec(arr, border + 1, right);
    }
}

void merge_sort_rec(int* arr, int* temp, int left, int right) {
    if (left >= right) {
        return;
    }

    int middle = left + (right - left) / 2;
    merge_sort_rec(arr, temp, left, middle);
    merge_sort_rec(arr, temp, middle + 1, right);

    int i = left;
    int j = middle + 1;
    int k = left;
    while (i <= middle && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k] = arr[i];
            i++;
        } else {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }
    while (i <= middle) {
        temp[k] = arr[i];
        i++;
        k++;
    }
    while (j <= right) {
        temp[k] = arr[j];
        j++;
        k++;
    }
    for (int x = left; x <= right; x++) {
        arr[x] = temp[x];
    }
}

void sift_down(int* arr, int left, int root, int size) {
    while (true) {
        int largest = root;
        int left_child = 2 * root + 1;
        int right_child = 2 * root + 2;

        if (left_child < size && arr[left + left_child] > arr[left + largest]) {
            largest = left_child;
        }
        if (right_child < size && arr[left + right_child] > arr[left + largest]) {
            largest = right_child;
        }
        if (largest == root) {
            break;
        }
        swap_elements(arr[left + root], arr[left + largest]);
        root = largest;
    }
}

void heap_sort_range(int* arr, int left, int right) {
    int size = right - left + 1;
    for (int i = size / 2 - 1; i >= 0; i--) {
        sift_down(arr, left, i, size);
    }
    for (int i = size - 1; i > 0; i--) {
        swap_elements(arr[left], arr[left + i]);
        sift_down(arr, left, 0, i);
    }
}

void insertion_sort_range(int* arr, int left, int right) {
    for (int i = left + 1; i <= right; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= left && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void introsort_rec(int* arr, int left, int right, int depth) {
    while (right - left > 16) {
        if (depth == 0) {
            heap_sort_range(arr, left, right);
            return;
        }
        depth--;
        int border = partition_median_of_three(arr, left, right);
        introsort_rec(arr, border + 1, right, depth);
        right = border;
    }
    insertion_sort_range(arr, left, right);
}

long long radix_key(int value) {
    return (long long)value + 2147483648LL;
}

void msd_sort_rec(int* arr, int* temp, int left, int right, long long power) {
    if (left >= right || power == 0) {
        return;
    }

    int count[10] = {0};
    for (int i = left; i <= right; i++) {
        int digit = (int)((radix_key(arr[i]) / power) % 10);
        count[digit]++;
    }

    int position[10];
    position[0] = left;
    for (int d = 1; d < 10; d++) {
        position[d] = position[d - 1] + count[d - 1];
    }

    for (int i = left; i <= right; i++) {
        int digit = (int)((radix_key(arr[i]) / power) % 10);
        temp[position[digit]] = arr[i];
        position[digit]++;
    }
    for (int i = left; i <= right; i++) {
        arr[i] = temp[i];
    }

    int bucket_left = left;
    for (int d = 0; d < 10; d++) {
        if (count[d] > 1) {
            msd_sort_rec(arr, temp, bucket_left, bucket_left + count[d] - 1, power / 10);
        }
        bucket_left += count[d];
    }
}

}

void biv::bubble_sort_classic(int* arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void biv::bubble_sort_no_swaped_opt(int* arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void biv::bubble_sort_last_swap_opt(int* arr, const int size) {
    int right = size - 1;
    while (right > 0) {
        int last_swap = 0;
        for (int i = 0; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                last_swap = i;
            }
        }
        right = last_swap;
    }
}

void biv::shaker_sort(int* arr, const int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            if (arr[i - 1] > arr[i]) {
                int temp = arr[i - 1];
                arr[i - 1] = arr[i];
                arr[i] = temp;
            }
        }
        left++;
    }
}

void biv::shaker_sort_last_swap_opt(int* arr, const int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        int last_swap = left;
        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                last_swap = i;
            }
        }
        right = last_swap;
        if (left >= right) {
            break;
        }

        last_swap = right;
        for (int i = right; i > left; i--) {
            if (arr[i - 1] > arr[i]) {
                int temp = arr[i - 1];
                arr[i - 1] = arr[i];
                arr[i] = temp;
                last_swap = i;
            }
        }
        left = last_swap;
    }
}

void biv::odd_even_sort(int* arr, const int size) {
    bool sorted = false;
    while (!sorted) {
        sorted = true;

        for (int i = 1; i < size - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                sorted = false;
            }
        }

        for (int i = 0; i < size - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                sorted = false;
            }
        }
    }
}

void biv::comb_sort(int* arr, const int size) {
    int gap = size;
    bool sorted = false;
    while (!sorted) {
        gap = gap / 1.3;
        if (gap < 1) {
            gap = 1;
        }
        if (gap == 1) {
            sorted = true;
        }

        for (int i = 0; i + gap < size; i++) {
            if (arr[i] > arr[i + gap]) {
                int temp = arr[i];
                arr[i] = arr[i + gap];
                arr[i + gap] = temp;
                sorted = false;
            }
        }
    }
}

void biv::selection_sort(int* arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            int temp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = temp;
        }
    }
}

void biv::insertion_sort_classic(int* arr, const int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void biv::insertion_sort_binary(int* arr, const int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int left = 0;
        int right = i;
        while (left < right) {
            int middle = (left + right) / 2;
            if (arr[middle] <= key) {
                left = middle + 1;
            } else {
                right = middle;
            }
        }

        for (int j = i; j > left; j--) {
            arr[j] = arr[j - 1];
        }
        arr[left] = key;
    }
}

void biv::shell_sort(int* arr, const int size) {
    for (int gap = size / 2; gap > 0; gap = gap / 2) {
        for (int i = gap; i < size; i++) {
            int key = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > key) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = key;
        }
    }
}

void biv::quick_sort(int* arr, const int size) {
    if (size > 1) {
        quick_sort_rec(arr, 0, size - 1);
    }
}

void biv::merge_sort(int* arr, const int size) {
    if (size < 2) {
        return;
    }
    int* temp = new int[size];
    merge_sort_rec(arr, temp, 0, size - 1);
    delete[] temp;
}

void biv::heap_sort(int* arr, const int size) {
    if (size > 1) {
        heap_sort_range(arr, 0, size - 1);
    }
}

void biv::introsort(int* arr, const int size) {
    if (size < 2) {
        return;
    }
    int depth = 0;
    for (int n = size; n > 1; n = n / 2) {
        depth++;
    }
    introsort_rec(arr, 0, size - 1, depth * 2);
}

void biv::msd_sort(int* arr, const int size) {
    if (size < 2) {
        return;
    }
    int* temp = new int[size];
    msd_sort_rec(arr, temp, 0, size - 1, 1000000000LL);
    delete[] temp;
}

void biv::lsd_sort(int* arr, const int size) {
    if (size < 2) {
        return;
    }
    int* temp = new int[size];
    long long power = 1;
    for (int pass = 0; pass < 10; pass++) {
        int count[10] = {0};
        for (int i = 0; i < size; i++) {
            int digit = (int)((radix_key(arr[i]) / power) % 10);
            count[digit]++;
        }

        int position[10];
        position[0] = 0;
        for (int d = 1; d < 10; d++) {
            position[d] = position[d - 1] + count[d - 1];
        }

        for (int i = 0; i < size; i++) {
            int digit = (int)((radix_key(arr[i]) / power) % 10);
            temp[position[digit]] = arr[i];
            position[digit]++;
        }
        for (int i = 0; i < size; i++) {
            arr[i] = temp[i];
        }
        power = power * 10;
    }
    delete[] temp;
}

#include "array_ops.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

int* array_create(std::size_t size) {
    return size == 0 ? nullptr : new int[size]{};
}

void array_delete(int*& arr) {
    delete[] arr;
    arr = nullptr;
}

int* array_resize(int* arr, std::size_t size, std::size_t new_size) {
    int* result = array_create(new_size);
    for (std::size_t i = 0; i < std::min(size, new_size); ++i) {
        result[i] = arr[i];
    }
    array_delete(arr);
    return result;
}

int* array_insert(int* arr, std::size_t& size, std::size_t pos, int value) {
    pos = std::min(pos, size);
    if (size == std::numeric_limits<std::size_t>::max()) {
        throw std::length_error("Array is too large");
    }
    int* result = array_create(size + 1);
    for (std::size_t i = 0; i < pos; ++i) {
        result[i] = arr[i];
    }
    result[pos] = value;
    for (std::size_t i = pos; i < size; ++i) {
        result[i + 1] = arr[i];
    }
    array_delete(arr);
    ++size;
    return result;
}

int* array_remove(int* arr, std::size_t& size, std::size_t pos) {
    if (pos >= size) {
        return arr;
    }
    int* result = array_create(size - 1);
    for (std::size_t i = 0; i < pos; ++i) {
        result[i] = arr[i];
    }
    for (std::size_t i = pos + 1; i < size; ++i) {
        result[i - 1] = arr[i];
    }
    array_delete(arr);
    --size;
    return result;
}

namespace {
// Hoare splits [first, last] into [first, split] and [split + 1, last].
std::size_t hoare_partition(int* arr, std::size_t first, std::size_t last) {
    const int pivot = arr[first + (last - first) / 2];
    while (true) {
        while (arr[first] < pivot) {
            ++first;
        }
        while (arr[last] > pivot) {
            --last;
        }
        if (first >= last) {
            return last;
        }
        std::swap(arr[first], arr[last]);
        ++first;
        --last;
    }
}

void quick_sort(int* arr, std::size_t first, std::size_t last) {
    while (first < last) {
        const auto split = hoare_partition(arr, first, last);
        // Recurse into the smaller partition and continue on the larger one.
        if (split - first + 1 < last - split) {
            quick_sort(arr, first, split);
            first = split + 1;
        } else {
            quick_sort(arr, split + 1, last);
            last = split;
        }
    }
}
}

void array_quick_sort(int* arr, std::size_t size) {
    if (size > 1) {
        quick_sort(arr, 0, size - 1);
    }
}

bool array_binary_search(const int* arr, std::size_t size, int target,
                         std::size_t& out_index) {
    std::size_t first = 0;
    std::size_t last = size;
    while (first < last) {
        const auto middle = first + (last - first) / 2;
        if (arr[middle] < target) {
            first = middle + 1;
        } else {
            last = middle;
        }
    }
    if (first == size || arr[first] != target) {
        return false;
    }
    out_index = first;
    return true;
}

int array_kth_smallest(int* arr, std::size_t size, std::size_t k) {
    if (k == 0 || k > size) {
        return 0;
    }
    if (std::is_sorted(arr, arr + size)) {
        return arr[k - 1];
    }

    int* copy = array_create(size);
    std::copy_n(arr, size, copy);
    array_quick_sort(copy, size);
    const int result = copy[k - 1];
    array_delete(copy);
    return result;
}

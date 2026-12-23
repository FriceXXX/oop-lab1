#include "array_ops.h"

#include <iostream>
#include <limits>
#include <new>

namespace {
bool read_int(const char* prompt, int& value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            return true;
        }
        if (std::cin.eof() || std::cin.bad()) {
            return false;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter an integer.\n";
    }
}

void array_print(const int* arr, std::size_t size) {
    std::cout << "Size " << size << ":";
    for (std::size_t i = 0; i < size; ++i) {
        std::cout << ' ' << arr[i];
    }
    std::cout << '\n';
}

bool operate(int command, int*& arr, std::size_t& size) {
    int number = 0;
    int position = 0;
    switch (command) {
    case 1: {
        if (!read_int("Size: ", number)) return false;
        if (number < 0) break;
        const auto count = static_cast<std::size_t>(number);
        int* replacement = array_create(count);
        for (std::size_t i = 0; i < count; ++i) {
            if (!read_int("Value: ", replacement[i])) {
                array_delete(replacement);
                return false;
            }
        }
        array_delete(arr);
        arr = replacement;
        size = count;
        array_print(arr, size);
        return true;
    }
    case 2:
    case 6:
        array_print(arr, size);
        return true;
    case 3:
        if (!read_int("Index (0-based): ", position)) return false;
        if (position < 0 || static_cast<std::size_t>(position) > size) break;
        if (!read_int("Value: ", number)) return false;
        arr = array_insert(arr, size, static_cast<std::size_t>(position), number);
        array_print(arr, size);
        return true;
    case 4:
        if (!read_int("Index (0-based): ", position)) return false;
        if (position < 0 || static_cast<std::size_t>(position) >= size) break;
        arr = array_remove(arr, size, static_cast<std::size_t>(position));
        array_print(arr, size);
        return true;
    case 5:
        if (!read_int("New size: ", number)) return false;
        if (number < 0) break;
        arr = array_resize(arr, size, static_cast<std::size_t>(number));
        size = static_cast<std::size_t>(number);
        array_print(arr, size);
        return true;
    case 7:
        array_quick_sort(arr, size);
        array_print(arr, size);
        if (!read_int("k (1-based): ", number)) return false;
        if (number <= 0 || static_cast<std::size_t>(number) > size) break;
        std::cout << "k-th smallest: "
                  << array_kth_smallest(arr, size, static_cast<std::size_t>(number))
                  << '\n';
        return true;
    case 8: {
        if (!read_int("Search value: ", number)) return false;
        array_quick_sort(arr, size);
        array_print(arr, size);
        std::size_t index = 0;
        if (array_binary_search(arr, size, number, index)) {
            std::cout << "Found " << arr[index] << " at sorted index " << index << '\n';
        } else {
            std::cout << "Value not found.\n";
        }
        return true;
    }
    default:
        std::cout << "Unknown menu option.\n";
        return true;
    }
    std::cout << "Number is out of range.\n";
    return true;
}
}

int main() {
    int* arr = nullptr;
    std::size_t size = 0;
    int command = 0;
    do {
        std::cout << "\n1 Create  2 Print  3 Insert  4 Remove  5 Resize  6 Print\n"
                     "7 Quicksort and k-th smallest  8 Binary search  0 Exit\n";
        if (!read_int("> ", command) || command == 0) break;
        try {
            if (!operate(command, arr, size)) break;
        } catch (const std::bad_alloc&) {
            std::cout << "Insufficient memory.\n";
        }
    } while (true);
    array_delete(arr);
}

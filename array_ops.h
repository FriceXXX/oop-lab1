#pragma once

#include <cstddef>

int* array_create(std::size_t size);
void array_delete(int*& arr);
int* array_resize(int* arr, std::size_t size, std::size_t new_size);
int* array_insert(int* arr, std::size_t& size, std::size_t pos, int value);
int* array_remove(int* arr, std::size_t& size, std::size_t pos);

void array_quick_sort(int* arr, std::size_t size);
bool array_binary_search(const int* arr, std::size_t size, int target,
                         std::size_t& out_index);
int array_kth_smallest(int* arr, std::size_t size, std::size_t k);

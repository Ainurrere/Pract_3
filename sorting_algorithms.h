#ifndef SORTING_ALGORITHMS_H
#define SORTING_ALGORITHMS_H

#include <cstdint>

// Структура для хранения результатов сортировки
struct SortResult {
    uint64_t comparisons;
    uint64_t swaps;
};

// Прототипы функций сортировки
SortResult bubbleSort(int* arr, int n);
SortResult insertionSort(int* arr, int n);
SortResult selectionSort(int* arr, int n);
SortResult shellSort(int* arr, int n);
SortResult mergeSort(int* arr, int n);

#endif
#include "sorting_algorithms.h"
#include <algorithm>

SortResult bubbleSort(int* arr, int n) {
    SortResult result = {0, 0};
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            result.comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                result.swaps++;
            }
        }
    }
    return result;
}

SortResult insertionSort(int* arr, int n) {
    SortResult result = {0, 0};
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        result.comparisons++;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            result.swaps++;
            j--;
            if (j >= 0) result.comparisons++;
        }
        arr[j + 1] = key;
    }
    return result;
}

SortResult selectionSort(int* arr, int n) {
    SortResult result = {0, 0};
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            result.comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
            result.swaps++;
        }
    }
    return result;
}

SortResult shellSort(int* arr, int n) {
    SortResult result = {0, 0};
    int gaps[] = {82901, 36845, 16375, 7278, 3235, 1438, 639, 284, 126, 56, 25, 11, 5, 2, 1}; 
    int gaps_count = 15;
    
    for (int g = 0; g < gaps_count; g++) {
        int gap = gaps[g];
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap; j -= gap) {
                result.comparisons++;
                if (arr[j - gap] <= temp) break;
                arr[j] = arr[j - gap];
                result.swaps++;
            }
            arr[j] = temp;
        }
    }
    return result;
}

void merge(int* arr, int left, int mid, int right, int* temp, SortResult& result) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        result.comparisons++;
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
        result.swaps++;
    }
    while (i <= mid) { temp[k++] = arr[i++]; result.swaps++; }
    while (j <= right) { temp[k++] = arr[j++]; result.swaps++; }
    for (i = left; i <= right; i++) { arr[i] = temp[i]; result.swaps++; }
}

void mergeSortRecursive(int* arr, int left, int right, int* temp, SortResult& result) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortRecursive(arr, left, mid, temp, result);
        mergeSortRecursive(arr, mid + 1, right, temp, result);
        merge(arr, left, mid, right, temp, result);
    }
}

// Функция быстрой сортировки по схеме Хоара 

SortResult mergeSort(int* arr, int n) {
    SortResult result = {0, 0};
    int* temp = new int[n];
    mergeSortRecursive(arr, 0, n - 1, temp, result);
    delete[] temp;
    return result;
}
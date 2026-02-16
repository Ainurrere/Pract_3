#include "utils.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// Глобальная инициализация генератора случайных чисел
namespace {
    bool random_initialized = false;
    void initRandom() {
        if (!random_initialized) {
            srand(time(nullptr));
            random_initialized = true;
        }
    }
}

void generateUniform(int* arr, int n, int min, int max) {
    initRandom();  // Инициализируем один раз
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min);
    }
}

void generateSorted(int* arr, int n, int min, int max) {
    generateUniform(arr, n, min, max);
    sort(arr, arr + n);
}

void generateReverseSorted(int* arr, int n, int min, int max) {
    generateUniform(arr, n, min, max);
    sort(arr, arr + n, greater<int>());
}

void generatePartiallySorted(int* arr, int n, int min, int max) {
    
    generateSorted(arr, n, min, max);
    
    // Выполняем N * 0.05 случайных обменов
    int swaps_count = static_cast<int>(n * 0.05);
    initRandom();  // Используем уже инициализированный генератор
    
    for (int i = 0; i < swaps_count; i++) {
        // Выбираем два случайных индекса
        int idx1 = rand() % n;
        int idx2 = rand() % n;
        
        // Обмен значениями (если индексы разные)
        if (idx1 != idx2) {
            int temp = arr[idx1];
            arr[idx1] = arr[idx2];
            arr[idx2] = temp;
        }
    }
}

void saveToFile(const char* filename, int* arr, int n) {
    ofstream file(filename);
    if (!file) {
        cerr << "Ошибка открытия файла для записи: " << filename << endl;
        return;
    }
    
    file << n << endl;
    for (int i = 0; i < n; i++) {
        file << arr[i] << " ";
        if ((i + 1) % 20 == 0) file << endl;
    }
    file.close();
}

int* readFromFile(const char* filename, int& n) {
    ifstream file(filename);
    if (!file) {
        cerr << "Ошибка открытия файла для чтения: " << filename << endl;
        n = 0;
        return nullptr;
    }
    
    file >> n;
    int* arr = new int[n];
    
    for (int i = 0; i < n; i++) {
        file >> arr[i];
    }
    
    file.close();
    return arr;
}

int* copyArray(int* arr, int n) {
    int* copy = new int[n];
    for (int i = 0; i < n; i++) {
        copy[i] = arr[i];
    }
    return copy;
}

bool isSorted(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}

void printArray(int* arr, int n, int limit) {
    int print_limit = min(n, limit);
    cout << "Первые " << print_limit << " элементов: ";
    for (int i = 0; i < print_limit; i++) {
        cout << arr[i] << " ";
    }
    if (n > limit) {
        cout << "... (всего " << n << " элементов)";
    }
    cout << endl;
}
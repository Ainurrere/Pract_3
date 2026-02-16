#ifndef UTILS_H
#define UTILS_H

#include <cstdint>

// Генерация случайных чисел в диапазоне
void generateUniform(int* arr, int n, int min, int max);

// Генерация отсортированного по возрастанию массива
void generateSorted(int* arr, int n, int min, int max);

// Генерация отсортированного по убыванию массива
void generateReverseSorted(int* arr, int n, int min, int max);

// Генерация частично отсортированного массива (95% упорядочено)
void generatePartiallySorted(int* arr, int n, int min, int max);

// Сохранение массива в файл
void saveToFile(const char* filename, int* arr, int n);

// Чтение массива из файла
int* readFromFile(const char* filename, int& n);

// Копирование массива
int* copyArray(int* arr, int n);

// Проверка отсортированности массива
bool isSorted(int* arr, int n);

// Вывод массива (частично для больших массивов)
void printArray(int* arr, int n, int limit = 20);

#endif
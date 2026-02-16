#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include "sorting_algorithms.h"
#include "utils.h"

using namespace std;
using namespace std::chrono;

struct TestConfig {
    int N;
    int min_val;
    int max_val;
    const char* filename;
};

// Функция для тестирования одного алгоритма
void testAlgorithm(const char* algoName, int* original, int N, 
                   SortResult (*sortFunc)(int*, int),
                   ofstream& outFile, 
                   uint64_t& avgTime, 
                   uint64_t& avgComparisons, 
                   uint64_t& avgSwaps) {
    
    const int RUNS = 10;
    uint64_t totalTime = 0;
    uint64_t totalComparisons = 0;
    uint64_t totalSwaps = 0;
    
    cout << "Тестируем " << algoName << " (N=" << N << "): ";
    
    for (int run = 0; run < RUNS; run++) {
        // Создаем копию исходного массива
        int* arr = copyArray(original, N);
        
        // Замеряем время
        auto start = high_resolution_clock::now();
        SortResult result = sortFunc(arr, N);
        auto end = high_resolution_clock::now();
        
        // Проверяем отсортированность
        if (!isSorted(arr, N)) {
            cout << "Ошибка сортировки! Повторяем попытку..." << endl;
            run--; // Повторяем этот запуск
            delete[] arr;
            continue;
        }
        
        // Считаем микросекунды
        auto duration = duration_cast<microseconds>(end - start);
        totalTime += duration.count();
        totalComparisons += result.comparisons;
        totalSwaps += result.swaps;
        
        delete[] arr;
        cout << ".";
    }
    cout << " OK" << endl;
    
    // Вычисляем средние значения
    avgTime = totalTime / RUNS;
    avgComparisons = totalComparisons / RUNS;
    avgSwaps = totalSwaps / RUNS;
    
    // Выводим в файл
    outFile << algoName << " " << N << endl;
    outFile << "Время: " << avgTime << " мкс" << endl;
    outFile << "Сравнений: " << avgComparisons << endl;
    outFile << "Обменов: " << avgSwaps << endl;
    outFile << "---" << endl;
}

int main() {

    TestConfig configs[] = {
        {100, 900, 1000, "a100.txt"},
        {10000, 900, 10900, "a10000.txt"},
        {100000, 900, 100900, "a100000.txt"},
        
        {100, 900, 1000, "b100.txt"},
        {10000, 900, 10900, "b10000.txt"},
        {100000, 900, 100900, "b100000.txt"},
        
        {100, 900, 1000, "c100.txt"},
        {10000, 900, 10900, "c10000.txt"},
        {100000, 900, 100900, "c100000.txt"},
        
        {100, 900, 1000, "d100.txt"},
        {10000, 900, 10900, "d10000.txt"},
        {100000, 900, 100900, "d100000.txt"}
    };
    
    int num_configs = sizeof(configs) / sizeof(configs[0]);
    
    // Открываем файл для результатов
    ofstream resultFile("results.txt");
    if (!resultFile) {
        cerr << "Ошибка открытия файла results.txt" << endl;
        return 1;
    }
    
    //Генерация и сохранение тестовых данных
    cout << "=== Генерация тестовых данных ===" << endl;
    
    for (int i = 0; i < num_configs; i++) {
        const TestConfig& config = configs[i];
        int* arr = new int[config.N];
        
        // Определяем тип данных по имени файла
        char type = config.filename[0]; // 'a', 'b', 'c' или 'd'
        
        switch (type) {
            case 'a': // равномерное распределение
                generateUniform(arr, config.N, config.min_val, config.max_val);
                break;
            case 'b': // по возрастанию
                generateSorted(arr, config.N, config.min_val, config.max_val);
                break;
            case 'c': // по убыванию
                generateReverseSorted(arr, config.N, config.min_val, config.max_val);
                break;
            case 'd': // частично отсортированный (95% упорядочено)
                generatePartiallySorted(arr, config.N, config.min_val, config.max_val);
                break;
        }
        
        saveToFile(config.filename, arr, config.N);
        cout << "Создан файл: " << config.filename 
             << " (N=" << config.N 
             << ", значения [" << config.min_val << ", " << config.max_val << "))" << endl;
        
        delete[] arr;
    }
    
    cout << "\n=== Тестирование алгоритмов сортировки ===" << endl;
    
    // Шаг 2: Тестирование алгоритмов
    for (int i = 0; i < num_configs; i++) {
        const TestConfig& config = configs[i];
        
        cout << "\n--- Dataset: " << config.filename << " (N=" << config.N << ") ---" << endl;
        resultFile << "\nDataset: " << config.filename << " (N=" << config.N << ")" << endl;
        
        // Читаем данные из файла
        int N;
        int* original = readFromFile(config.filename, N);
        if (!original) continue;
        
        // Определяем тип набора по первой букве имени файла
        char type = config.filename[0];
        string datasetType;
        switch (type) {
            case 'a': datasetType = "равномерное распределение"; break;
            case 'b': datasetType = "отсортировано по возрастанию"; break;
            case 'c': datasetType = "отсортировано по убыванию"; break;
            case 'd': datasetType = "частично отсортированный (95% упорядочено)"; break;
        }
        
        resultFile << "Тип: " << datasetType << endl;
        resultFile << "    Bubble    Insertion    Selection    Shell    Merge" << endl;
        resultFile << "---" << endl;
        
        cout << "Тип данных: " << datasetType << endl;
        
        // Для вывода в табличном формате
        uint64_t times[5] = {0};
        uint64_t comparisons[5] = {0};
        uint64_t swaps[5] = {0};
        
        // Тестируем все алгоритмы для малых N
        if (config.N <= 50000) {
            // Bubble Sort
            testAlgorithm("Bubble", original, N, bubbleSort, resultFile,
                         times[0], comparisons[0], swaps[0]);
            
            // Insertion Sort
            testAlgorithm("Insertion", original, N, insertionSort, resultFile,
                         times[1], comparisons[1], swaps[1]);
            
            // Selection Sort
            testAlgorithm("Selection", original, N, selectionSort, resultFile,
                         times[2], comparisons[2], swaps[2]);
        }
        
        // Shell Sort и Merge Sort тестируем для всех N
        testAlgorithm("Shell", original, N, shellSort, resultFile,
                     times[3], comparisons[3], swaps[3]);
        
        testAlgorithm("Merge", original, N, mergeSort, resultFile,
                     times[4], comparisons[4], swaps[4]);
        
        // Выводим результаты в табличном формате
        cout << "\nРезультаты:" << endl;
        cout << "Алгоритм\tВремя(мкс)\tСравнений\tОбменов" << endl;
        cout << "--------\t----------\t---------\t-------" << endl;
        
        if (config.N <= 50000) {
            cout << "Bubble\t\t" << times[0] << "\t\t" << comparisons[0] << "\t\t" << swaps[0] << endl;
            cout << "Insertion\t" << times[1] << "\t\t" << comparisons[1] << "\t\t" << swaps[1] << endl;
            cout << "Selection\t" << times[2] << "\t\t" << comparisons[2] << "\t\t" << swaps[2] << endl;
        }
        cout << "Shell\t\t" << times[3] << "\t\t" << comparisons[3] << "\t\t" << swaps[3] << endl;
        cout << "Merge\t\t" << times[4] << "\t\t" << comparisons[4] << "\t\t" << swaps[4] << endl;
        
        // Запись в файл results.txt в табличном формате
        resultFile << "Время\t";
        if (config.N <= 50000) {
            resultFile << times[0] << "\t" << times[1] << "\t" << times[2] << "\t";
        } else {
            resultFile << "-\t-\t-\t";
        }
        resultFile << times[3] << "\t" << times[4] << endl;
        
        resultFile << "Сравнений\t";
        if (config.N <= 50000) {
            resultFile << comparisons[0] << "\t" << comparisons[1] << "\t" << comparisons[2] << "\t";
        } else {
            resultFile << "-\t-\t-\t";
        }
        resultFile << comparisons[3] << "\t" << comparisons[4] << endl;
        
        resultFile << "Обменов\t";
        if (config.N <= 50000) {
            resultFile << swaps[0] << "\t" << swaps[1] << "\t" << swaps[2] << "\t";
        } else {
            resultFile << "-\t-\t-\t";
        }
        resultFile << swaps[3] << "\t" << swaps[4] << endl;
        
        delete[] original;
    }
    
    resultFile.close();
    cout << "\n=== Тестирование завершено ===" << endl;
    cout << "Результаты сохранены в results.txt" << endl;

    // проверка
cout << "\n=== Проверка сгенерированных файлов ===" << endl;
for (int i = 0; i < num_configs; i++) {
    const TestConfig& config = configs[i];
    
    // Проверяем существование файла
    ifstream check_file(config.filename);
    if (check_file.good()) {
        int n;
        check_file >> n;
        cout << "✓ " << config.filename << " существует, N=" << n;
    }
}
    
    return 0;

    // 3 файла
}
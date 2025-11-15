#include <iostream>
#include <fstream>
#include <chrono>
#include <set>

using namespace std;
using namespace std::chrono;

// Вывод уникальных элементов массива
void showArrUnique(double* arr, int size) {
    cout << "Массив без дубликатов:" << endl;
    set<double> uniqueElements;
    for (int i = 0; i < size; i++) {
        uniqueElements.insert(arr[i]);
    }

    int counter = 0;
    for (const auto& element : uniqueElements) {
        cout << element << " ";
        counter++;
        if (counter % 10 == 0) cout << endl;
    }
    cout << endl << "Всего уникальных элементов: " << uniqueElements.size() << endl;
}
//Копирование одного массива в другой
double* copyArray(double* original, int size) {
    double* copy = new double[size];
    for (int i = 0; i < size; i++) {
        copy[i] = original[i];
    }
    return copy;
}

//Сортировка выбором
void choiceSwap(double* arr, int size) {
    cout << "\n=== СОРТИРОВКА ВЫБОРОМ ===" << endl;

    auto start = high_resolution_clock::now();
    int swapNums = 0;
    int compareNums = 0;

    for (int i = 0; i < size; ++i) {
        int minValueIndex = i;
        for (int j = i + 1; j < size; ++j) {
            compareNums++;
            if (arr[minValueIndex] > arr[j]) {
                minValueIndex = j;
            }
        }
        if (minValueIndex != i) {
            double tempValue = arr[minValueIndex];
            arr[minValueIndex] = arr[i];
            arr[i] = tempValue;
            ++swapNums;
        }
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);

    cout << "Время выполнения: " << duration.count() << " микросекунд" << endl;
    cout << "Количество сравнений: " << compareNums << endl;
    cout << "Количество перестановок: " << swapNums << endl;
}

//Быстрая сортировка
void quickSort(double* arr, int First, int Last, int& compareNums, int& swapNums) {
    if (First >= Last) return;

    int h = 1;
    bool Condition = true;
    int Index = First;
    int ContrIndex = Last;

    while (Index != ContrIndex) {
        compareNums++;
        if (((arr[Index] > arr[ContrIndex]) == Condition)) {
            double tempVal = arr[Index];
            arr[Index] = arr[ContrIndex];
            arr[ContrIndex] = tempVal;
            swapNums++;


            int tempIndex = Index;
            Index = ContrIndex;
            ContrIndex = tempIndex;

            h = -h;
            Condition = !Condition;
        }

        if (h == 1) {
            ContrIndex--;
        }
        else {
            ContrIndex++;
        }
    }
    quickSort(arr, First, Index - 1, compareNums, swapNums);
    quickSort(arr, Index + 1, Last, compareNums, swapNums);
}
void quickSortWrapper(double* arr, int size) {
    cout << "\n=== БЫСТРАЯ СОРТИРОВКА ===" << endl;

    auto start = high_resolution_clock::now();
    int compareNums = 0;
    int swapNums = 0;

    quickSort(arr, 0, size - 1, compareNums, swapNums);

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);

    cout << "Время выполнения: " << duration.count() << " микросекунд" << endl;
    cout << "Количество сравнений: " << compareNums << endl;
    cout << "Количество перестановок: " << swapNums << endl;
}

//Пузырьковая сортировка
void bubbleSort(double* arr, int size) {
    cout << "\n=== СОРТИРОВКА ПУЗЫРЬКОМ ===" << endl;

    auto start = high_resolution_clock::now();
    int swapNums = 0;
    int compareNums = 0;

    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            compareNums++;
            if (arr[j] > arr[j + 1]) {
                double temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapNums++;
            }
        }
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);

    cout << "Время выполнения: " << duration.count() << " микросекунд" << endl;
    cout << "Количество сравнений: " << compareNums << endl;
    cout << "Количество перестановок: " << swapNums << endl;
}


int main() {
    setlocale(LC_ALL, "Russian");

    // Обработка первого файла
    const char* filename1 = "C:/Users/user/Desktop/Алгоритмы сортировки/Москва_2021.txt";
    cout << "=== ОБРАБОТКА ФАЙЛА: Москва_2021.txt ===" << endl;

    ifstream countFile1(filename1);
    if (!countFile1.is_open()) {
        cerr << "Ошибка открытия файла для подсчета!" << endl;
        return 1;
    }
    int count1 = 0;
    double number;
    while (countFile1 >> number) {
        count1++;
    }
    countFile1.close();
    if (count1 == 0) {
        cout << "Файл пуст!" << endl;
        return 0;
    }

    double* arr1 = new double[count1];
    ifstream readFile1(filename1);
    if (!readFile1.is_open()) {
        cerr << "Ошибка открытия файла для чтения!" << endl;
        delete[] arr1;
        return 1;
    }
    for (int i = 0; i < count1; i++) {
        readFile1 >> arr1[i];
    }
    readFile1.close();

    // Тестируем сортировку выбором на первом файле
    double* arr1_copy1 = copyArray(arr1, count1);
    choiceSwap(arr1_copy1, count1);
    showArrUnique(arr1_copy1, count1);
    delete[] arr1_copy1;

    // Тестируем быструю сортировку на первом файле
    double* arr1_copy2 = copyArray(arr1, count1);
    quickSortWrapper(arr1_copy2, count1);
    showArrUnique(arr1_copy2, count1);
    delete[] arr1_copy2;

    // Тестируем пузырьковую сортировку на первом файле
    double* arr1_copy3 = copyArray(arr1, count1);
    bubbleSort(arr1_copy3, count1);
    showArrUnique(arr1_copy3, count1);
    delete[] arr1_copy3;

    delete[] arr1;

    cout << "\n" << string(60, '=') << endl;
    cout << "=== ОБРАБОТКА ФАЙЛА: ПроизвольныйНаборЧисел.txt ===" << endl;

    // Обработка второго файла
    const char* filename2 = "C:/Users/user/Desktop/Алгоритмы сортировки/ПроизвольныйНаборЧисел.txt";

    ifstream countFile2(filename2);
    if (!countFile2.is_open()) {
        cerr << "Ошибка открытия второго файла для подсчета!" << endl;
        return 1;
    }
    int count2 = 0;
    while (countFile2 >> number) {
        count2++;
    }
    countFile2.close();
    if (count2 == 0) {
        cout << "Второй файл пуст!" << endl;
        return 0;
    }

    double* arr2 = new double[count2];

    ifstream readFile2(filename2);
    if (!readFile2.is_open()) {
        cerr << "Ошибка открытия второго файла для чтения!" << endl;
        delete[] arr2;
        return 1;
    }
    for (int i = 0; i < count2; i++) {
        readFile2 >> arr2[i];
    }
    readFile2.close();

    // Тестируем сортировку выбором на втором файле
    double* arr2_copy1 = copyArray(arr2, count2);
    choiceSwap(arr2_copy1, count2);
    showArrUnique(arr2_copy1, count2);
    delete[] arr2_copy1;

    // Тестируем быструю сортировку на втором файле
    double* arr2_copy2 = copyArray(arr2, count2);
    quickSortWrapper(arr2_copy2, count2);
    showArrUnique(arr2_copy2, count2);
    delete[] arr2_copy2;

    // Тестируем пузырьковую сортировку на втором файле
    double* arr2_copy3 = copyArray(arr2, count2);
    bubbleSort(arr2_copy3, count2);
    showArrUnique(arr2_copy3, count2);
    delete[] arr2_copy3;

    delete[] arr2;

    return 0;
}
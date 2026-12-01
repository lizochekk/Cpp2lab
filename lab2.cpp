// lab2.cpp
// g++ -std=c++17 -O2 lab2.cpp -o lab2

#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
#include <iomanip>
#include <clocale>          
#ifdef _WIN32
#include <windows.h>    
#endif

using namespace std;

vector<int> originalArr;
vector<int> sortedArr;

void initLocale() {
#ifdef _WIN32
    // Консоль должна использовать ту же кодировку, в которой сохранён файл (Windows-1251).
    // GetACP() возвращает системную кодировку Windows, поэтому меню будет читаемым
    // и при обычном запуске, и при отладке.
    UINT cp = GetACP();
    SetConsoleOutputCP(cp);
    SetConsoleCP(cp);
#endif
    setlocale(LC_CTYPE, "");
}

// bubbleSort
void bubbleSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j)
            if (a[j] > a[j + 1]) { swap(a[j], a[j + 1]); swapped = true; }
        if (!swapped) break;
    }
}

// shakerSort
void shakerSort(vector<int>& a) {
    int lo = 0, hi = (int)a.size() - 1;
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int i = lo; i < hi; ++i)
            if (a[i] > a[i + 1]) { swap(a[i], a[i + 1]); swapped = true; }
        if (!swapped) break;
        --hi;
        swapped = false;
        for (int i = hi; i > lo; --i)
            if (a[i - 1] > a[i]) { swap(a[i - 1], a[i]); swapped = true; }
        ++lo;
    }
}

// вставки
void insertionSort(vector<int>& a) {
    for (int i = 1; i < (int)a.size(); ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}

// выборная
void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; ++i) {
        int m = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[m]) m = j;
        if (m != i) swap(a[i], a[m]);
    }
}

//quick
void quickSort(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int pivot = a[(lo + hi) / 2];
    int i = lo, j = hi;
    while (i <= j) {
        while (a[i] < pivot) ++i;
        while (a[j] > pivot) --j;
        if (i <= j) { swap(a[i], a[j]); ++i; --j; }
    }
    quickSort(a, lo, j);
    quickSort(a, i, hi);
}

void findMinMaxLinear(const vector<int>& a, int& mn, int& mx, int& iMn, int& iMx) {
    mn = a[0]; mx = a[0];
    iMn = iMx = 0;
    for (int i = 1; i < (int)a.size(); ++i) {
        if (a[i] < mn) { mn = a[i]; iMn = i; }
        if (a[i] > mx) { mx = a[i]; iMx = i; }
    }
}

// бинарный поиск
int binarySearch(const vector<int>& a, int x) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == x) return mid;
        else if (a[mid] < x) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

//линейный поиск
int linearSearch(const vector<int>& a, int x) {
    for (int i = 0; i < (int)a.size(); ++i)
        if (a[i] == x) return i;
    return -1;
}

void menuCreate() {
    cout << "\n21 Создание массива\n";
    cout << "  1 - случайный массив\n";
    cout << "  2 - ввести массив вручную\n";
    cout << "  0 - отмена\n";
    int c;
    cin >> c;

    if (c == 1) {
        int n, lo, hi;
        cout << "Размер массива N: ";     cin >> n;
        cout << "Нижняя граница: ";       cin >> lo;
        cout << "Верхняя граница: ";      cin >> hi;

        mt19937 gen(random_device{}());
        uniform_int_distribution<> d(lo, hi);
        originalArr.resize(n);
        for (int i = 0; i < n; ++i) originalArr[i] = d(gen);

        cout << "Массив сгенерирован:\n";
        for (int i = 0; i < n; ++i) {
            cout << setw(4) << originalArr[i];
            if ((i + 1) % 20 == 0) cout << '\n';
        }
        cout << '\n';
    } else if (c == 2) {
        int n;
        cout << "Размер массива N: ";     cin >> n;
        originalArr.resize(n);
        cout << "Введите " << n << " целых чисел:\n";
        for (int i = 0; i < n; ++i) {
            cout << "  a[" << i << "] = ";
            cin >> originalArr[i];
        }
    } else {
        return;
    }

    sortedArr = originalArr;
    sort(sortedArr.begin(), sortedArr.end());
}

void menuSorts() {
    if (originalArr.empty()) { cout << "Сначала создайте массив\n"; return; }
    cout << "\n 2 Сравнение сортировок\n";

    int reps;
    cout << "Сколько раз повторить каждый замер: "; cin >> reps;

    {
        long long total = 0;
        for (int r = 0; r < reps; ++r) {
            vector<int> a = originalArr;
            auto t1 = chrono::steady_clock::now();
            bubbleSort(a);
            auto t2 = chrono::steady_clock::now();
            total += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
        }
        cout << "Bubble sort    O(n^2): " << total / reps << " us\n";
    }
    {
        long long total = 0;
        for (int r = 0; r < reps; ++r) {
            vector<int> a = originalArr;
            auto t1 = chrono::steady_clock::now();
            shakerSort(a);
            auto t2 = chrono::steady_clock::now();
            total += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
        }
        cout << "Shaker sort    O(n^2): " << total / reps << " us\n";
    }
    {
        long long total = 0;
        for (int r = 0; r < reps; ++r) {
            vector<int> a = originalArr;
            auto t1 = chrono::steady_clock::now();
            insertionSort(a);
            auto t2 = chrono::steady_clock::now();
            total += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
        }
        cout << "Insertion sort O(n^2): " << total / reps << " us\n";
    }
    {
        long long total = 0;
        for (int r = 0; r < reps; ++r) {
            vector<int> a = originalArr;
            auto t1 = chrono::steady_clock::now();
            selectionSort(a);
            auto t2 = chrono::steady_clock::now();
            total += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
        }
        cout << "Selection sort O(n^2): " << total / reps << " us\n";
    }
    {
        long long total = 0;
        for (int r = 0; r < reps; ++r) {
            vector<int> a = originalArr;
            auto t1 = chrono::steady_clock::now();
            quickSort(a, 0, a.size() - 1);
            auto t2 = chrono::steady_clock::now();
            total += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
        }
        cout << "Quick sort   O(n log n): " << total / reps << " us\n";
    }
}

void menuMinMax() {
    if (originalArr.empty()) { cout << "Сначала создайте массив\n"; return; }
    cout << "\n3 Поиск min/max \n";

    int mn, mx, iMn, iMx;

    auto t1 = chrono::steady_clock::now();
    findMinMaxLinear(originalArr, mn, mx, iMn, iMx);
    auto t2 = chrono::steady_clock::now();
    auto us1 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Неотсортированный: min=" << mn << " (idx=" << iMn
         << "), max=" << mx << " (idx=" << iMx << ")\n";
    cout << "  время: " << us1 << " us\n";

    t1 = chrono::steady_clock::now();
    int mnS = sortedArr.front(), mxS = sortedArr.back();
    t2 = chrono::steady_clock::now();
    auto us2 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Отсортированный:   min=" << mnS << " (idx=0), max=" << mxS
         << " (idx=" << sortedArr.size() - 1 << ")\n";
    cout << "  время: " << us2 << " us\n";
}

void menuAverage() {
    if (originalArr.empty()) { cout << "Сначала создайте массив \n"; return; }
    cout << "\n4 Среднее min/max, индексы совпадений \n";

    int mn, mx, iMn, iMx;
    findMinMaxLinear(originalArr, mn, mx, iMn, iMx);
    int avg = (int)((mn + mx) / 2.0 + 0.5);

    cout << "min=" << mn << ", max=" << mx
         << ", среднее = " << avg << '\n';

    auto t1 = chrono::steady_clock::now();
    vector<int> idx;
    for (int i = 0; i < (int)originalArr.size(); ++i)
        if (originalArr[i] == avg) idx.push_back(i);
    auto t2 = chrono::steady_clock::now();
    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Индексы элементов, равных " << avg << ": ";
    if (idx.empty()) cout << "нет\n";
    else {
        for (int i = 0; i < (int)idx.size(); ++i) cout << idx[i] << ' ';
        cout << "\nКоличество: " << idx.size() << '\n';
    }
    cout << "Время поиска: " << us << " us\n";
}

void menuCountLess() {
    if (sortedArr.empty()) { cout << "Сначала создайте массив \n"; return; }
    cout << "\n5 Количество элементов < a \n";
    int a;
    cout << "a = "; cin >> a;

    auto t1 = chrono::steady_clock::now();
    int lessA = 0;
    for (int i = 0; i < (int)sortedArr.size(); ++i)
        if (sortedArr[i] < a) ++lessA;
    auto t2 = chrono::steady_clock::now();
    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Элементов < " << a << ": " << lessA
         << "  (время " << us << " us)\n";
}

void menuCountMore() {
    if (sortedArr.empty()) { cout << "Сначала создайте массив \n"; return; }
    cout << "\n6 Количество элементов > b \n";
    int b;
    cout << "b = "; cin >> b;

    auto t1 = chrono::steady_clock::now();
    int greaterB = 0;
    for (int i = 0; i < (int)sortedArr.size(); ++i)
        if (sortedArr[i] > b) ++greaterB;
    auto t2 = chrono::steady_clock::now();
    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Элементов > " << b << ": " << greaterB
         << "  (время " << us << " us)\n";
}

// Бинарный поиск со счётчиком сравнений
int binarySearchCount(const vector<int>& a, int x, long long& steps) {
    steps = 0;
    int lo = 0, hi = (int)a.size() - 1;
    while (lo <= hi) {
        ++steps;
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == x) return mid;
        else if (a[mid] < x) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

// Линейный поиск со счётчиком сравнений
int linearSearchCount(const vector<int>& a, int x, long long& steps) {
    steps = 0;
    for (int i = 0; i < (int)a.size(); ++i) {
        ++steps;
        if (a[i] == x) return i;
    }
    return -1;
}

void menuSearch() {
    if (sortedArr.empty()) { cout << "Сначала создайте массив \n"; return; }
    cout << "\n7 Бинарный поиск vs линейный \n";
    int x;
    cout << "Задайте искомое число X: "; cin >> x;

    int reps;
    cout << "Сколько раз повторить поиск: "; cin >> reps;
    if (reps <= 0) { cout << "Число повторов должно быть больше нуля.\n"; return; }

    long long totalBinNs = 0, binSteps = 0;
    int binIdx = -1;
    for (int r = 0; r < reps; ++r) {
        long long steps = 0;
        auto t1 = chrono::steady_clock::now();
        binIdx = binarySearchCount(sortedArr, x, steps);
        auto t2 = chrono::steady_clock::now();
        totalBinNs += chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();
        binSteps += steps;
    }

    long long totalLinNs = 0, linSteps = 0;
    int linIdx = -1;
    for (int r = 0; r < reps; ++r) {
        long long steps = 0;
        auto t1 = chrono::steady_clock::now();
        linIdx = linearSearchCount(originalArr, x, steps);
        auto t2 = chrono::steady_clock::now();
        totalLinNs += chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();
        linSteps += steps;
    }

    cout << "Бинарный поиск: индекс = " << binIdx
         << ", сравнений = " << binSteps / reps
         << ", среднее время = " << totalBinNs / reps << " ns\n";
    cout << "Линейный поиск: индекс (в исходном) = " << linIdx
         << ", сравнений = " << linSteps / reps
         << ", среднее время = " << totalLinNs / reps << " ns\n";
}

void menuSwap() {
    if (originalArr.empty()) { cout << "Сначала создайте массив \n"; return; }
    cout << "\n8 Обмен двух элементов\n";
    int i, j;
    cout << "Индекс i: "; cin >> i;
    cout << "Индекс j: "; cin >> j;
    if (i < 0 || j < 0 || i >= (int)originalArr.size() || j >= (int)originalArr.size()) {
        cout << "Некорректные индексы.\n"; return;
    }

    cout << "До обмена: a[" << i << "]=" << originalArr[i]
         << ", a[" << j << "]=" << originalArr[j] << '\n';

    int reps;
    cout << "Сколько раз повторить обмен: "; cin >> reps;

    long long total = 0;
    for (int r = 0; r < reps; ++r) {
        auto t1 = chrono::steady_clock::now();
        swap(originalArr[i], originalArr[j]);
        auto t2 = chrono::steady_clock::now();
        total += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }

    cout << "После обмена: a[" << i << "]=" << originalArr[i]
         << ", a[" << j << "]=" << originalArr[j] << '\n';
    cout << "Среднее время обмена: " << total / reps << " us\n";

    sortedArr = originalArr;
    sort(sortedArr.begin(), sortedArr.end());
}

void menuIndividual() {
    if (originalArr.empty()) { cout << "Сначала создайте массив (п.1).\n"; return; }
    cout << "\n=== [9] Индивидуальное: удаление элементов, кратных 3 ===\n";

    vector<int> a = originalArr;
    int replacements = 0;

    auto t1 = chrono::steady_clock::now();
    for (int i = 0; i < (int)a.size(); ++i) {
        if (a[i] % 3 == 0) {
            a[i] = 0;
            ++replacements;
        }
    }
    auto t2 = chrono::steady_clock::now();
    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Исходный массив:\n";
    for (int i = 0; i < (int)originalArr.size(); ++i) {
        cout << setw(4) << originalArr[i];
        if ((i + 1) % 20 == 0) cout << '\n';
    }
    cout << '\n';

    cout << "Новый массив (кратные 3 заменены нулями):\n";
    for (int i = 0; i < (int)a.size(); ++i) {
        cout << setw(4) << a[i];
        if ((i + 1) % 20 == 0) cout << '\n';
    }
    cout << '\n';

    cout << "Количество произведённых замен: " << replacements << '\n';
    cout << "Время обработки: " << us << " us\n";
}

void printMenu() {
    cout << " 1 - Создать массив\n";
    cout << " 2 - Bubble / Shaker / Insertion / Selection + Quick\n";
    cout << " 3 - Поиск min/max (отсорт. и неотсорт.)\n";
    cout << " 4 - Среднее min/max, индексы и количество\n";
    cout << " 5 - Количество элементов < a (в отсорт.)\n";
    cout << " 6 - Количество элементов > b (в отсорт.)\n";
    cout << " 7 - Бинарный поиск vs линейный\n";
    cout << " 8 - Обмен двух элементов по индексам\n";
    cout << " 9 - Индивидуальное: удаление элементов, кратных 3\n";
    cout << " 0 - Выход\n";
}

int main() {
    initLocale(); 
    while (true) {
        printMenu();
        cout << "Выбор: ";
        int c;
        cin >> c;
        switch (c) {
            case 1: menuCreate();     break;
            case 2: menuSorts();      break;
            case 3: menuMinMax();     break;
            case 4: menuAverage();    break;
            case 5: menuCountLess();  break;
            case 6: menuCountMore();  break;
            case 7: menuSearch();     break;
            case 8: menuSwap();       break;
            case 9: menuIndividual(); break;
            case 0: cout << "Выход.\n"; return 0;
            default: cout << "Нет такого пункта.\n";
        }
    }
}
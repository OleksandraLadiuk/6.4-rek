#include <iostream>
#include <iomanip>
#include <cmath>
#include <windows.h>
using namespace std;

// --- Рекурсивне введення ---
void inputArrayRec(int* arr, int i, int n) {
    if (i == n) return;
    cout << "arr[" << i << "] = ";
    cin >> arr[i];
    inputArrayRec(arr, i + 1, n);
}

// --- Рекурсивний вивід ---
void printArrayRec(const int* arr, int i, int n) {
    if (i == n) {
        cout << endl;
        return;
    }
    cout << setw(5) << arr[i];
    printArrayRec(arr, i + 1, n);
}

// --- Мінімальний за модулем ---
int minAbsRec(const int* arr, int i, int n) {
    if (i == n - 1) return abs(arr[i]);
    return min(abs(arr[i]), minAbsRec(arr, i + 1, n));
}

// --- Пошук першого нуля ---
int findZeroRec(const int* arr, int i, int n) {
    if (i == n) return -1;
    if (arr[i] == 0) return i;
    return findZeroRec(arr, i + 1, n);
}

// --- Сума після нуля ---
int sumAfterZeroRec(const int* arr, int i, int n) {
    if (i == n) return 0;
    return abs(arr[i]) + sumAfterZeroRec(arr, i + 1, n);
}

// --- Перетворення масиву ---
void splitEvenRec(const int* arr, int* temp, int i, int& idx) {
    if (i < 0) return;
    if (i % 2 == 0) temp[idx++] = arr[i];
    splitEvenRec(arr, temp, i - 1, idx);
}

void splitOddRec(const int* arr, int* temp, int i, int& idx) {
    if (i < 0) return;
    if (i % 2 != 0) temp[idx++] = arr[i];
    splitOddRec(arr, temp, i - 1, idx);
}

void transformRec(int* arr, int n) {
    int* temp = new int[n];
    int idx = 0;

    splitEvenRec(arr, temp, n - 1, idx);
    splitOddRec(arr, temp, n - 1, idx);

    for (int i = 0; i < n; i++)
        arr[i] = temp[i];

    delete[] temp;
}

int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "n = ";
    cin >> n;

    int* arr = new int[n];

    inputArrayRec(arr, 0, n);

    cout << "\nПочатковий масив:\n";
    printArrayRec(arr, 0, n);

    cout << "Мінімальний за модулем = " << minAbsRec(arr, 0, n) << endl;

    int zeroPos = findZeroRec(arr, 0, n);
    if (zeroPos != -1)
        cout << "Сума після нуля = " << sumAfterZeroRec(arr, zeroPos + 1, n) << endl;
    else
        cout << "Нуля немає\n";

    transformRec(arr, n);

    cout << "\nМодифікований масив:\n";
    printArrayRec(arr, 0, n);

    delete[] arr;
    return 0;
}

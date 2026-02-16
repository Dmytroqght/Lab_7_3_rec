// Lab_7_3_rec.cpp 


#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

void InputRecursive(double** a, const int rowCount, const int colCount, int i = 0, int j = 0);
void PrintRecursive(double** a, const int rowCount, const int colCount, int i = 0, int j = 0);
void SwapRowsRecursive(double** a, const int row1, const int row2, const int colCount, int j = 0);
int FindNonZeroPivotRecursive(double** a, const int rowCount, const int k, int i);
void EliminateRowsRecursive(double** a, const int rowCount, const int colCount, const int k, int i);
void ScaleRowRecursive(double** a, const int colCount, const int k, const double divisor, int j = 0);
void SubtractRowRecursive(double** a, const int colCount, const int i, const int k, const double factor, int j = 0);
void Part1_TransformRecursive(double** a, const int rowCount, const int colCount, int k = 0);
double SumRowRecursive(double** a, const int row, const int colCount, int j = 0);
int Part2_CountRowsRecursive(double** a, const int rowCount, const int colCount, const double threshold, int i = 0);

int main() {
    int rowCount, colCount;
    double threshold;

    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    double** a = new double* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new double[colCount];

    cout << "Enter matrix elements:" << endl;
    cout << endl;
    InputRecursive(a, rowCount, colCount);

    cout << "Initial matrix:";
    cout << endl;
    PrintRecursive(a, rowCount, colCount);

    Part1_TransformRecursive(a, rowCount, colCount);

    cout << "Matrix after transformation to upper triangular form:";
    cout << endl;
    PrintRecursive(a, rowCount, colCount);

    cout << "threshold = "; cin >> threshold;
    cout << endl;

    int count = Part2_CountRowsRecursive(a, rowCount, colCount, threshold);
    cout << "Number of rows with average < " << threshold << ": " << count << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}
void InputRecursive(double** a, const int rowCount, const int colCount, int i, int j) {
    if (i == rowCount) return; // Базовий вихід

    cout << "a[" << i << "][" << j << "] = ";
    cin >> a[i][j];

    if (j + 1 < colCount)
        InputRecursive(a, rowCount, colCount, i, j + 1);
    else {
        cout << endl;
        InputRecursive(a, rowCount, colCount, i + 1, 0);
    }
}
void PrintRecursive(double** a, const int rowCount, const int colCount, int i, int j) {
    if (i == rowCount) { cout << endl; return; }
    if (j == 0) cout << endl;

    cout << setw(10) << fixed << setprecision(4) << a[i][j];

    if (j + 1 < colCount)
        PrintRecursive(a, rowCount, colCount, i, j + 1);
    else {
        cout << endl;
        PrintRecursive(a, rowCount, colCount, i + 1, 0);
    }
}
int FindNonZeroPivotRecursive(double** a, const int rowCount, const int k, int i) {
    const double epsilon = 1e-10;
    if (i == rowCount) return -1;
    if (fabs(a[i][k]) > epsilon) return i;
    return FindNonZeroPivotRecursive(a, rowCount, k, i + 1);
}
void SwapRowsRecursive(double** a, const int row1, const int row2, const int colCount, int j) {
    if (j == colCount) return;
    swap(a[row1][j], a[row2][j]);
    SwapRowsRecursive(a, row1, row2, colCount, j + 1);
}
void ScaleRowRecursive(double** a, const int colCount, const int k, const double divisor, int j) {
    if (j == colCount) return;
    a[k][j] /= divisor;
    ScaleRowRecursive(a, colCount, k, divisor, j + 1);
}
void SubtractRowRecursive(double** a, const int colCount, const int i, const int k, const double factor, int j) {
    if (j == colCount) return;
    a[i][j] -= factor * a[k][j];
    SubtractRowRecursive(a, colCount, i, k, factor, j + 1);
}
void EliminateRowsRecursive(double** a, const int rowCount, const int colCount, const int k, int i) {
    if (i == rowCount) return;
    double factor = a[i][k];
    SubtractRowRecursive(a, colCount, i, k, factor, 0);
    EliminateRowsRecursive(a, rowCount, colCount, k, i + 1);
}
void Part1_TransformRecursive(double** a, const int rowCount, const int colCount, int k) {
    if (k >= rowCount || k >= colCount) return;

    int pivotRow = FindNonZeroPivotRecursive(a, rowCount, k, k);
    if (pivotRow != -1) {
        if (pivotRow != k)
            SwapRowsRecursive(a, k, pivotRow, colCount);

        double divisor = a[k][k];
        if (fabs(divisor) > 1e-10)
            ScaleRowRecursive(a, colCount, k, divisor);

        EliminateRowsRecursive(a, rowCount, colCount, k, k + 1);
    }
    Part1_TransformRecursive(a, rowCount, colCount, k + 1);
}
double SumRowRecursive(double** a, const int row, const int colCount, int j) {
    if (j == colCount) return 0;
    return a[row][j] + SumRowRecursive(a, row, colCount, j + 1);
}
int Part2_CountRowsRecursive(double** a, const int rowCount, const int colCount, const double threshold, int i) {
    if (i == rowCount) return 0;

    double average = SumRowRecursive(a, i, colCount) / colCount;
    int current = (average < threshold) ? 1 : 0;

    return current + Part2_CountRowsRecursive(a, rowCount, colCount, threshold, i + 1);
}
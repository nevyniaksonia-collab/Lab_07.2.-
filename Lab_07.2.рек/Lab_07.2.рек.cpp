#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

using namespace std;

void CreateRow(int** a, const int rowNo, const int N, const int Low,
    const int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < N - 1)
        CreateRow(a, rowNo, N, Low, High, colNo + 1);
}

void CreateRows(int** a, const int N, const int Low, const int High, int rowNo)
{
    CreateRow(a, rowNo, N, Low, High, 0);
    if (rowNo < N - 1)
        CreateRows(a, N, Low, High, rowNo + 1);
}

void PrintRow(int** a, const int rowNo, const int N, int colNo)
{
    cout << setw(5) << a[rowNo][colNo];
    if (colNo < N - 1)
        PrintRow(a, rowNo, N, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, const int N, int rowNo)
{
    PrintRow(a, rowNo, N, 0);
    if (rowNo < N - 1)
        PrintRows(a, N, rowNo + 1);
    else
        cout << endl;
}

int MaxIndexRowRecursive(int* row, const int n, int current_max_idx, int j)
{
    if (j >= n)
    {
        return current_max_idx;
    }

    if (row[j] > row[current_max_idx])
    {
        current_max_idx = j;
    }

    return MaxIndexRowRecursive(row, n, current_max_idx, j + 1);
}

int MaxIndexRow(int* row, const int n)
{
    return MaxIndexRowRecursive(row, n, 0, 1);
}

void MoveMaxEvenRowsRecursive(int** a, const int n, int i)
{
    if (i >= n)
    {
        return;
    }

    if (i % 2 == 0)
    {
        int maxCol = MaxIndexRow(a[i], n);

        int temp = a[i][maxCol];
        a[i][maxCol] = a[i][i];
        a[i][i] = temp;
    }

    MoveMaxEvenRowsRecursive(a, n, i + 1);
}

int main()
{
    srand((unsigned)time(NULL));
    int Low = -10, High = 20;
    int n;
    cout << "n = "; cin >> n;

    int** a = new int* [n];
    for (int i = 0; i < n; i++)
        a[i] = new int[n];

    CreateRows(a, n, Low, High, 0);

    cout << "Original matrix:" << endl;
    cout << endl;
    PrintRows(a, n, 0);

    MoveMaxEvenRowsRecursive(a, n, 0);

    cout << "Modified matrix (max of even rows on diagonal):" << endl;
    cout << endl;
    PrintRows(a, n, 0);

    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}
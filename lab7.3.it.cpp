#include <iostream>
#include <iomanip>
#include <time.h>
#include <climits>
using namespace std;

void Create(int** a, int n, int Low, int High);
void Input(int** a, int n);
void Print(int** a, int n);

int SumRowsWithoutNegatives(int** a, int n);
void MinSumOfParDiag(int** a, int n);

int main()
{
    srand((unsigned)time(NULL));
    int n;
    cout << "Enter matrix size n: ";
    cin >> n;

    int Low = -9, High = 9;

    // створення динамічної квадратної матриці
    int** a = new int* [n];
    for (int i = 0; i < n; i++)
        a[i] = new int[n];

    // вибір способу заповнення
    cout << "Choose input mode: (1) manual, (2) random: ";
    int choice;
    cin >> choice;
    if (choice == 1)
        Input(a, n);
    else
        Create(a, n, Low, High);

    Print(a, n);

    // 1. сума елементів у рядках без від’ємних
    int sum = SumRowsWithoutNegatives(a, n);
    cout << "Sum of elements in rows without negative numbers = " << sum << endl;

    // 2. мінімум серед сум діагоналей, паралельних головній
    MinSumOfParDiag(a, n);

    // звільнення пам’яті
    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// заповнення матриці випадковими числами
void Create(int** a, int n, int Low, int High)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

// введення матриці з клавіатури
void Input(int** a, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
    }
}

// виведення матриці на екран
void Print(int** a, int n)
{
    cout << "\nMatrix:\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// 1. Функція, що повертає суму елементів у рядках без від’ємних елементів
int SumRowsWithoutNegatives(int** a, int n)
{
    int totalSum = 0;

    for (int i = 0; i < n; i++)
    {
        bool hasNegative = false;
        int rowSum = 0;
        for (int j = 0; j < n; j++)
        {
            if (a[i][j] < 0)
                hasNegative = true;
            rowSum += a[i][j];
        }
        if (!hasNegative)
            totalSum += rowSum;
    }

    return totalSum;
}

// 2. Функція, що знаходить мінімальну суму серед діагоналей, які паралельні до головної діагоналі
void MinSumOfParDiag(int** a, int n)
{
    int minSum = INT_MAX;

    // діагоналі над головною
    for (int k = 1; k < n; k++)
    {
        int sum = 0;
        for (int i = 0; i < n - k; i++)
            sum += a[i][i + k];
        if (sum < minSum)
            minSum = sum;
    }

    // діагоналі під головною
    for (int k = 1; k < n; k++)
    {
        int sum = 0;
        for (int i = 0; i < n - k; i++)
            sum += a[i + k][i];
        if (sum < minSum)
            minSum = sum;
    }

    cout << "Minimum among sums of diagonals parallel to the main diagonal = " << minSum << endl;
}
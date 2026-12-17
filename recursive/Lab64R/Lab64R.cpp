// Lab 6_4
// Погонюк Ілля
// Лабораторна робота № 6.4
// Опрацювання динамічного масиву. Рекурсія.
// Варіант 12

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

void Read(double a[], int n, int i);
void Print(const double a[], int n, int i);
int MaxIndex(const double x[], int n, int i, int best);
int FirstPositive(const double x[], int n, int i);
double Sum(const double x[], int n, int i);
void Group(const double x[], int n, int a, int b,
           double result[], int& j, bool inside, int i);

int main()
{
    int n;
    cout << "n (1..100) = ";
    if (!(cin >> n) || n < 1 || n > 100)
        return 1;

    double *a = new double[n];
    cout << "Enter " << n << " numbers: ";
    Read(a, n, 0);
    if (!cin)
    {
        delete[] a;
        return 1;
    }
    cout << "Array: ";
    Print(a, n, 0);
    cout << endl;

    // Номер починається з 1, індекс з 0.
    cout << "Max position = " << MaxIndex(a, n, 1, 0) + 1 << endl;
    int first = FirstPositive(a, n, 0);
    if (first == n)
        cout << "No positive element" << endl;
    else
        cout << "Sum = " << Sum(a, n, first + 1) << endl;

    int left, right;
    cout << "Interval a b: ";
    if (!(cin >> left >> right) || left > right)
    {
        delete[] a;
        return 1;
    }
    double* result = new double[n];
    int j = 0;
    // Спочатку записуємо числа з інтервалу, потім решту.
    Group(a, n, left, right, result, j, true, 0);
    Group(a, n, left, right, result, j, false, 0);
    cout << "Result: ";
    Print(result, n, 0);
    cout << endl;
    delete[] result;
    delete[] a;
    return 0;
}

void Read(double a[], int n, int i)
{
    if (i == n)
        return;
    cin >> a[i];
    Read(a, n, i + 1);
}

void Print(const double a[], int n, int i)
{
    if (i == n)
        return;
    cout << setw(5) << a[i] << " ";
    Print(a, n, i + 1);
}

int MaxIndex(const double x[], int n, int i, int best)
{
    if (i == n)
        return best;
    if (abs(x[i]) > abs(x[best]))
        best = i;
    return MaxIndex(x, n, i + 1, best);
}

int FirstPositive(const double x[], int n, int i)
{
    if (i == n || x[i] > 0)
        return i;
    return FirstPositive(x, n, i + 1);
}

double Sum(const double x[], int n, int i)
{
    if (i >= n)
        return 0;
    return x[i] + Sum(x, n, i + 1);
}

void Group(const double x[], int n, int a, int b,
           double result[], int& j, bool inside, int i)
{
    if (i == n)
        return;
    // trunc відкидає дробову частину.
    double part = trunc(x[i]);
    bool fits = part >= a && part <= b;
    if (fits == inside)
    {
        result[j] = x[i];
        j++;
    }
    Group(x, n, a, b, result, j, inside, i + 1);
}

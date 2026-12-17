// Lab 6_4
// Погонюк Ілля
// Лабораторна робота № 6.4
// Опрацювання динамічного масиву. Ітерація.
// Варіант 12

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

void Read(double a[], int n);
void Print(const double a[], int n);
int MaxIndex(const double x[], int n);
int FirstPositive(const double x[], int n);
double Sum(const double x[], int n, int i);
void Group(const double x[], int n, int a, int b,
           double result[], int& j, bool inside);

int main()
{
    int n;
    cout << "n (1..100) = ";
    if (!(cin >> n) || n < 1 || n > 100)
        return 1;

    double *a = new double[n];
    cout << "Enter " << n << " numbers: ";
    Read(a, n);
    if (!cin)
    {
        delete[] a;
        return 1;
    }
    cout << "Array: ";
    Print(a, n);
    cout << endl;

    // Номер починається з 1, індекс з 0.
    cout << "Max position = " << MaxIndex(a, n) + 1 << endl;
    int first = FirstPositive(a, n);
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
    Group(a, n, left, right, result, j, true);
    Group(a, n, left, right, result, j, false);
    cout << "Result: ";
    Print(result, n);
    cout << endl;
    delete[] result;
    delete[] a;
    return 0;
}

void Read(double a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
}

void Print(const double a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << setw(5) << a[i] << " ";
    }
}

int MaxIndex(const double x[], int n)
{
    int best = 0;
    for (int i = 1; i < n; i++)
        if (abs(x[i]) > abs(x[best]))
            best = i;
    return best;
}

int FirstPositive(const double x[], int n)
{
    for (int i = 0; i < n; i++)
        if (x[i] > 0)
            return i;
    return n;
}

double Sum(const double x[], int n, int i)
{
    double s = 0;
    for (; i < n; i++)
        s += x[i];
    return s;
}

void Group(const double x[], int n, int a, int b,
           double result[], int& j, bool inside)
{
    for (int i = 0; i < n; i++)
    {
        // trunc відкидає дробову частину.
        double part = trunc(x[i]);
        bool fits = part >= a && part <= b;
        if (fits == inside)
        {
            result[j] = x[i];
            j++;
        }
    }
}

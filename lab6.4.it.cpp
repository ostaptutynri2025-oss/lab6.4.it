#include <iostream>
#include <iomanip>
#include <cmath>   
#include <windows.h> 
#include <limits>  

using namespace std;


void Create(double* a, int n)
{
    cout << "Введіть " << n << " дійсних елементів масиву:" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "a[" << i << "] = ";
        cin >> a[i];
    }
    cout << endl;
}

void Print(double* a, int n)
{
    cout << "Масив: ";
    cout << fixed << setprecision(2); 
    for (int i = 0; i < n; i++)
    {
        cout << setw(8) << a[i]; 
    }
    cout << endl;
}

double FindMax(double* a, int n)
{
    if (n <= 0) return -numeric_limits<double>::infinity();

    double max_val = a[0];
    for (int i = 1; i < n; i++)
    {
        if (a[i] > max_val)
        {
            max_val = a[i];
        }
    }
    return max_val;
}

int FindLastPositiveIndex(double* a, int n)
{
    int last_pos_index = -1; 
    for (int i = 0; i < n; i++)
    {
        if (a[i] > 0)
        {
            last_pos_index = i; 
        }
    }
    return last_pos_index;
}

double SumBeforeLastPositive(double* a, int n)
{
    int last_pos_index = FindLastPositiveIndex(a, n);
    double sum = 0;

    if (last_pos_index <= 0)
    {
        return 0;
    }

    for (int i = 0; i < last_pos_index; i++)
    {
        sum += a[i];
    }
    return sum;
}

void CompressArray(double* a, int n, double lower_bound, double upper_bound)
{
    int write_index = 0; 

    for (int read_index = 0; read_index < n; read_index++)
    {
        double module = fabs(a[read_index]); // fabs - для double
        if (module < lower_bound || module > upper_bound)
        {
            a[write_index] = a[read_index];
            write_index++; 
        }
    }

    for (int i = write_index; i < n; i++)
    {
        a[i] = 0.0;
    }
}


int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    double a_bound, b_bound; 

    cout << "Введіть кількість елементів масиву n: ";
    cin >> n;

    if (n <= 0) {
        cout << "Помилка: Розмір масиву має бути більше нуля." << endl;
        return 1;
    }

    cout << "Введіть межі інтервалу [a, b] для видалення елементів:" << endl;
    cout << "a = ";
    cin >> a_bound;
    cout << "b = ";
    cin >> b_bound;

    if (a_bound > b_bound) {
        cout << "Попередження: Нижня межа 'a' більша за верхню 'b'. Міняємо їх місцями." << endl;
        swap(a_bound, b_bound);
    }

    double* arr = new double[n]; 

    Create(arr, n);         // Заповнюємо масив
    Print(arr, n);          // Виводимо початковий масив

    cout << "\n--- Результати обчислень ---" << endl;

    double max_element = FindMax(arr, n);
    cout << "1.1 Максимальний елемент масиву: " << fixed << setprecision(2) << max_element << endl;

    double sum_before = SumBeforeLastPositive(arr, n);
    cout << "1.2 Сума елементів до останнього додатного: " << fixed << setprecision(2) << sum_before << endl;

    CompressArray(arr, n, a_bound, b_bound);
    cout << "\n--- Масив після стиснення (видалені елементи з модулем в ["
        << a_bound << ", " << b_bound << "]) ---" << endl;
    Print(arr, n); 

    delete[] arr;            
    return 0;
}







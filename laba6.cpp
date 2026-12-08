#include <iostream>
using namespace std;

template <typename T>
T doubleValue(T x)
{
    return x * 2;
}

template <typename T>
class Sorter
{
private:
    T arr[100];
    int n;

public:
    Sorter(T a[], int size)
    {
        n = size;
        for (int i = 0; i < n; i++)
        {
            arr[i] = a[i];
        }
    }

    void sortArray()
    {
        for (int i = 0; i < n - 1; i++)
        {
            for (int j = 0; j < n - 1 - i; j++)
            {
                if (arr[j] > arr[j + 1])
                {
                    T temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }

    void print()
    {
        for (int i = 0; i < n; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

int main()
{
    cout << "Task 1" << endl;
    cout << "5 * 2 = " << doubleValue(5) << endl;
    cout << "2.5 * 2 = " << doubleValue(2.5) << endl;

    cout << endl << "Task 2" << endl;

    int a[5] = { 5, 2, 8, 1, 3 };
    Sorter<int> s1(a, 5);
    cout << "Before sorting: ";
    s1.print();
    s1.sortArray();
    cout << "After sorting: ";
    s1.print();

    double b[4] = { 3.5, 1.2, 7.8, 0.4 };
    Sorter<double> s2(b, 4);
    cout << "Before sorting: ";
    s2.print();
    s2.sortArray();
    cout << "After sorting: ";
    s2.print();

    return 0;
}
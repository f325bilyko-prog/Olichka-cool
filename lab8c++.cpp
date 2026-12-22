#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "The number of elements must be greater than 0" << endl;
        return 0;
    }

    vector<int> a(n);

    cout << "Enter the elements: ";
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] < 0)
        {
            sum = sum + a[i];
        }
    }
    cout << "Sum of negative elements: " << sum << endl;

    int maxIndex = max_element(a.begin(), a.end()) - a.begin();
    int minIndex = min_element(a.begin(), a.end()) - a.begin();

    int start = min(minIndex, maxIndex);
    int finish = max(minIndex, maxIndex);

    if (finish - start > 1)
    {
        long long product = 1;
        for (int i = start + 1; i < finish; i++)
        {
            product = product * a[i];
        }
        cout << "Product of elements between max and min: " << product << endl;
    }
    else
    {
        cout << "There are no elements between max and min" << endl;
    }

    sort(a.begin(), a.end());

    cout << "Sorted array: ";
    for (int i = 0; i < n; i++)
    {
        cout << a[i] << " ";
    }
    cout << endl;

    return 0;
}
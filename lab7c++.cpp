#include <iostream>
#include <map>
#include <string>
using namespace std;

int main()
{
    map<string, string> group;

    group["Bilyk"] = "Olha";
    group["Koval"] = "Andriy";
    group["Melnyk"] = "Iryna";
    group["Shevchenko"] = "Taras";
    group["Bondar"] = "Maria";

    string surname;

    cout << "Enter the student's surname: ";
    cin >> surname;

    if (group.count(surname) == 1)
    {
        cout << "Student's name: " << group[surname] << endl;
    }
    else
    {
        cout << "There is no such student in the list" << endl;
    }

    return 0;
}
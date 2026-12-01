#include <iostream>
using namespace std;

class Currency {
protected:
    double amount;

public:
    Currency(double a) {
        amount = a;
    }

    virtual double toEuro() = 0;
    virtual double toDollar() = 0;

    virtual ~Currency() {}
};

class Euro : public Currency {
private:
    double rate;

public:
    Euro(double a, double r) : Currency(a) {
        rate = r;
    }

    double toEuro() {
        return amount / rate;
    }

    double toDollar() {
        return 0;
    }
};

class Dollar : public Currency {
private:
    double rate;

public:
    Dollar(double a, double r) : Currency(a) {
        rate = r;
    }

    double toEuro() {
        return 0;
    }

    double toDollar() {
        return amount / rate;
    }
};

int main() {
    double hryvnia;
    double euroRate;
    double dollarRate;

    cout << "Enter the amount in hryvnias: ";
    cin >> hryvnia;

    cout << "Enter the euro rate: ";
    cin >> euroRate;

    cout << "Enter the dollar rate: ";
    cin >> dollarRate;

    Euro e(hryvnia, euroRate);
    Dollar d(hryvnia, dollarRate);

    Currency* c1 = &e;
    Currency* c2 = &d;

    cout << "In euros: " << c1->toEuro() << endl;
    cout << "In dollars: " << c2->toDollar() << endl;
    
    return 0;
}
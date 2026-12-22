#pragma once
#include <iostream>
#include <string>
using namespace std;

class Product {
private:
    string name;
    int quantity;
    double price;

public:
    Product() {
        name = "none";
        quantity = 0;
        price = 0;
    }

    Product(string n, int q, double p) {
        setName(n);
        setQuantity(q);
        setPrice(p);
    }

    void setName(string n) {
        if (n == "") {
            throw "Error: name can't be empty!";
        }
        name = n;
    }

    void setQuantity(int q) {
        if (q < 0) {
            throw "Error: quantity can't be negative!";
        }
        quantity = q;
    }

    void setPrice(double p) {
        if (p < 0) {
            throw "Error: price can't be negative!";
        }
        price = p;
    }

    string getName() {
        return name;
    }

    int getQuantity() {
        if (quantity < 0) {
            throw "Error: quantity is broken (less than 0)!";
        }
        return quantity;
    }

    double getPrice() {
        if (price < 0) {
            throw "Error: price is broken (less than 0)!";
        }
        return price;
    }

    Product& operator++() {
        quantity++;
        return *this;
    }

    Product operator++(int) {
        Product temp = *this;
        quantity++;
        return temp;
    }

    Product& operator--() {
        if (quantity == 0) {
            throw "Error: quantity is already 0, can't go lower!";
        }
        quantity--;
        return *this;
    }

    Product operator--(int) {
        Product temp = *this;
        if (quantity == 0) {
            throw "Error: quantity is already 0, can't go lower!";
        }
        quantity--;
        return temp;
    }

    Product& operator=(const Product& other) {
        if (this != &other) {
            name = other.name;
            quantity = other.quantity;
            price = other.price;
        }
        return *this;
    }

    void show() {
        cout << name << " | quantity: " << getQuantity()
            << " | price: " << getPrice() << endl;
    }
};

const int MAX_PRODUCTS = 50;

class Warehouse {
private:
    Product items[MAX_PRODUCTS];
    int count;

public:
    Warehouse() {
        count = 0;
    }

    void addProduct(Product p) {
        if (count >= MAX_PRODUCTS) {
            throw "Error: warehouse is full!";
        }
        items[count] = p;
        count++;
    }

    Product& operator[](int index) {
        if (index < 0 || index >= count) {
            throw "Error: there is no product with this index!";
        }
        return items[index];
    }

    void showAll() {
        if (count == 0) {
            cout << "Warehouse is empty." << endl;
            return;
        }
        for (int i = 0; i < count; i++) {
            cout << "[" << i << "] ";
            items[i].show();
        }
    }

    int findProduct(string name) {
        for (int i = 0; i < count; i++) {
            if (items[i].getName() == name) {
                return i;
            }
        }
        return -1;
    }

    int findProduct(int quantity) {
        for (int i = 0; i < count; i++) {
            if (items[i].getQuantity() == quantity) {
                return i;
            }
        }
        return -1;
    }

    int findProduct(double price) {
        for (int i = 0; i < count; i++) {
            if (items[i].getPrice() == price) {
                return i;
            }
        }
        return -1;
    }

    int findProduct(double minPrice, double maxPrice) {
        for (int i = 0; i < count; i++) {
            double p = items[i].getPrice();
            if (p >= minPrice && p <= maxPrice) {
                return i;
            }
        }
        return -1;
    }
};

inline int readInt() {
    int x;
    cin >> x;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        throw "Error: you must enter a whole number!";
    }
    return x;
}

inline double readDouble() {
    double x;
    cin >> x;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        throw "Error: you must enter a number!";
    }
    return x;
}

inline void showResult(Warehouse& w, int index) {
    if (index == -1) {
        cout << "Nothing found." << endl;
    }
    else {
        cout << "Found: [" << index << "] ";
        w[index].show();
    }
}
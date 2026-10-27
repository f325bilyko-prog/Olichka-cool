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




int readInt() {
    int x;
    cin >> x;
    if (cin.fail()) {
        cin.clear();              
        cin.ignore(1000, '\n');   
        throw "Error: you must enter a whole number!";
    }
    return x;
}


double readDouble() {
    double x;
    cin >> x;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        throw "Error: you must enter a number!";
    }
    return x;
}


void showResult(Warehouse& w, int index) {
    if (index == -1) {
        cout << "Nothing found." << endl;
    }
    else {
        cout << "Found: [" << index << "] ";
        w[index].show();
    }
}


int main() {
    Warehouse w;
    int choice = -1;

    while (choice != 0) {
        cout << endl;
        cout << "===== MENU =====" << endl;
        cout << "1 - add product" << endl;
        cout << "2 - show all products" << endl;
        cout << "3 - quantity +1 (operator ++)" << endl;
        cout << "4 - quantity -1 (operator --)" << endl;
        cout << "5 - replace product (operator =)" << endl;
        cout << "6 - search product" << endl;
        cout << "0 - exit" << endl;
        cout << "Your choice: ";

        
        try {
            choice = readInt();

            if (choice == 1) {
                string name;
                cout << "Name (one word): ";
                cin >> name;
                cout << "Quantity: ";
                int q = readInt();
                cout << "Price: ";
                double p = readDouble();

                Product pr(name, q, p);  
                w.addProduct(pr);
                cout << "Product added." << endl;
            }
            else if (choice == 2) {
                w.showAll();
            }
            else if (choice == 3) {
                cout << "Product index: ";
                int i = readInt();
                ++w[i];  
                cout << "Done." << endl;
            }
            else if (choice == 4) {
                cout << "Product index: ";
                int i = readInt();
                --w[i];  
                cout << "Done." << endl;
            }
            else if (choice == 5) {
                cout << "Index of the product to replace: ";
                int i = readInt();
                w[i];  

                string name;
                cout << "New name (one word): ";
                cin >> name;
                cout << "New quantity: ";
                int q = readInt();
                cout << "New price: ";
                double p = readDouble();

                Product newProduct(name, q, p);
                w[i] = newProduct;  
                cout << "Product replaced." << endl;
            }
            else if (choice == 6) {
                cout << "Search by: 1 - name, 2 - quantity, 3 - price, 4 - price range" << endl;
                cout << "Your choice: ";
                int s = readInt();

                if (s == 1) {
                    string name;
                    cout << "Name: ";
                    cin >> name;
                    showResult(w, w.findProduct(name));
                }
                else if (s == 2) {
                    cout << "Quantity: ";
                    int q = readInt();
                    showResult(w, w.findProduct(q));
                }
                else if (s == 3) {
                    cout << "Price: ";
                    double p = readDouble();
                    showResult(w, w.findProduct(p));
                }
                else if (s == 4) {
                    cout << "Min price: ";
                    double a = readDouble();
                    cout << "Max price: ";
                    double b = readDouble();
                    showResult(w, w.findProduct(a, b));
                }
                else {
                    cout << "Wrong search number." << endl;
                }
            }
            else if (choice != 0) {
                cout << "Wrong menu number." << endl;
            }
        }
        catch (const char* msg) {
            
            cout << msg << endl;
        }
    }

    cout << "Program finished." << endl;
    return 0;
}
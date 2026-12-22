#include "pch.h"
#include "../dodatk.laba++/lab3lalala.h"

TEST(ProductTest, Constructor) {
    Product p("Milk", 10, 30.0);
    EXPECT_EQ(p.getName(), "Milk");
    EXPECT_EQ(p.getQuantity(), 10);
    EXPECT_DOUBLE_EQ(p.getPrice(), 30.0);

    Product empty;
    EXPECT_EQ(empty.getName(), "none");
    EXPECT_EQ(empty.getQuantity(), 0);
    EXPECT_DOUBLE_EQ(empty.getPrice(), 0);
}

TEST(ProductTest, WrongData) {
    EXPECT_THROW(Product("", 1, 1.0), const char*);
    EXPECT_THROW(Product("Milk", -1, 1.0), const char*);
    EXPECT_THROW(Product("Milk", 1, -1.0), const char*);
}

TEST(ProductTest, PlusAndMinus) {
    Product p("Milk", 5, 30.0);
    ++p;
    EXPECT_EQ(p.getQuantity(), 6);
    p++;
    EXPECT_EQ(p.getQuantity(), 7);
    --p;
    EXPECT_EQ(p.getQuantity(), 6);
    p--;
    EXPECT_EQ(p.getQuantity(), 5);
}

TEST(ProductTest, MinusFromZero) {
    Product p("Milk", 0, 30.0);
    EXPECT_THROW(--p, const char*);
    EXPECT_THROW(p--, const char*);
}

TEST(ProductTest, Assign) {
    Product a("Milk", 5, 30.0);
    Product b;
    b = a;
    EXPECT_EQ(b.getName(), "Milk");
    EXPECT_EQ(b.getQuantity(), 5);
    EXPECT_DOUBLE_EQ(b.getPrice(), 30.0);
}

TEST(WarehouseTest, AddAndIndex) {
    Warehouse w;
    w.addProduct(Product("Milk", 5, 30.0));
    EXPECT_EQ(w[0].getName(), "Milk");
    EXPECT_THROW(w[-1], const char*);
    EXPECT_THROW(w[1], const char*);
}

TEST(WarehouseTest, Full) {
    Warehouse w;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        w.addProduct(Product("Milk", 1, 1.0));
    }
    EXPECT_THROW(w.addProduct(Product("Bread", 1, 1.0)), const char*);
}

TEST(WarehouseTest, Find) {
    Warehouse w;
    w.addProduct(Product("Milk", 5, 30.0));
    w.addProduct(Product("Bread", 8, 20.0));

    EXPECT_EQ(w.findProduct("Bread"), 1);
    EXPECT_EQ(w.findProduct(8), 1);
    EXPECT_EQ(w.findProduct(20.0), 1);
    EXPECT_EQ(w.findProduct(10.0, 25.0), 1);

    EXPECT_EQ(w.findProduct("Salt"), -1);
    EXPECT_EQ(w.findProduct(100), -1);
    EXPECT_EQ(w.findProduct(100.0), -1);
    EXPECT_EQ(w.findProduct(50.0, 60.0), -1);
}
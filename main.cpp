
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <limits>
#include <windows.h>

using namespace std;

// ==========================================
//             CONSOLE DESIGN
// ==========================================

void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void line() {
    color(11);
    cout << "============================================================\n";
    color(7);
}

void heading(string title) {
    system("cls");
    line();
    color(14);
    cout << "              " << title << "\n";
    color(7);
    line();
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

string getText(string msg) {
    string s;
    cout << msg;
    getline(cin, s);
    return s;
}

int getInt(string msg) {
    int n;
    while (true) {
        cout << msg;
        if (cin >> n) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return n;
        }
        cout << "Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double getDouble(string msg) {
    double n;
    while (true) {
        cout << msg;
        if (cin >> n && n >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return n;
        }
        cout << "Enter a valid positive amount.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getDate() {
    time_t now = time(0);
    tm* t = localtime(&now);

    stringstream ss;
    ss << 1900 + t->tm_year << "-"
       << setw(2) << setfill('0') << t->tm_mon + 1
       << "-"
       << setw(2) << setfill('0') << t->tm_mday;

    return ss.str();
}

bool valid(string s) {
    return !s.empty() && s.find('|') == string::npos;
}

// ==========================================
//             BUSINESS PROFILE
// ==========================================

class Business {
private:
    string name, category, address;

public:
    void load() {
        ifstream file("business.txt");

        if (file.is_open()) {
            getline(file, name);
            getline(file, category);
            getline(file, address);
        }
    }

    void save() {
        ofstream file("business.txt");

        file << name << "\n";
        file << category << "\n";
        file << address << "\n";
    }

    void registerBusiness() {
        heading("BUSINESS REGISTRATION");

        name = getText("Business Name: ");
        category = getText("Business Category: ");
        address = getText("Business Address: ");

        if (!valid(name) || !valid(category) || !valid(address)) {
            cout << "Invalid business information!\n";
            return;
        }

        save();
        cout << "\nBusiness registered successfully!\n";
    }

    string getName() {
        return name;
    }

    bool isRegistered() {
        return !name.empty();
    }

    void display() {
        cout << "\nBusiness: " << name;
        cout << "\nCategory: " << category;
        cout << "\nAddress: " << address << "\n";
    }
};

// ==========================================
//                PRODUCT CLASS
// ==========================================

class Product {
private:
    int id;
    string name, category, unit;
    double price;
    int quantity, reorderLevel;
    int totalReceived, totalIssued;

public:
    Product() {
        id = 0;
        price = 0;
        quantity = 0;
        reorderLevel = 0;
        totalReceived = 0;
        totalIssued = 0;
    }

    Product(int i, string n, string c, string u,
            double p, int q, int r, int received, int issued) {
        id = i;
        name = n;
        category = c;
        unit = u;
        price = p;
        quantity = q;
        reorderLevel = r;
        totalReceived = received;
        totalIssued = issued;
    }

    int getID() { return id; }
    string getName() { return name; }
    string getCategory() { return category; }
    string getUnit() { return unit; }
    double getPrice() { return price; }
    int getQuantity() { return quantity; }
    int getReorder() { return reorderLevel; }
    int getReceived() { return totalReceived; }
    int getIssued() { return totalIssued; }

    void update(string n, string c, string u,
                double p, int q, int r) {
        name = n;
        category = c;
        unit = u;
        price = p;
        quantity = q;
        reorderLevel = r;
    }

    void receive(int q) {
        quantity += q;
        totalReceived += q;
    }

    bool issue(int q) {
        if (q > quantity || q <= 0)
            return false;

        quantity -= q;
        totalIssued += q;
        return true;
    }

    void display() {
        cout << left
             << setw(8) << id
             << setw(19) << name
             << setw(15) << category
             << setw(10) << unit
             << setw(12) << fixed << setprecision(2) << price
             << setw(9) << quantity
             << setw(9) << reorderLevel << "\n";
    }
};

// ==========================================
//                SUPPLIER CLASS
// ==========================================

class Supplier {
public:
    int id;
    string name, contact;

    void input() {
        id = getInt("Supplier ID: ");
        name = getText("Supplier Name: ");
        contact = getText("Contact Number: ");
    }

    void save() {
        ofstream file("suppliers.txt", ios::app);
        file << id << "|" << name << "|" << contact << "\n";
    }
};

// ==========================================
//               INVENTORY CLASS
// ==========================================

class Inventory {
private:
    vector<Product> products;

    int findProduct(int id) {
        for (int i = 0; i < (int)products.size(); i++) {
            if (products[i].getID() == id)
                return i;
        }
        return -1;
    }

    void recordHistory(int id, string name,
                       string type, int qty) {
        ofstream file("stock_history.txt", ios::app);

        file << id << "|"
             << name << "|"
             << type << "|"
             << qty << "|"
             << getDate() << "\n";
    }

public:

    Inventory() {
        loadProducts();
    }

    ~Inventory() {
        saveProducts();
    }

    // SAVE DATA

    void saveProducts() {
        ofstream file("products.txt");

        for (auto& p : products) {
            file << p.getID() << "|"
                 << p.getName() << "|"
                 << p.getCategory() << "|"
                 << p.getUnit() << "|"
                 << p.getPrice() << "|"
                 << p.getQuantity() << "|"
                 << p.getReorder() << "|"
                 << p.getReceived() << "|"
                 << p.getIssued() << "\n";
        }
    }

    // LOAD DATA

    void loadProducts() {
        products.clear();

        ifstream file("products.txt");
        string row;

        while (getline(file, row)) {
            stringstream ss(row);

            string id, name, category, unit;
            string price, quantity, reorder, received, issued;

            if (!getline(ss, id, '|') ||
                !getline(ss, name, '|') ||
                !getline(ss, category, '|') ||
                !getline(ss, unit, '|') ||
                !getline(ss, price, '|') ||
                !getline(ss, quantity, '|') ||
                !getline(ss, reorder, '|') ||
                !getline(ss, received, '|') ||
                !getline(ss, issued))
                continue;

            try {
                products.push_back(Product(
                    stoi(id), name, category, unit,
                    stod(price), stoi(quantity),
                    stoi(reorder), stoi(received),
                    stoi(issued)
                ));
            }
            catch (...) {
                cout << "Invalid product record skipped.\n";
            }
        }
    }

    // REGISTER PRODUCT

    void addProduct() {
        heading("REGISTER NEW PRODUCT");

        int id = getInt("Product ID: ");

        if (findProduct(id) != -1) {
            cout << "Product ID already exists!\n";
            return;
        }

        string name = getText("Product Name: ");
        string category = getText("Category: ");
        string unit = getText("Unit (kg, pieces, bags, boxes): ");
        double price = getDouble("Price per Unit: ");
        int quantity = getInt("Opening Stock Quantity: ");
        int reorder = getInt("Low Stock Alert Level: ");

        if (!valid(name) || !valid(category) || !valid(unit) ||
            quantity < 0 || reorder < 0) {
            cout << "Invalid product details!\n";
            return;
        }

        products.push_back(Product(
            id, name, category, unit, price,
            quantity, reorder, quantity, 0
        ));

        saveProducts();

        recordHistory(id, name, "OPENING STOCK", quantity);

        color(10);
        cout << "\nProduct registered successfully!\n";
        color(7);
    }

    // VIEW PRODUCTS

    void viewProducts() {
        heading("COMPLETE INVENTORY");

        cout << left
             << setw(8) << "ID"
             << setw(19) << "PRODUCT"
             << setw(15) << "CATEGORY"
             << setw(10) << "UNIT"
             << setw(12) << "PRICE"
             << setw(9) << "STOCK"
             << setw(9) << "ALERT" << "\n";

        line();

        for (auto& p : products)
            p.display();

        if (products.empty())
            cout << "No products registered.\n";
    }

    // SEARCH

    void searchProduct() {
        heading("SEARCH PRODUCT");

        int id = getInt("Enter Product ID: ");
        int i = findProduct(id);

        if (i == -1) {
            cout << "Product not found!\n";
            return;
        }

        cout << "\nProduct: " << products[i].getName();
        cout << "\nCategory: " << products[i].getCategory();
        cout << "\nUnit: " << products[i].getUnit();
        cout << "\nPrice: " << products[i].getPrice();
        cout << "\nAvailable Stock: " << products[i].getQuantity();
        cout << "\nTotal Received: " << products[i].getReceived();
        cout << "\nTotal Issued: " << products[i].getIssued() << "\n";
    }

    // UPDATE

    void updateProduct() {
        heading("UPDATE PRODUCT");

        int id = getInt("Product ID: ");
        int i = findProduct(id);

        if (i == -1) {
            cout << "Product not found!\n";
            return;
        }

        string n = getText("New Name: ");
        string c = getText("New Category: ");
        string u = getText("New Unit: ");
        double p = getDouble("New Price: ");
        int q = getInt("New Current Stock: ");
        int r = getInt("New Reorder Level: ");

        if (!valid(n) || !valid(c) || !valid(u) ||
            q < 0 || r < 0) {
            cout << "Invalid details!\n";
            return;
        }

        int oldQuantity = products[i].getQuantity();

        products[i].update(n, c, u, p, q, r);

        if (oldQuantity != q) {
            recordHistory(id, n, "MANUAL ADJUSTMENT", q - oldQuantity);
        }

        saveProducts();
        cout << "Product updated successfully!\n";
    }

    // DELETE

    void deleteProduct() {
        heading("DELETE PRODUCT");

        int id = getInt("Product ID: ");
        int i = findProduct(id);

        if (i == -1) {
            cout << "Product not found!\n";
            return;
        }

        string confirm = getText("Confirm deletion? (yes/no): ");

        if (confirm == "yes" || confirm == "YES") {
            products.erase(products.begin() + i);
            saveProducts();
            cout << "Product deleted successfully!\n";
        }
        else {
            cout << "Deletion cancelled.\n";
        }
    }

    // STOCK IN

    void stockIn() {
        heading("STOCK IN - RECEIVE NEW GOODS");

        int id = getInt("Product ID: ");
        int i = findProduct(id);

        if (i == -1) {
            cout << "Product not found!\n";
            return;
        }

        int qty = getInt("Received Quantity: ");

        if (qty <= 0 || qty > 1000000000 - products[i].getQuantity()) {
            cout << "Invalid quantity!\n";
            return;
        }

        products[i].receive(qty);

        recordHistory(id, products[i].getName(), "STOCK IN", qty);

        saveProducts();

        cout << "\nStock received successfully!";
        cout << "\nNew Available Stock: "
             << products[i].getQuantity() << "\n";
    }

    // STOCK OUT

    void stockOut() {
        heading("STOCK OUT - ISSUE GOODS");

        int id = getInt("Product ID: ");
        int i = findProduct(id);

        if (i == -1) {
            cout << "Product not found!\n";
            return;
        }

        int qty = getInt("Issued Quantity: ");

        if (!products[i].issue(qty)) {
            cout << "Invalid quantity or insufficient stock!\n";
            cout << "Available: " << products[i].getQuantity() << "\n";
            return;
        }

        recordHistory(id, products[i].getName(), "STOCK OUT", qty);

        saveProducts();

        cout << "\nGoods issued successfully!";
        cout << "\nRemaining Stock: "
             << products[i].getQuantity() << "\n";
    }

    // STOCK CHECK

    void stockCheck() {
        heading("AVAILABLE STOCK CHECK");

        cout << left
             << setw(20) << "PRODUCT"
             << setw(15) << "CATEGORY"
             << setw(12) << "AVAILABLE"
             << setw(12) << "UNIT" << "\n";

        line();

        for (auto& p : products) {
            cout << left
                 << setw(20) << p.getName()
                 << setw(15) << p.getCategory()
                 << setw(12) << p.getQuantity()
                 << setw(12) << p.getUnit() << "\n";
        }
    }

    // LOW STOCK

    void lowStock() {
        heading("LOW STOCK ALERTS");

        bool found = false;

        for (auto& p : products) {
            if (p.getQuantity() <= p.getReorder()) {
                color(12);

                cout << "WARNING: " << p.getName()
                     << " | Available: " << p.getQuantity()
                     << " " << p.getUnit()
                     << " | Minimum Level: "
                     << p.getReorder() << "\n";

                color(7);
                found = true;
            }
        }

        if (!found)
            cout << "All products have sufficient stock.\n";
    }

    // COMPLETE REPORT

    void inventoryReport() {
        heading("COMPLETE INVENTORY REPORT");

        int totalProducts = 0;
        int totalUnits = 0;
        int totalReceived = 0;
        int totalIssued = 0;
        int low = 0;
        double value = 0;

        for (auto& p : products) {
            totalProducts++;
            totalUnits += p.getQuantity();
            totalReceived += p.getReceived();
            totalIssued += p.getIssued();

            value += p.getQuantity() * p.getPrice();

            if (p.getQuantity() <= p.getReorder())
                low++;
        }

        cout << "\nTotal Products: " << totalProducts;
        cout << "\nCurrent Available Units: " << totalUnits;
        cout << "\nTotal Goods Received: " << totalReceived;
        cout << "\nTotal Goods Issued: " << totalIssued;
        cout << "\nLow Stock Products: " << low;
        cout << "\nCurrent Stock Value: Rs. "
             << fixed << setprecision(2) << value << "\n";
    }

    // PRODUCT-WISE REPORT

    void productReport() {
        heading("PRODUCT-WISE STOCK REPORT");

        int id = getInt("Enter Product ID: ");
        int i = findProduct(id);

        if (i == -1) {
            cout << "Product not found!\n";
            return;
        }

        Product& p = products[i];

        cout << "\nProduct: " << p.getName();
        cout << "\nTotal Received: " << p.getReceived();
        cout << "\nTotal Issued: " << p.getIssued();
        cout << "\nRemaining Stock: " << p.getQuantity();
        cout << "\nStock Unit: " << p.getUnit();
        cout << "\nCurrent Stock Value: Rs. "
             << p.getQuantity() * p.getPrice() << "\n";
    }

    // STOCK HISTORY

    void history() {
        heading("COMPLETE STOCK MOVEMENT HISTORY");

        ifstream file("stock_history.txt");
        string row;
        bool found = false;

        cout << left
             << setw(8) << "ID"
             << setw(18) << "PRODUCT"
             << setw(22) << "MOVEMENT"
             << setw(12) << "QUANTITY"
             << setw(15) << "DATE" << "\n";

        line();

        while (getline(file, row)) {
            stringstream ss(row);

            string id, name, type, qty, date;

            if (getline(ss, id, '|') &&
                getline(ss, name, '|') &&
                getline(ss, type, '|') &&
                getline(ss, qty, '|') &&
                getline(ss, date)) {

                cout << left
                     << setw(8) << id
                     << setw(18) << name
                     << setw(22) << type
                     << setw(12) << qty
                     << setw(15) << date << "\n";

                found = true;
            }
        }

        if (!found)
            cout << "No stock history available.\n";
    }
};

// ==========================================
//              SUPPLIER MANAGEMENT
// ==========================================

void addSupplier() {
    heading("REGISTER SUPPLIER");

    Supplier s;
    s.input();

    if (s.name.empty() || s.name.find('|') != string::npos ||
        s.contact.find('|') != string::npos) {
        cout << "Invalid supplier details!\n";
        return;
    }

    s.save();

    cout << "Supplier registered successfully!\n";
}

void viewSuppliers() {
    heading("SUPPLIER RECORDS");

    ifstream file("suppliers.txt");
    string row;
    bool found = false;

    while (getline(file, row)) {
        stringstream ss(row);
        string id, name, contact;

        if (getline(ss, id, '|') &&
            getline(ss, name, '|') &&
            getline(ss, contact)) {

            cout << "\nID: " << id
                 << " | Name: " << name
                 << " | Contact: " << contact << "\n";

            found = true;
        }
    }

    if (!found)
        cout << "No suppliers registered.\n";
}

// ==========================================
//                MAIN MENU
// ==========================================

void dashboard(Business& business, Inventory& inventory) {
    int choice;

    while (true) {
        heading("INVENTORY MANAGEMENT DASHBOARD");

        color(10);
        cout << " BUSINESS: " << business.getName() << "\n";
        color(7);

        cout << "\n 1. Register New Product";
        cout << "\n 2. View All Products";
        cout << "\n 3. Search Product";
        cout << "\n 4. Update Product";
        cout << "\n 5. Delete Product";
        cout << "\n 6. Stock In - Receive Goods";
        cout << "\n 7. Stock Out - Issue Goods";
        cout << "\n 8. Check Available Stock";
        cout << "\n 9. Low Stock Alerts";
        cout << "\n10. Complete Inventory Report";
        cout << "\n11. Product-wise Stock Report";
        cout << "\n12. Stock History";
        cout << "\n13. Register Supplier";
        cout << "\n14. View Suppliers";
        cout << "\n15. Business Information";
        cout << "\n16. Exit";

        line();

        choice = getInt("Select Option: ");

        switch (choice) {
            case 1: inventory.addProduct(); break;
            case 2: inventory.viewProducts(); break;
            case 3: inventory.searchProduct(); break;
            case 4: inventory.updateProduct(); break;
            case 5: inventory.deleteProduct(); break;
            case 6: inventory.stockIn(); break;
            case 7: inventory.stockOut(); break;
            case 8: inventory.stockCheck(); break;
            case 9: inventory.lowStock(); break;
            case 10: inventory.inventoryReport(); break;
            case 11: inventory.productReport(); break;
            case 12: inventory.history(); break;
            case 13: addSupplier(); break;
            case 14: viewSuppliers(); break;

            case 15:
                heading("BUSINESS INFORMATION");
                business.display();
                break;

            case 16:
                cout << "\nSystem closed successfully!\n";
                return;

            default:
                cout << "\nInvalid option!\n";
        }

        if (choice != 16)
            pauseScreen();
    }
}

// ==========================================
//                   MAIN
// ==========================================

int main() {
    SetConsoleTitleA("Inventory Management System");

    Business business;
    business.load();

    Inventory inventory;

    while (true) {
        heading("INVENTORY MANAGEMENT SYSTEM");

        color(14);
        cout << "\n             DEVELOPED BY\n\n";
        color(7);

        cout << "  Muhammad Owais\n";
        cout << "  Ali Hamza\n";
        cout << "  Shahzaman Amir\n";
        cout << "  Shehbaaz Ali\n";

        line();

        if (!business.isRegistered()) {
            cout << "\nBusiness registration required.\n";
            pauseScreen();
            business.registerBusiness();

            if (!business.isRegistered()) {
                pauseScreen();
                continue;
            }
        }

        cout << "\n1. Open Inventory Dashboard";
        cout << "\n2. Update Business Information";
        cout << "\n3. Exit\n";

        int choice = getInt("\nSelect Option: ");

        if (choice == 1) {
            dashboard(business, inventory);
        }
        else if (choice == 2) {
            business.registerBusiness();
            pauseScreen();
        }
        else if (choice == 3) {
            break;
        }
        else {
            cout << "Invalid option!\n";
            pauseScreen();
        }
    }

    cout << "\nThank you for using Inventory Management System!\n";

    return 0;
}

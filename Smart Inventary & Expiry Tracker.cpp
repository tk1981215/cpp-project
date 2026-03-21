#include <iostream>
#include <vector>
#include <fstream>
#include <ctime>
using namespace std;

// ---------- DATE FUNCTION ----------
time_t createDate(int d, int m, int y) {
    struct tm t;
    t.tm_mday = d;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 0;
    t.tm_min = 0;
    t.tm_sec = 0;
    return mktime(&t);
}

// ---------- MEDICINE CLASS ----------
class Medicine {
private:
    string name;
    string barcode;
    int quantity;
    double price;
    time_t expiryDate;

public:
    Medicine() {
        name = "";
        barcode = "";
        quantity = 0;
        price = 0;
        expiryDate = 0;
    }

    void input() {
        int d, m, y;

        cout << "Enter Medicine Name: ";
        cin >> name;

        cout << "Enter Barcode: ";
        cin >> barcode;

        cout << "Enter Quantity: ";
        cin >> quantity;

        cout << "Enter Price: ";
        cin >> price;

        cout << "Enter Expiry Date (DD MM YYYY): ";
        cin >> d >> m >> y;

        expiryDate = createDate(d, m, y);
    }

    void display() {
        struct tm *t = localtime(&expiryDate);

        cout << "Name: " << name << endl;
        cout << "Barcode: " << barcode << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Price: " << price << endl;
        cout << "Expiry: "
             << t->tm_mday << "/"
             << t->tm_mon + 1 << "/"
             << t->tm_year + 1900 << endl;
        cout << "-----------------------------\n";
    }

    string getName() {
        return name;
    }

    string getBarcode() {
        return barcode;
    }

    int getQuantity() {
        return quantity;
    }

    double getPrice() {
        return price;
    }

    void reduceQuantity(int q) {
        quantity = quantity - q;
    }

    bool isExpired() {
        time_t now = time(0);
        if (difftime(expiryDate, now) < 0)
            return true;
        else
            return false;
    }

    bool isNearExpiry() {
        time_t now = time(0);
        double days = difftime(expiryDate, now) / (60 * 60 * 24);

        if (days >= 0 && days <= 30)
            return true;
        else
            return false;
    }

    bool isLowStock() {
        if (quantity <= 10)
            return true;
        else
            return false;
    }

    // ---------- FILE ----------
    void writeToFile(ofstream &out) {
        struct tm *t = localtime(&expiryDate);

        out << name << " "
            << barcode << " "
            << quantity << " "
            << price << " "
            << t->tm_mday << " "
            << t->tm_mon + 1 << " "
            << t->tm_year + 1900 << endl;
    }

    void readFromFile(ifstream &in) {
        int d, m, y;

        in >> name >> barcode >> quantity >> price >> d >> m >> y;

        expiryDate = createDate(d, m, y);
    }
};

// ---------- INVENTORY CLASS ----------
class Inventory {
private:
    vector<Medicine> list;

public:
    void addMedicine() {
        Medicine m;
        m.input();
        list.push_back(m);

        cout << "Medicine Added Successfully!\n";
    }

    void showAll() {
        cout << "\n===== INVENTORY LIST =====\n";

        if (list.size() == 0) {
            cout << "No medicines available!\n";
        }

        for (int i = 0; i < list.size(); i++) {
            list[i].display();
        }
    }

    void searchMedicine() {
        string key;
        cout << "Enter Name or Barcode: ";
        cin >> key;

        bool found = false;

        for (int i = 0; i < list.size(); i++) {
            if (list[i].getName() == key ||
                list[i].getBarcode() == key) {
                list[i].display();
                found = true;
            }
        }

        if (!found) {
            cout << "Medicine Not Found!\n";
        }
    }

    void showExpired() {
        cout << "\n--- Expired Medicines ---\n";

        for (int i = 0; i < list.size(); i++) {
            if (list[i].isExpired()) {
                list[i].display();
            }
        }
    }

    void showNearExpiry() {
        cout << "\n--- Near Expiry Medicines ---\n";

        for (int i = 0; i < list.size(); i++) {
            if (list[i].isNearExpiry()) {
                list[i].display();
            }
        }
    }

    void showLowStock() {
        cout << "\n--- Low Stock Medicines ---\n";

        for (int i = 0; i < list.size(); i++) {
            if (list[i].isLowStock()) {
                list[i].display();
            }
        }
    }

    // ---------- BILLING ----------
    void billing() {
        string key;
        int qty;
        double total = 0;

        cout << "\n===== BILLING SYSTEM =====\n";

        while (true) {
            cout << "Enter Name/Barcode (0 to stop): ";
            cin >> key;

            if (key == "0")
                break;

            bool found = false;

            for (int i = 0; i < list.size(); i++) {

                if (list[i].getName() == key ||
                    list[i].getBarcode() == key) {

                    if (list[i].isExpired()) {
                        cout << "Expired Medicine!\n";
                        found = true;
                        break;
                    }

                    cout << "Enter Quantity: ";
                    cin >> qty;

                    if (qty > list[i].getQuantity()) {
                        cout << "Not enough stock!\n";
                        found = true;
                        break;
                    }

                    double cost = qty * list[i].getPrice();
                    total = total + cost;

                    list[i].reduceQuantity(qty);

                    cout << "Added: " << list[i].getName()
                         << " | Cost: " << cost << endl;

                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Medicine Not Found!\n";
            }
        }

        double gst = total * 0.05;
        double finalAmount = total + gst;

        cout << "\nTotal: " << total << endl;
        cout << "GST (5%): " << gst << endl;
        cout << "Final Amount: " << finalAmount << endl;
    }

    // ---------- FILE ----------
    void saveData() {
        ofstream out("inventory.txt");

        for (int i = 0; i < list.size(); i++) {
            list[i].writeToFile(out);
        }

        out.close();
        cout << "Data Saved!\n";
    }

    void loadData() {
        ifstream in("inventory.txt");

        if (!in)
            return;

        while (!in.eof()) {
            Medicine m;
            m.readFromFile(in);

            if (in)
                list.push_back(m);
        }

        in.close();
    }
};

// ---------- MAIN ----------
int main() {
    Inventory inv;
    inv.loadData();

    int choice;

    do {
        cout << "\n===== MEDICAL STORE MENU =====\n";
        cout << "1. Add Medicine\n";
        cout << "2. Show Inventory\n";
        cout << "3. Search Medicine\n";
        cout << "4. Billing\n";
        cout << "5. Expired Medicines\n";
        cout << "6. Near Expiry\n";
        cout << "7. Low Stock\n";
        cout << "8. Save Data\n";
        cout << "0. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) {
            inv.addMedicine();
        }
        else if (choice == 2) {
            inv.showAll();
        }
        else if (choice == 3) {
            inv.searchMedicine();
        }
        else if (choice == 4) {
            inv.billing();
        }
        else if (choice == 5) {
            inv.showExpired();
        }
        else if (choice == 6) {
            inv.showNearExpiry();
        }
        else if (choice == 7) {
            inv.showLowStock();
        }
        else if (choice == 8) {
            inv.saveData();
        }
        else if (choice == 0) {
            cout << "Exiting Program...\n";
        }
        else {
            cout << "Invalid Choice!\n";
        }

    } while (choice != 0);

    return 0;
}

#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

void setColor(int color) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, color);
}

class Product {
protected:
    int id;
    string name;
    float price;
public:
    Product(int i = 0, string n = "", float p = 0.0) {
        if (p < 0) throw "Price cannot be negative!"; 
        id = i; name = n; price = p;
    }
    virtual void display() { 
        cout << "ID: " << id << " | Name: " << name << " | Price: $" << price;
    }

    int getId() { return id; }
    float getPrice() { return price; }
    void setPrice(float p) { price = p; }

    friend void applyDiscount(Product &p, float percent);

    virtual ~Product() {}
};
void applyDiscount(Product &p, float percent) {
    p.price = p.price - (p.price * (percent / 100));
}

class Medicine : public Product {
public:
    Medicine(int i, string n, float p) : Product(i, n, p) {}
    
    float operator+(Medicine const& obj) {
        return price + obj.price;
    }
};

class Tablet : public Medicine {
private:
    int dosage;
public:
    Tablet(int i, string n, float p, int d) : Medicine(i, n, p) {
        dosage = d;
    }
    void display() {
        setColor(11); 
        Medicine::display();
        cout << " | Type: Tablet (" << dosage << "mg)" << endl;
        setColor(15); 
    }
};

class Syrup : public Medicine {
private:
    float volume;
public:
    Syrup(int i, string n, float p, float v) : Medicine(i, n, p) {
        volume = v;
    }
    void display() {
        setColor(13);
        Medicine::display();
        cout << " | Type: Syrup (" << volume << "ml)" << endl;
        setColor(15);
    }
};

class MedicalEquipment : public Product {
private:
    string category;
public:
    MedicalEquipment(int i, string n, float p, string cat) : Product(i, n, p) {
        category = cat;
    }
    void display() {
        setColor(14);
        Product::display();
        cout << " | Category: " << category << endl;
        setColor(15);
    }
};

class PharmacySystem {
private:
    Product* inventory[100];
    int count;
public:
    PharmacySystem() { count = 0; }
    
    void addTablet() {
        try {
            int id, d; string n; float p;
            cout << "Enter ID: "; cin >> id;
            cout << "Enter Name: "; cin.ignore(); getline(cin, n);
            cout << "Enter Price: "; cin >> p;
            if (p < 0) throw "Negative Price Error!"; 
            cout << "Enter Dosage (mg): "; cin >> d;
            inventory[count++] = new Tablet(id, n, p, d);
            setColor(10); cout << "Tablet Added Successfully!\n"; setColor(15);
        } catch (const char* msg) { 
            MessageBoxA(NULL, msg, "Error", MB_OK | MB_ICONERROR);
        }
    }

    void addSyrup() {
        try {
            int id; string n; float p, v;
            cout << "Enter ID: "; cin >> id;
            cout << "Enter Name: "; cin.ignore(); getline(cin, n);
            cout << "Enter Price: "; cin >> p;
            if (p < 0) throw "Negative Price Error!";
            cout << "Enter Volume (ml): "; cin >> v;
            inventory[count++] = new Syrup(id, n, p, v);
            setColor(10); cout << "Syrup Added Successfully!\n"; setColor(15);
        } catch (const char* msg) { MessageBoxA(NULL, msg, "Error", MB_OK | MB_ICONERROR); }
    }

    void addEquipment() {
        try {
            int id; string n; float p; string cat;
            cout << "Enter ID: "; cin >> id;
            cout << "Enter Name: "; cin.ignore(); getline(cin, n);
            cout << "Enter Price: "; cin >> p;
            if (p < 0) throw "Negative Price Error!";
            cout << "Enter Category: "; cin.ignore(); getline(cin, cat);
            inventory[count++] = new MedicalEquipment(id, n, p, cat);
            setColor(10); cout << "Equipment Added Successfully!\n"; setColor(15);
        } catch (const char* msg) { MessageBoxA(NULL, msg, "Error", MB_OK | MB_ICONERROR); }
    }

    void displayInventory() {
        if (count == 0) { 
            setColor(12); cout << "Inventory is empty!\n"; setColor(15); 
            return; 
        }
        cout << "\n--- Current Inventory ---\n";
        for (int i = 0; i < count; i++) inventory[i]->display();
    }

    void searchById() {
        int id; cout << "Enter ID: "; cin >> id;
        for (int i = 0; i < count; i++) {
            if (inventory[i]->getId() == id) {
                setColor(10); cout << "Item Found: "; inventory[i]->display(); setColor(15);
                return;
            }
        }
        setColor(12); cout << "Item not found!\n"; setColor(15);
    }

    void updateProductPrice() {
        int id; float newP; cout << "Enter ID: "; cin >> id;
        for (int i = 0; i < count; i++) {
            if (inventory[i]->getId() == id) {
                cout << "New Price: "; cin >> newP;
                inventory[i]->setPrice(newP);
                setColor(10); cout << "Price Updated!\n"; setColor(15);
                return;
            }
        }
        setColor(12); cout << "Item not found!\n"; setColor(15);
    }

    void applyGlobalDiscount() {
        float d; cout << "Enter Discount Percentage (%): "; cin >> d;
        for (int i = 0; i < count; i++) {
            applyDiscount(*inventory[i], d); 
        }
        setColor(10); cout << "Discount applied to all stock!\n"; setColor(15);
    }

    void showStatistics() {
        setColor(11);
        cout << ">>> Total items managed: " << count << endl;
        setColor(15);
    }

    void clearConsole() { system("cls"); }

    ~PharmacySystem() {
        for (int i = 0; i < count; i++) delete inventory[i];
    }
};

int main() {
    MessageBoxA(NULL, "Welcome to Pharmaceutical Management System", "ACU Project", MB_OK | MB_ICONINFORMATION);
    
    PharmacySystem app;
    int choice;

    do {
        setColor(14);
        cout << "\n===================================="<<endl;
        cout << "     PHARMACY MAIN MENU (10)        "<<endl;
        cout << "===================================="<<endl;
        setColor(15);
        cout << "1.  Add Tablet Medicine"<<endl;
        cout << "2.  Add Syrup Medicine"<<endl;
        cout << "3.  Add Medical Equipment"<<endl;
        cout << "4.  Display All Inventory"<<endl;
        cout << "5.  Search Product by ID"<<endl;
        cout << "6.  Update Product Price"<<endl;
        cout << "7.  Apply Global Discount (Friend)"<<endl;
        cout << "8.  View Stock Statistics"<<endl;
        cout << "9.  Clear Screen"<<endl;
        cout << "10. Exit System"<<endl;
        setColor(11); cout << "Selection > "; cin >> choice; setColor(15);

        switch (choice) {
            case 1: app.addTablet(); break;
            case 2: app.addSyrup(); break;
            case 3: app.addEquipment(); break;
            case 4: app.displayInventory(); break;
            case 5: app.searchById(); break;
            case 6: app.updateProductPrice(); break;
            case 7: app.applyGlobalDiscount(); break;
            case 8: app.showStatistics(); break;
            case 9: app.clearConsole(); break;
            case 10: 
                MessageBoxA(NULL, "System Closing...", "Exit", MB_OK);
                break;
            default: setColor(12); cout << "Invalid Selection!\n"; setColor(15);
        }
    } while (choice != 10);

    return 0;
}

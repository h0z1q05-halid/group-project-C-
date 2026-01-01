#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>

using namespace std;

// ================= STRUCT =================
struct Equipment {
    char name[50];      // panjang nama lebih selesa
    int quantity;
    int broken;
    int lost;
    double unitPrice;   // harga per unit
};

// ================= FUNCTION PROTOTYPES =================
void addRecord(Equipment items[], int& count);
void displayRecords(Equipment items[], int count);
void searchRecord(Equipment items[], int count);
void summaryReport(Equipment items[], int count);
void saveToFile(Equipment e);

// ================= MAIN =================
int main() {
    Equipment items[50];
    int count = 0;
    int choice;

    do {
        cout << "\n===== SCHOOL STOREROOM MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Add / Insert Equipment Records" << endl;
        cout << "2. Display All Records" << endl;
        cout << "3. Search / Retrieve Item Records" << endl;
        cout << "4. Summary / Report" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(1000, '\n');  // clear buffer untuk getline

        switch (choice) {
        case 1:
            addRecord(items, count);
            break;
        case 2:
            displayRecords(items, count);
            break;
        case 3:
            searchRecord(items, count);
            break;
        case 4:
            summaryReport(items, count);
            break;
        case 5:
            cout << "\nExiting system. Thank you!" << endl;
            break;
        default:
            cout << "\nInvalid choice! Please try again." << endl;
        }

    } while (choice != 5);

    return 0;
}

// ================= ADD / INSERT =================
void addRecord(Equipment items[], int& count) {
    cout << "\nEnter Equipment Name: ";
    cin.getline(items[count].name, 50);  // boleh ada space

    cout << "Enter Total Quantity: ";
    while (!(cin >> items[count].quantity) || items[count].quantity < 0) {
        cout << "Invalid input. Enter a positive number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cout << "Enter Broken Quantity: ";
    while (!(cin >> items[count].broken) || items[count].broken < 0) {
        cout << "Invalid input. Enter a positive number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cout << "Enter Lost Quantity: ";
    while (!(cin >> items[count].lost) || items[count].lost < 0) {
        cout << "Invalid input. Enter a positive number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cout << "Enter Unit Price (RM per unit): ";
    while (!(cin >> items[count].unitPrice) || items[count].unitPrice < 0) {
        cout << "Invalid input. Enter a positive number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cin.ignore(1000, '\n'); // clear buffer

    saveToFile(items[count]);  // save to file
    count++;

    cout << ">> Record successfully added!" << endl;
}

// ================= DISPLAY =================
void displayRecords(Equipment items[], int count) {
    if (count == 0) {
        cout << "\nNo records to display!" << endl;
        return;
    }

    cout << "\n===== ALL EQUIPMENT RECORDS =====" << endl;
    for (int i = 0; i < count; i++) {
        double totalValue = items[i].quantity * items[i].unitPrice;
        double brokenValue = items[i].broken * items[i].unitPrice;
        double lostValue = items[i].lost * items[i].unitPrice;

        cout << "\nRecord " << (i + 1) << endl;
        cout << "Equipment Name : " << items[i].name << endl;
        cout << "Total Quantity : " << items[i].quantity << endl;
        cout << "Broken Quantity: " << items[i].broken << endl;
        cout << "Lost Quantity  : " << items[i].lost << endl;
        cout << "Unit Price (RM): " << fixed << setprecision(2) << items[i].unitPrice << endl;
        cout << "Total Value    : RM" << fixed << setprecision(2) << totalValue << endl;
        cout << "Broken Value   : RM" << fixed << setprecision(2) << brokenValue << endl;
        cout << "Lost Value     : RM" << fixed << setprecision(2) << lostValue << endl;
    }
}

// ================= SEARCH / RETRIEVE =================
void searchRecord(Equipment items[], int count) {
    if (count == 0) {
        cout << "\nNo records to search!" << endl;
        return;
    }

    char searchName[50];
    bool found = false;

    cout << "\nEnter equipment name to search: ";
    cin.getline(searchName, 50);  // pastikan buffer clear sebelum panggil

    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, searchName) == 0) {
            double totalValue = items[i].quantity * items[i].unitPrice;
            double brokenValue = items[i].broken * items[i].unitPrice;
            double lostValue = items[i].lost * items[i].unitPrice;

            cout << "\nRecord Found!" << endl;
            cout << "Equipment Name : " << items[i].name << endl;
            cout << "Total Quantity : " << items[i].quantity << endl;
            cout << "Broken Quantity: " << items[i].broken << endl;
            cout << "Lost Quantity  : " << items[i].lost << endl;
            cout << "Unit Price (RM): " << fixed << setprecision(2) << items[i].unitPrice << endl;
            cout << "Total Value    : RM" << fixed << setprecision(2) << totalValue << endl;
            cout << "Broken Value   : RM" << fixed << setprecision(2) << brokenValue << endl;
            cout << "Lost Value     : RM" << fixed << setprecision(2) << lostValue << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nItem not found!" << endl;
    }
}

// ================= SUMMARY / REPORT =================
void summaryReport(Equipment items[], int count) {
    if (count == 0) {
        cout << "\nNo records to summarize!" << endl;
        return;
    }

    int totalQty = 0;
    int totalBroken = 0;
    int totalLost = 0;
    double totalValue = 0.0;
    double brokenValue = 0.0;
    double lostValue = 0.0;

    for (int i = 0; i < count; i++) {
        totalQty += items[i].quantity;
        totalBroken += items[i].broken;
        totalLost += items[i].lost;
        totalValue += items[i].quantity * items[i].unitPrice;
        brokenValue += items[i].broken * items[i].unitPrice;
        lostValue += items[i].lost * items[i].unitPrice;
    }

    cout << "\n===== SUMMARY / REPORT =====" << endl;
    cout << "Total Item Records   : " << count << endl;
    cout << "Total Quantity       : " << totalQty << endl;
    cout << "Total Broken         : " << totalBroken << endl;
    cout << "Total Lost           : " << totalLost << endl;
    cout << "Total Value (RM)     : RM" << fixed << setprecision(2) << totalValue << endl;
    cout << "Total Broken Value   : RM" << fixed << setprecision(2) << brokenValue << endl;
    cout << "Total Lost Value     : RM" << fixed << setprecision(2) << lostValue << endl;
}

// ================= SAVE TO FILE =================
void saveToFile(Equipment e) {
    ofstream file("MainRecord.txt", ios::app);
    if (file.is_open()) {
        file << "Item: " << e.name
            << " | Total: " << e.quantity
            << " | Broken: " << e.broken
            << " | Lost: " << e.lost
            << " | Unit Price: RM" << fixed << setprecision(2) << e.unitPrice
            << " | Total Value: RM" << fixed << setprecision(2) << (e.quantity * e.unitPrice)
            << " | Broken Value: RM" << fixed << setprecision(2) << (e.broken * e.unitPrice)
            << " | Lost Value: RM" << fixed << setprecision(2) << (e.lost * e.unitPrice)
            << endl;
        file.close();
        cout << ">> Record saved to MainRecord.txt" << endl;
    }
    else {
        cout << ">> Error: Could not open file!" << endl;
    }
}

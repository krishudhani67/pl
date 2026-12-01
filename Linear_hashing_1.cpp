#include <iostream>
using namespace std;

class Hash {
    int key[6];
    string flavour[6];

public:

    Hash() {
        for (int i = 0; i < 6; i++) {
            key[i] = -1;
            flavour[i] = "";
        }
    }


    void insert() {
        int k;
        string name;

        cout << "Enter Cold Drink ID: ";
        cin >> k;

        cout << "Enter Flavour Name: ";
        cin >> name;

        int index = k % 6;

        // Linear Probing
        int i = 0;
        while (key[index] != -1 && i < 6) {
            index = (index + 1) % 6;
            i++;
        }

        if (i == 6) {
            cout << "Hash Table is Full!\n";
            return;
        }

        key[index] = k;
        flavour[index] = name;

        cout << "Cold Drink Inserted Successfully!\n";
    }

    // Display hash table
    void display() {
        cout << "\nIndex\tID\tFlavour\n";

        for (int i = 0; i < 6; i++) {
            cout << i << "\t";

            if (key[i] == -1)
                cout << "Empty\n";
            else
                cout << key[i] << "\t" << flavour[i] << endl;
        }
    }
};

int main() {
    Hash h;
    int choice;

    do {
        cout << "\n--- Cold Drink Shop ---";
        cout << "\n1. Insert Cold Drink";
        cout << "\n2. Display Cold Drinks";
        cout << "\n3. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            h.insert();
            break;

        case 2:
            h.display();
            break;

        case 3:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 3);

    return 0;
}

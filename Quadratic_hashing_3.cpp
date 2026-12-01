#include <iostream>
using namespace std;

class Hash {
    int table[11];

public:
    Hash() {
        for (int i = 0; i < 11; i++)
            table[i] = -1;
    }

    // Insert key
    void insert(int key) {
        int index = key % 11;

        for (int i = 0; i < 11; i++) {
            int newIndex = (index + i * i) % 11;

            if (table[newIndex] == -1) {
                table[newIndex] = key;
                return;
            }
        }

        cout << "Cannot insert " << key << endl;
    }

    // Display table
    void display() {
        cout << "\nIndex\tKey\n";

        for (int i = 0; i < 11; i++) {
            cout << i << "\t";

            if (table[i] == -1)
                cout << "Empty";
            else
                cout << table[i];

            cout << endl;
        }
    }
};

int main() {
    Hash h;

    int mangoes[11] = {
        25, 15, 10, 5, 11,
        19, 16, 36, 42, 28, 32
    };

    // Insert mango quantities
    for (int i = 0; i < 11; i++) {
        h.insert(mangoes[i]);
    }

    h.display();

    return 0;
}

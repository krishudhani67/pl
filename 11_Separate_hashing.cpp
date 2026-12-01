#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
};

class Hash {
    Node* table[20];

public:
    Hash() {
        for (int i = 0; i < 20; i++)
            table[i] = NULL;
    }

    // Insert key
    void insert(int key) {
        int index = key % 20;

        Node* n = new Node;
        n->data = key;
        n->next = NULL;

        if (table[index] == NULL) {
            table[index] = n;
        }
        else {
            Node* temp = table[index];

            while (temp->next != NULL)
                temp = temp->next;

            temp->next = n;
        }
    }

    // Display hash table
    void display() {
        for (int i = 0; i < 20; i++) {
            cout << i << " -> ";

            Node* temp = table[i];

            while (temp != NULL) {
                cout << temp->data << " -> ";
                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }
};

int main() {
    Hash h;

    int marks[20] = {
        33, 56, 78, 12, 10,
        67, 89, 99, 100, 23,
        45, 71, 39, 62, 59,
        90, 91, 20, 75, 66
    };

    // Insert all marks
    for (int i = 0; i < 20; i++) {
        h.insert(marks[i]);
    }

    h.display();

    return 0;
}

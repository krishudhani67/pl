#include <iostream>
using namespace std;

class node {
public:
    int token;
    node* next;

    node() {
        next = NULL;
    }
};

class CLL {
public:
    node* head;
    int count;
    int maximum;

    CLL(int m) {
        head = NULL;
        count = 0;
        maximum = m;
    }

    void placeOrder();
    void serveOrder();
    void displayOrder();
};

void CLL::placeOrder() {
    if (count == maximum) {
        cout << "Order queue is full\n";
        return;
    }

    node* p = new node;
    cout << "Enter token number: ";
    if (!(cin >> p->token)) {
        delete p;
        return;
    }

    if (head == NULL) {
        head = p;
        p->next = head;
    } else {
        node* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        temp->next = p;
        p->next = head;
    }

    count++;
    cout << "Order placed\n";
}

void CLL::serveOrder() {
    if (head == NULL) {
        cout << "No pending orders\n";
        return;
    }

    node* p = head;
    cout << "Serving token " << p->token << '\n';

    if (head->next == head) {
        head = NULL;
    } else {
        node* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        head = head->next;
        temp->next = head;
    }

    delete p;
    count--;
}

void CLL::displayOrder() {
    if (head == NULL) {
        cout << "No pending orders\n";
        return;
    }

    node* p = head;
    cout << "Pending tokens: ";
    do {
        cout << p->token << " ";
        p = p->next;
    } while (p != head);
    cout << '\n';
}

int main() {
    int m;
    cout << "Enter maximum number of pending orders: ";
    if (!(cin >> m) || m <= 0) {
        cout << "Enter a positive number\n";
        return 1;
    }

    CLL C(m);
    int choice;

    do {
        cout << "\nMenu\n";
        cout << "1. Place order\n";
        cout << "2. Serve order\n";
        cout << "3. Display orders\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:
                C.placeOrder();
                break;
            case 2:
                C.serveOrder();
                break;
            case 3:
                C.displayOrder();
                break;
            case 4:
                cout << "Exiting\n";
                break;
            default:
                cout << "Invalid choice\n";
        }
    } while (choice != 4);

    return 0;
}

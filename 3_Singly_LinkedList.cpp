#include <iostream>
#include <string>
using namespace std;

class node {
public:
    int id;
    string name;
    string company;
    float offer;
    node* next;

    node() {
        next = NULL;
    }

    void read() {
        cout << "Enter student ID: ";
        cin >> id;
        cout << "Enter name: ";
        cin >> name;
        cout << "Enter company: ";
        cin >> company;
        cout << "Enter package in LPA: ";
        cin >> offer;
    }

    void show() {
        cout << id << " | " << name << " | "
             << company << " | " << offer << " LPA\n";
    }
};

class student {
public:
    node* head;

    student() {
        head = NULL;
    }

    void insert_at_first();
    void insert_at_last();
    void delete_at_first();
    void delete_at_last();
    void delete_at_position();
    void search();
    void update();
    void sort();
    void display();
};

void student::insert_at_first() {
    node* n = new node;
    n->read();

    n->next = head;
    head = n;
}

void student::insert_at_last() {
    node* n = new node;
    n->read();

    if (head == NULL) {
        head = n;
        return;
    }

    node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = n;
}

void student::delete_at_first() {
    if (head == NULL) {
        cout << "List is empty\n";
        return;
    }

    node* temp = head;
    head = head->next;
    delete temp;
}

void student::delete_at_last() {
    if (head == NULL) {
        cout << "List is empty\n";
        return;
    }

    if (head->next == NULL) {
        delete_at_first();
        return;
    }

    // Stop at the second-last node.
    node* temp = head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }

    delete temp->next;
    temp->next = NULL;
}

// Delete the student whose ID matches the entered key.
void student::delete_at_position() {
    if (head == NULL) {
        cout << "List is empty\n";
        return;
    }

    int key;
    cout << "Enter student ID to delete: ";
    cin >> key;

    if (head->id == key) {
        delete_at_first();
        cout << "Record deleted\n";
        return;
    }

    node* temp = head;
    while (temp->next != NULL) {
        if (temp->next->id == key) {
            node* target = temp->next;
            temp->next = target->next;
            delete target;
            cout << "Record deleted\n";
            return;
        }
        temp = temp->next;
    }

    cout << "ID not found\n";
}

void student::search() {
    int key;
    cout << "Enter student ID to search: ";
    cin >> key;

    node* temp = head;
    while (temp != NULL) {
        if (temp->id == key) {
            cout << "ID | Name | Company | Package\n";
            temp->show();
            return;
        }
        temp = temp->next;
    }

    cout << "ID not found\n";
}

void student::update() {
    int key;
    cout << "Enter student ID to update: ";
    cin >> key;

    node* temp = head;
    while (temp != NULL) {
        if (temp->id == key) {
            cout << "Enter updated details\n";
            temp->read();
            cout << "Record updated\n";
            return;
        }
        temp = temp->next;
    }

    cout << "ID not found\n";
}

void student::sort() {
    if (head == NULL) {
        cout << "List is empty\n";
        return;
    }

    for (node* p = head; p != NULL; p = p->next) {
        for (node* q = p->next; q != NULL; q = q->next) {
            if (q->offer > p->offer) {
                // Move all four fields together.
                int tempId = p->id;
                p->id = q->id;
                q->id = tempId;

                string tempName = p->name;
                p->name = q->name;
                q->name = tempName;

                string tempCompany = p->company;
                p->company = q->company;
                q->company = tempCompany;

                float tempOffer = p->offer;
                p->offer = q->offer;
                q->offer = tempOffer;
            }
        }
    }

    cout << "Sorted by package, highest first\n";
    display();
}

void student::display() {
    if (head == NULL) {
        cout << "List is empty\n";
        return;
    }

    cout << "ID | Name | Company | Package\n";

    node* temp = head;
    while (temp != NULL) {
        temp->show();
        temp = temp->next;
    }
}

int main() {
    student s;
    int choice;

    do {
        cout << "\n--- Placement Information System ---\n";
        cout << "1. Insert at first\n";
        cout << "2. Insert at last\n";
        cout << "3. Display all students\n";
        cout << "4. Search by ID\n";
        cout << "5. Update by ID\n";
        cout << "6. Sort by package\n";
        cout << "7. Delete first student\n";
        cout << "8. Delete last student\n";
        cout << "9. Delete by ID\n";
        cout << "10. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1:  s.insert_at_first();    break;
            case 2:  s.insert_at_last();     break;
            case 3:  s.display();            break;
            case 4:  s.search();             break;
            case 5:  s.update();             break;
            case 6:  s.sort();               break;
            case 7:  s.delete_at_first();    break;
            case 8:  s.delete_at_last();     break;
            case 9:  s.delete_at_position(); break;
            case 10: cout << "Exiting\n";    break;
            default: cout << "Invalid choice\n";
        }
    } while (choice != 10);

    while (s.head != NULL) {
        s.delete_at_first();
    }

    return 0;
}

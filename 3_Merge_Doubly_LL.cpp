#include <iostream>
using namespace std;

class node {
public:
    int marks;
    node* prev;
    node* next;

    node() {
        prev = NULL;
        next = NULL;
    }
};

class doubly_list {
public:
    node* head;
    node* tail;

    doubly_list() {
        head = NULL;
        tail = NULL;
    }

    void insert_at_last(int marks);
    void sort();
    void merge(doubly_list &L1, doubly_list &L2);
    void display();

    ~doubly_list();
};

void doubly_list::insert_at_last(int marks) {
    node* n = new node;
    n->marks = marks;

    if (head == NULL) {
        head = n;
        tail = n;
        return;
    }

    tail->next = n;
    n->prev = tail;
    tail = n;
}

void doubly_list::sort() {
    for (node* p = head; p != NULL; p = p->next) {
        for (node* q = p->next; q != NULL; q = q->next) {
            if (p->marks > q->marks) {
                int temp = p->marks;
                p->marks = q->marks;
                q->marks = temp;
            }
        }
    }
}

void doubly_list::merge(doubly_list &L1, doubly_list &L2) {
    node* p = L1.head;
    node* q = L2.head;

    while (p != NULL && q != NULL) {
        if (p->marks <= q->marks) {
            insert_at_last(p->marks);
            p = p->next;
        } else {
            insert_at_last(q->marks);
            q = q->next;
        }
    }

    while (p != NULL) {
        insert_at_last(p->marks);
        p = p->next;
    }

    while (q != NULL) {
        insert_at_last(q->marks);
        q = q->next;
    }
}

void doubly_list::display() {
    if (head == NULL) {
        cout << "List is empty\n";
        return;
    }

    node* temp = head;
    while (temp != NULL) {
        cout << temp->marks << " ";
        temp = temp->next;
    }
    cout << endl;
}

doubly_list::~doubly_list() {
    while (head != NULL) {
        node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    doubly_list L1, L2, result;
    int n, marks;

    cout << "Enter number of candidates in first list: ";
    cin >> n;
    cout << "Enter their marks: ";
    for (int i = 0; i < n; i++) {
        cin >> marks;
        L1.insert_at_last(marks);
    }

    cout << "Enter number of candidates in second list: ";
    cin >> n;
    cout << "Enter their marks: ";
    for (int i = 0; i < n; i++) {
        cin >> marks;
        L2.insert_at_last(marks);
    }

    L1.sort();
    L2.sort();

    cout << "\nSorted first list: ";
    L1.display();

    cout << "Sorted second list: ";
    L2.display();

    result.merge(L1,L2);

    cout << "Merged sorted list: ";
    result.display();

    return 0;
}

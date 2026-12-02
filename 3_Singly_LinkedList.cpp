#include <iostream>
using namespace std;

class node{
public:
    int seat;
    node* next;

    node(){
        next = NULL;
    }
};

class railway{
public:
    node* head;

    railway(){
        head = NULL;
    }

    void insert_at_begin();
    void insert_at_last();
    void insert_in_between();
    void delete_at_first();
    void delete_at_last();
    void delete_at_between();
    void search();
    void update();
    void display();
};

// 1. INSERT AT BEGINNING
void railway::insert_at_begin(){

    node* temp = new node;

    cout<<"Enter Seat Number: ";
    cin>>temp->seat;

    temp->next = head;
    head = temp;
}

// 2. INSERT AT LAST
void railway::insert_at_last(){

    node* temp = new node;

    cout<<"Enter Seat Number: ";
    cin>>temp->seat;

    if(head == NULL){
        head = temp;
        return;
    }

    node* p = head;

    while(p->next != NULL){
        p = p->next;
    }

    p->next = temp;
}

// 3. INSERT IN BETWEEN
void railway::insert_in_between(){

    int val;
    cout<<"Enter seat after which to insert: ";
    cin>>val;

    node* p = head;

    while(p != NULL && p->seat != val){
        p = p->next;
    }

    if(p == NULL){
        cout<<"Seat not found\n";
        return;
    }

    node* temp = new node;

    cout<<"Enter new seat: ";
    cin>>temp->seat;

    temp->next = p->next;
    p->next = temp;
}

// 4. DELETE FIRST
void railway::delete_at_first(){

    if(head == NULL){
        cout<<"List is empty\n";
        return;
    }

    node* temp = head;

    head = head->next;
    delete temp;
}

// 5. DELETE LAST
void railway::delete_at_last(){

    if(head == NULL){
        cout<<"List is empty\n";
        return;
    }

    if(head->next == NULL){
        delete_at_first();
        return;
    }

    node* p = head;

    while(p->next->next != NULL){
        p = p->next;
    }

    delete p->next;
    p->next = NULL;
}

// 6. DELETE IN BETWEEN
void railway::delete_at_between(){

    int pos;
    cout<<"Enter position: ";
    cin>>pos;

    if(pos <= 0 || head == NULL){
        cout<<"Invalid position\n";
        return;
    }

    if(pos == 1){
        delete_at_first();
        return;
    }

    node* p = head;

    for(int i=1; i<pos-1 && p!=NULL; i++){
        p = p->next;
    }

    if(p == NULL || p->next == NULL){
        cout<<"Invalid position\n";
        return;
    }

    node* temp = p->next;

    p->next = temp->next;
    delete temp;
}

// 7. SEARCH
void railway::search(){

    int val;
    cout<<"Enter seat to search: ";
    cin>>val;

    node* p = head;
    int pos = 1;

    while(p != NULL){

        if(p->seat == val){
            cout<<"Seat found at position: "<<pos<<endl;
            return;
        }

        p = p->next;
        pos++;
    }

    cout<<"Seat not found\n";
}

// 8. UPDATE
void railway::update(){

    int val;
    cout<<"Enter seat to update: ";
    cin>>val;

    node* p = head;

    while(p != NULL){

        if(p->seat == val){

            cout<<"Enter new seat number: ";
            cin>>p->seat;

            cout<<"Seat updated successfully\n";
            return;
        }

        p = p->next;
    }

    cout<<"Seat not found\n";
}

// 9. DISPLAY
void railway::display(){

    if(head == NULL){
        cout<<"List is empty\n";
        return;
    }

    node* p = head;

    cout<<"Reserved Seats: ";

    while(p != NULL){
        cout<<p->seat<<" ";
        p = p->next;
    }

    cout<<endl;
}

// MAIN FUNCTION
int main(){

    railway R;
    int ch;

    do{
        cout<<"\n===== RAILWAY RESERVATION =====\n";
        cout<<"1. Insert at beginning\n";
        cout<<"2. Insert at last\n";
        cout<<"3. Insert in between\n";
        cout<<"4. Delete first\n";
        cout<<"5. Delete last\n";
        cout<<"6. Delete at position\n";
        cout<<"7. Search\n";
        cout<<"8. Update\n";
        cout<<"9. Display\n";
        cout<<"10. Exit\n";
        cout<<"Enter choice: ";
        cin>>ch;

        switch(ch){

            case 1: R.insert_at_begin(); break;
            case 2: R.insert_at_last(); break;
            case 3: R.insert_in_between(); break;
            case 4: R.delete_at_first(); break;
            case 5: R.delete_at_last(); break;
            case 6: R.delete_at_between(); break;
            case 7: R.search(); break;
            case 8: R.update(); break;
            case 9: R.display(); break;
            case 10: break;

            default: cout<<"Invalid choice\n";
        }

    }while(ch != 10);

    return 0;
}

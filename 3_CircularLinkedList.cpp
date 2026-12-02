#include <iostream>
#include <string>
using namespace std;

class node{
public:
    int orderNo;
    string pizzaName;
    int amount;
    node* next;

    node(){
        next = NULL;
    }
};

class PizzaParlour{
public:
    node* head;

    PizzaParlour(){
        head = NULL;
    }

    void insert();
    void Delete();
    void display();
};

// 1. INSERT AT LAST
void PizzaParlour::insert(){

    node* temp = new node;

    cout<<"Enter Order Number: ";
    cin>>temp->orderNo;

    cout<<"Enter Pizza Name: ";
    cin>>temp->pizzaName;

    cout<<"Enter Price: ";
    cin>>temp->amount;

    if(head == NULL){
        head = temp;
        temp->next = head;
    }
    else{
        node* p = head;

        while(p->next != head){
            p = p->next;
        }

        p->next = temp;
        temp->next = head;
    }
}

// 2. DELETE AT FIRST
void PizzaParlour::Delete(){

    if(head == NULL){
        cout<<"No orders available\n";
        return;
    }

    node* temp = head;

    // Only one node
    if(head->next == head){
        head = NULL;
    }
    else{
        node* p = head;

        while(p->next != head){
            p = p->next;
        }

        head = head->next;
        p->next = head;
    }

    delete temp;
    cout<<"Order served successfully\n";
}

// 3. DISPLAY
void PizzaParlour::display(){

    if(head == NULL){
        cout<<"No orders available\n";
        return;
    }

    node* p = head;

    do{
        cout<<p->orderNo<<"\t"
            <<p->pizzaName<<"\t"
            <<p->amount<<endl;

        p = p->next;

    }while(p != head);
}

int main(){

    PizzaParlour p;
    int ch;

    do{
        cout<<"\n1. Place Order";
        cout<<"\n2. Serve Order";
        cout<<"\n3. Display Orders";
        cout<<"\n4. Exit";
        cout<<"\nEnter choice: ";
        cin>>ch;

        switch(ch){
            case 1: p.insert(); break;
            case 2: p.Delete(); break;
            case 3: p.display(); break;
            case 4: break;
            default: cout<<"Invalid choice\n";
        }

    }while(ch != 4);

    return 0;
}

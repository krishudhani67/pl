#include <iostream>
#include <string>
using namespace std;

struct customer{
    int id;
    string name;
    string mobile;
    string city;
};

class Management{
public:
    customer c[50];
    int n;

    Management(){
        n = 0;
    }

    void read();
    void display();
    void insert_begin();
    void insert_end();
    void insert_between();
    void update();
    void Delete();
};

// 1. READ MULTIPLE RECORDS
void Management::read(){

    int total;
    cout<<"Enter number of customers: ";
    cin>>total;

    for(int i=0; i<total && n<50; i++){
        insert_end();
    }
}

// 2. INSERT AT END
void Management::insert_end(){

    if(n == 50){
        cout<<"Array is full\n";
        return;
    }

    cout<<"Enter ID: ";
    cin>>c[n].id;

    cout<<"Enter Name: ";
    cin>>c[n].name;

    cout<<"Enter Mobile: ";
    cin>>c[n].mobile;

    cout<<"Enter City: ";
    cin>>c[n].city;

    n++;
}

// 3. INSERT AT BEGINNING
void Management::insert_begin(){

    if(n == 50){
        cout<<"Array is full\n";
        return;
    }

    for(int i=n; i>0; i--){
        c[i] = c[i-1];
    }

    cout<<"Enter ID, Name, Mobile, City: ";
    cin>>c[0].id>>c[0].name
       >>c[0].mobile>>c[0].city;

    n++;
}

// 4. INSERT AT GIVEN POSITION
void Management::insert_between(){

    int pos;

    cout<<"Enter position: ";
    cin>>pos;

    if(n == 50 || pos<1 || pos>n+1){
        cout<<"Invalid position or array full\n";
        return;
    }

    for(int i=n; i>=pos; i--){
        c[i] = c[i-1];
    }

    cout<<"Enter ID, Name, Mobile, City: ";
    cin>>c[pos-1].id>>c[pos-1].name
       >>c[pos-1].mobile>>c[pos-1].city;

    n++;
}

// 5. DISPLAY
void Management::display(){

    if(n == 0){
        cout<<"No records available\n";
        return;
    }

    cout<<"\nID\tName\tMobile\t\tCity\n";

    for(int i=0; i<n; i++){

        cout<<c[i].id<<"\t"
            <<c[i].name<<"\t"
            <<c[i].mobile<<"\t"
            <<c[i].city<<endl;
    }
}

// 6. UPDATE
void Management::update(){

    int key;

    cout<<"Enter customer ID to update: ";
    cin>>key;

    for(int i=0; i<n; i++){

        if(c[i].id == key){

            cout<<"Enter new Name, Mobile, City: ";
            cin>>c[i].name>>c[i].mobile>>c[i].city;

            cout<<"Record updated\n";
            return;
        }
    }

    cout<<"Customer not found\n";
}

// 7. DELETE
void Management::Delete(){

    int key;

    cout<<"Enter customer ID to delete: ";
    cin>>key;

    for(int i=0; i<n; i++){

        if(c[i].id == key){

            for(int j=i; j<n-1; j++){
                c[j] = c[j+1];
            }

            n--;

            cout<<"Record deleted\n";
            return;
        }
    }

    cout<<"Customer not found\n";
}

int main(){

    Management m;
    int ch;

    do{
        cout<<"\n1. Read Records";
        cout<<"\n2. Insert at Beginning";
        cout<<"\n3. Insert at End";
        cout<<"\n4. Insert at Position";
        cout<<"\n5. Display";
        cout<<"\n6. Update";
        cout<<"\n7. Delete";
        cout<<"\n8. Exit";
        cout<<"\nEnter choice: ";
        cin>>ch;

        switch(ch){

            case 1: m.read(); break;
            case 2: m.insert_begin(); break;
            case 3: m.insert_end(); break;
            case 4: m.insert_between(); break;
            case 5: m.display(); break;
            case 6: m.update(); break;
            case 7: m.Delete(); break;
            case 8: break;

            default: cout<<"Invalid choice\n";
        }

    }while(ch != 8);

    return 0;
}

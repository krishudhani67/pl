#include <iostream>
#include <string>
using namespace std;

class Aadhar{
public:
    string no;
    string name;
    string dob;
    string address;
};

class Management{
public:
    Aadhar a[50];
    int n;

    Management(){
        n = 0;
    }

    void add();
    void display();
    void search();
    void update();
    void Delete();
};

// 1. ADD RECORD
void Management::add(){

    if(n == 50){
        cout<<"Database is full\n";
        return;
    }

    cout<<"Enter Aadhar Number: ";
    cin>>a[n].no;

    cout<<"Enter Name: ";
    cin>>a[n].name;

    cout<<"Enter DOB: ";
    cin>>a[n].dob;

    cout<<"Enter Address: ";
    cin>>a[n].address;

    n++;
}

// 2. DISPLAY RECORDS
void Management::display(){

    if(n == 0){
        cout<<"Database is empty\n";
        return;
    }

    for(int i=0; i<n; i++){
        cout<<a[i].no<<"\t"
            <<a[i].name<<"\t"
            <<a[i].dob<<"\t"
            <<a[i].address<<endl;
    }
}

// 3. SEARCH RECORD
void Management::search(){

    string key;

    cout<<"Enter Aadhar Number to search: ";
    cin>>key;

    for(int i=0; i<n; i++){

        if(a[i].no == key){

            cout<<a[i].no<<" "
                <<a[i].name<<" "
                <<a[i].dob<<" "
                <<a[i].address<<endl;

            return;
        }
    }

    cout<<"Record not found\n";
}

// 4. UPDATE RECORD
void Management::update(){

    string key;

    cout<<"Enter Aadhar Number to update: ";
    cin>>key;

    for(int i=0; i<n; i++){

        if(a[i].no == key){

            cout<<"Enter New Name: ";
            cin>>a[i].name;

            cout<<"Enter New DOB: ";
            cin>>a[i].dob;

            cout<<"Enter New Address: ";
            cin>>a[i].address;

            cout<<"Record updated\n";
            return;
        }
    }

    cout<<"Record not found\n";
}

// 5. DELETE RECORD
void Management::Delete(){

    string key;

    cout<<"Enter Aadhar Number to delete: ";
    cin>>key;

    for(int i=0; i<n; i++){

        if(a[i].no == key){

            for(int j=i; j<n-1; j++){
                a[j] = a[j+1];
            }

            n--;

            cout<<"Record deleted\n";
            return;
        }
    }

    cout<<"Record not found\n";
}

int main(){

    Management m;
    int ch;

    do{
        cout<<"\n1. Add Record";
        cout<<"\n2. Display Records";
        cout<<"\n3. Search Record";
        cout<<"\n4. Update Record";
        cout<<"\n5. Delete Record";
        cout<<"\n6. Exit";
        cout<<"\nEnter choice: ";
        cin>>ch;

        switch(ch){

            case 1: m.add(); break;
            case 2: m.display(); break;
            case 3: m.search(); break;
            case 4: m.update(); break;
            case 5: m.Delete(); break;
            case 6: break;

            default: cout<<"Invalid choice\n";
        }

    }while(ch != 6);

    return 0;
}

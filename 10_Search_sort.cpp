#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class student{
    public:
        int rollno;
        string name;
        float sgpa;
        string department;

        void read();
        void display();

};

void student::read(){
    
    cout<<"Name : ";
    getline(cin,name);
    cout<<"Department : ";
    getline(cin,department);
    cout<<"Roll No. : ";
    cin>>rollno;
    cout<<"SGPA : ";
    cin>>sgpa;

}

void student::display(){
    cout<<"Name : "<<name<<endl; 
    cout<<"Department : "<<department<<endl; 
    cout<<"Roll No. : "<<rollno<<endl; 
    cout<<"SGPA : "<<sgpa<<endl; 
    cout<<"\n\n";
} 

    student s[100];
    int n;

void rollcall_bubbleSort() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (s[j].rollno > s[j + 1].rollno) {
                swap(s[j], s[j + 1]);
            }
        }

        cout << "\nAfter pass " << i + 1 << ":\n";
        for (int k = 0; k < n; k++) {
            s[k].display();
        }
    }
}


void students_insertionSort(){

    for(int i=1;i<n;i++){
        student current = s[i];
        int prev = i-1;
        while(prev>=0 && s[prev].name>current.name){
            s[prev+1] = s[prev];
            prev--;
        }
        s[prev+1] = current;
    }
}



int partition(int st, int end){
    float pivot = s[end].sgpa;
    int index = st-1;
    for(int j=st; j<end;j++){
        if(s[j].sgpa >= pivot){
            index++;
            swap(s[j],s[index]);
        }
    }
    index++;
    swap(s[end],s[index]);
    return index;

}

void tenToppers_quickSort(int st, int end){
    
    if(st<end){
        int pivIdx = partition(st,end);

        tenToppers_quickSort(st, pivIdx-1);
        tenToppers_quickSort(pivIdx+1, end);
    } 
}

void sameSgpa_linearSearch(){
    float key;
    int flag = 0;
    cout<<"Enter SGPA to search : ";
    cin>>key;
    for(int i=0;i<n;i++){

        if(s[i].sgpa == key){
            s[i].display();
            flag =1;
        }
    }
    if(flag==0){
        cout<<"\nNo student found with SGPA\n";
    }

}


void searchStudent_binarySearch(){

    string key;
    cin.ignore();

    cout << "Enter Student name to search: ";
    getline(cin, key);

    int low = 0, high = n-1;
    int pos = -1;

    while(low <= high){

        int mid = (low+high)/2;

        if(s[mid].name == key){
            pos = mid;
            break;
        }
        else if(s[mid].name < key){
            low = mid+1;
        }
        else{
            high = mid-1;
        }
    }

    if(pos == -1){
        cout << "\nStudent not found";
    }
    else{
        cout << "\nStudents found:\n";

        int i = pos;

        while(i > 0 && s[i-1].name == key){
            i--;
        }

        while(i < n && s[i].name == key){
            s[i].display();
            i++;
        }
    }
}

void checkDepartment_fibonacciSearch(){

    int fib1 = 1, fib2 = 0;
    int fib = fib1 + fib2;

    string key;

    cout << "Enter student name: ";
    cin.ignore();
    getline(cin, key);


    while(fib < n){
        fib2 = fib1;
        fib1 = fib;
        fib = fib1 + fib2;
    }

    int offset = -1;
    int pos = -1;

    while(fib > 1){

        int i = min(offset + fib2, n-1);

        if(s[i].name < key){
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;
            offset = i;
        }

        else if(s[i].name > key){
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        }

        else{
            pos = i;
            break;
        }
    }

    if(pos == -1 && fib1 && offset+1 < n){
        if(s[offset+1].name == key){
            pos = offset+1;
        }
    }

    if(pos != -1){

        if(s[pos].department == "CS"){
            cout << "\nStudent belongs to CS department.\n";
        }
        else{
            cout << "\nStudent does not belong to CS department.\n";
        }

        s[pos].display();
    }
    else{
        cout << "\nStudent not found!\n";
    }
}




int main(){

    cout<<"Enter number of students : ";
    cin>>n;
    cout<<endl;
    cin.ignore();
    for(int i=0;i<n;i++){
        cout<<"Enter details of student "<<i+1<<" : "<<endl;
        s[i].read();
        cin.ignore();
    }

    int choice;
    do{
        cout<<"Enter Choice - \n";
        cout<<"1. Display Student Database\n";
        cout<<"2. List of students according to roll numbers\n";
        cout<<"3. List of students alphabetically.\n";
        cout<<"4. Arrange list of students to find out first ten toppers from a class.\n";
        cout<<"5. Search students according to SGPA\n";
        cout<<"6. Search a particular student according to name\n";
        cout<<"7. Search whether a particular student belongs to computer department or not\n";
        cout<<"8. Exit\n";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"---------Students DataBase ---------\n\n";
                for(int i=0;i<n;i++){   
                    s[i].display();
                }
                break;

            case 2:
                rollcall_bubbleSort();
                for(int i=0;i<n;i++){   
                    s[i].display();
                }
                break;

            case 3:
                students_insertionSort();
                for(int i=0;i<n;i++){   
                    s[i].display();
                }
                break;
            
            case 4:
                tenToppers_quickSort(0, n-1);
                cout<<" - Top 10 Toppers - \n";
                for(int i=0;i<n && i<10;i++){   
                    s[i].display();
                }
                break;

            case 5:
                sameSgpa_linearSearch();
                break;

            case 6:
                students_insertionSort();
                searchStudent_binarySearch();
                break;

            case 7:
                students_insertionSort();
                checkDepartment_fibonacciSearch();
                break;

            case 8:
                cout<<"Exiting...."<<endl;
                break;
            

            default:
                cout<<"Enter Valid Choice "<<endl;
                break;
                

        }


    }while(choice!=8);
}


#include <iostream>
using namespace std;

#define MAX 5

class Deque {
    int arr[MAX];
    int front, rear;

public:
    Deque(){
        front = rear = -1;
    }

    bool isEmpty(){
        return front == -1;
    }

    bool isFull(){
        return (rear + 1) % MAX == front;
    }

    void insertFront(int x){
        if(isFull()){
            cout<<"Overflow\n";
            return;
        }

        if(isEmpty()){
            front = rear = 0;
        }
        else{
            front = (front - 1 + MAX) % MAX;
        }

        arr[front] = x;
    }

    void insertRear(int x){
        if(isFull()){
            cout<<"Overflow\n";
            return;
        }

        if(isEmpty()){
            front = rear = 0;
        }
        else{
            rear = (rear + 1) % MAX;
        }

        arr[rear] = x;
    }

    void deleteFront(){
        if(isEmpty()){
            cout<<"Underflow\n";
            return;
        }

        cout<<"Deleted: "<<arr[front]<<endl;

        if(front == rear){
            front = rear = -1;
        }
        else{
            front = (front + 1) % MAX;
        }
    }

    void display(){
        if(isEmpty()){
            cout<<"Queue is empty\n";
            return;
        }

        int i = front;

        while(true){
            cout<<arr[i]<<" ";

            if(i == rear)
                break;

            i = (i + 1) % MAX;
        }

        cout<<endl;
    }
};

int main(){
    Deque d;
    int ch, x;

    do{
        cout<<"\n1. Insert Front";
        cout<<"\n2. Insert Rear";
        cout<<"\n3. Delete Front";
        cout<<"\n4. Display";
        cout<<"\n5. Exit";
        cout<<"\nEnter choice: ";
        cin>>ch;

        switch(ch){
            case 1:
                cout<<"Enter customer ID: ";
                cin>>x;
                d.insertFront(x);
                break;

            case 2:
                cout<<"Enter customer ID: ";
                cin>>x;
                d.insertRear(x);
                break;

            case 3:
                d.deleteFront();
                break;

            case 4:
                d.display();
                break;

            case 5:
                break;

            default:
                cout<<"Invalid choice\n";
        }

    }while(ch != 5);

    return 0;
}

#include <iostream>
using namespace std;

class deque{
	char arr[50];
	int front,rear;
	
	public:
		deque(){
			front=rear=-1;
		}
		
		void insertRear(char ch){
			arr[++rear] = ch;
		}
		
		char deleteFront(){
			front++;
			return arr[front];
			
		}
		char deleteRear(){
			return arr[rear--];
			
		}
		
		bool isPalindrome(){
			while(front<rear){
				if(deleteRear() != deleteFront()){
					return false;
				}
			}
			return true;
		}
};


int main(){
	deque q;
	string str;
	cout<<"Enter String to check it is palidrome or not : ";
	cin>>str;
	for(int i=0;i<str.size();i++){
		q.insertRear(str[i]);
	}
	if(q.isPalindrome()){
		cout<<str<<" string is palindrome :)"<<endl;
	}
	else{
		cout<<str<<" string is not a palindrome :("<<endl;
	}
	
}




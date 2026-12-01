#include <iostream>
#include <string>
#include <cmath>

using namespace std;

#define SIZE 50

class stack{
    char stk[SIZE];
    int top ;

    public:
        stack(){
            top=-1;
        }

        void push(char element);
        char pop();
        bool isFull();
        bool isEmpty();
        int priority(char element);
        void prefix_to_infix();
        void infix_to_postfix();
        void postfixEvaluation();

};

bool stack::isEmpty(){
    if(top==-1){
        return true;
    }
    else{
        return false;
    }
}
bool stack::isFull(){
    if(top==SIZE-1){
        return true;
    }
    else{
        return false;
    }
}

void stack::push(char element){
    if(top == SIZE-1 ){
        cout<<"Stack is Full\n";
    }
    else{
        top++;
        stk[top] = element;
        
    }
}

char stack::pop(){
    if(top==-1){
        cout<<"Stack is Empty\n";
        return -1;
    }
    else{
        return stk[top--];
    }
}

int stack::priority(char ch){
    if (ch == '(') return 1;
    if (ch == '+' || ch == '-') return 2;
    if (ch == '*' || ch == '/') return 3;
    if (ch == '^') return 4;
    return -1;
}

void stack::infix_to_postfix(){
    string infix;
    char postfix[SIZE];
    int i=0, k=0;
    top=-1;
    char ch;
   
    cout<<"Enter Infix Expression : ";
    cin>>infix;
    
    for(i=0; i<infix.size();i++){
        ch = infix[i];


        if(ch=='('){
            push(ch);
        }
        else if(ch>='A' && ch<='Z' ||
                ch>='a' && ch<='z' ||
                ch>='0' && ch<='9')
                {
                    postfix[k] = ch;
                    k++;
        }

        else if(ch==')'){
            while(top!=-1 && stk[top]!='('){
                postfix[k]=pop();
                k++;
            }
            pop();
        }

        else{
            while(top!=-1 && (priority(ch) < priority(stk[top]) ||
                (priority(ch) == priority(stk[top]) && ch != '^'))){

                postfix[k]=pop();
                k++;
            }
            push(ch);
        }
        
    }

    while(top!=-1){
        postfix[k] = pop();
        
        k++;
    }
    postfix[k] = '\0';
    cout<<"Postfix expression : "<<postfix<<endl;
}

void stack::prefix_to_infix(){
    string prefix;
    string s[50];   
    int t = -1;
    cout<<"Enter Prefix Expression : ";
    cin>>prefix;
    for(int i=prefix.length()-1; i>=0; i--){
        char ch = prefix[i];
        if(ch=='+' || ch=='-' || ch=='*' || ch=='/' ||ch=='^'){

            string op1 = s[t--];
            string op2 = s[t--];

            string temp = "(" + op1 + ch + op2 + ")";
            t++;
            s[t]=temp;
        }
        else{
            t++;
            s[t] = string(1,ch);
        }
    }
    
    cout<<"\nInfix Expression : "<<s[t]<<endl;


}

void stack::postfixEvaluation(){
    char postfix[50];
    char ch;
    int s[50];
    int a,b,result;
    int t=-1;

    cout<<"Enter Postfix Expression : ";
    cin>>postfix;

    for(int i=0;postfix[i] != '\0'; i++){
        ch = postfix[i];

        if(ch>='0' && ch<='9'){
            t++;
            s[t]=ch-'0';
        }
        else{

            b=s[t--];
            a=s[t--];

            switch (ch)
            {
            case '+':
                result = a+b;
                break;

            case '-':
                result = a-b;
                break;

            case '*':
                result = a*b;
                break;

            case '/':
                if(b==0){
                    cout<<"Error : division by zero";
                    return;
                }
                else{
                    result = a/b;
                    
                }
                break;
            
            case '^':
                result = pow(a,b);
                break;

            default:
                cout<<"Invalid Operator";
                return;
            }
            t++;
            s[t] = result;
        }
    }
    cout<<"\nEvaluated value : "<<s[t]<<endl;
}

int main(){
    int n;
    stack s;
    do{
      
      cout<<"====== MENU ======"<<endl;
      cout<<"1. prefix to infix\n";  
      cout<<"2. infix to postfix\n";  
      cout<<"3. Postfix evaluation \n";  
      cout<<"4. Exit"<<endl;

      cout<<"Enter choice : ";
      cin>>n;
      cout<<endl;

      switch(n){
        case 1:
        {
            s.prefix_to_infix();
            break;
        }   
        case 2:
        {
            s.infix_to_postfix();
            break;
        }
        case 3:
            s.postfixEvaluation();
            break;

        case 4:
            cout<<"Exiting"<<endl;
            break;

        default:
            cout<<"Invalid choice ";
            
      }
    }while(n!=4);
}


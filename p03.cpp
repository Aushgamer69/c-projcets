// - Built a simple C++ console calculator that takes two numbers and an operator (`+`, `-`, `*`, `/`, `%`) from the user.
// - Used a `switch` statement to keep operation handling clean and readable, paired with a `default` branch for invalid operators.
// - Added basic zero checks on `/` and `%` so the program catches division and modulo by zero instead of crashing.
// - Practiced standard console I/O (`cin`/`cout`) and integer arithmetic in C++.
#include<iostream>
using namespace std;

int main(){
    int number1 , number2;
    char op;
    cout<<"enter number 1 : "<<endl;
    cin>>number1;
    cout<<"+ , - , * ,/ , % : "<<endl;
    cin>> op;
    cout<<"enter number 2 :"<<endl;
    cin>>number2;

    switch (op)
    {
    case '+':
        cout<<number1+number2<<endl;
        break;

    case '-':
        cout<<number1-number2<<endl;
        break;
    
    case '*':
        cout<<number1*number2<<endl;
        break;
    
    case '/':
        if (number2 !=0)
        {
            cout<< number1 / number2<<endl;
        }else
        {
            cout<<"error divison by zero!"<<endl;
        }
         
        break;
    case '%':
       if (number2 !=0)
        {
            cout<< number1 % number2<<endl;
        }else
        {
            cout<<"error percentile by zero!"<<endl;
        }
        break;
    
    default:
    cout<<"invalid operator"<<endl;
     break;
    }


    return 0;
}

#include<iostream>
using namespace std;

int main()
{
    int num1,num2;
    cin >> num1 >> num2;
    cout << "The value of num1 is: " << num1 << endl;
    cout << "The address of num1 is: " << &num1<< endl;
    cout << "The value of num2 is: " << num2 << endl;
    cout << "The address of num2 is: " << &num2<< endl;

    //Pointers - Stores the address of a variable
    int *p1 = &num1; //Pointer to num1
    int *p2 = &num2; //Pointer to num2
    cout << "The value of p1 is: " << p1 << endl; //Address of num1
    cout << &p1 << endl; //Address of p1

    cout << "Value at the address stored in p1: " << *p1 << endl; //Value of num1
    // *p1 is called dereferencing operator, 
    //it gives the value at the address stored in p1. 
    //In this case, it gives the value of num1.

    
    //Note  - The type of pointer should be same as the type of variable it is pointing to. For example, if we have a variable of type int, then the pointer should be of type int*.
    return 0;


}
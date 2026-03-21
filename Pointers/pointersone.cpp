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
    return 0;


}
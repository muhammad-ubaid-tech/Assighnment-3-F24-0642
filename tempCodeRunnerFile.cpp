#include <iostream>
using namespace std;

int main() {
  int age;
  cout << "Enter Your age: ";
  cin >> age;

  if (age >= 18) {
    cout << "You are an adult" << endl;
    cout << "You have to cast vote" << endl;
  }
   else {
    cout << "Your age is below 18" << endl;
    cout << "You cannot cast vote" << endl;
  }
  return 0;
}
#include <iostream>
using namespace std;

struct Student
{
  int id;
  string name;
  float cgpa;
}; // a record:
// mixed data in one unit
int main()
{
  Student s[3] = {{1, "Ali", 3.4}, {2, "Sara", 3.8}, {3, "Zain", 3.1}};
  // an array of records
  for (int i = 0; i < 3; i++)
    cout << s[i].id << " " << s[i].name << " " << s[i].cgpa << endl;
// |_________________________________________________________|
  cout << "Array is DS" << endl;
  // first way to create
  int marks[5];

  // second way to create
  int people_count[5] = {23, 232, 32, 21, 43};

  // third way to create
  int books_count[] = {32, 323, 23};
}

/*
A data structure is a particular way of organizing and storing data in a computer
so that it can be accessed and modified efficiently.

*/
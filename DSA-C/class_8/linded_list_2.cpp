#include<iostream>
using namespace std;

struct Node{
  char data;
  Node *nex_ptr;
};

int main(){
  Node *a = new Node{'A', nullptr};
  Node *b = new Node{'B', nullptr};
  Node *c = new Node{'C', nullptr};
  a->nex_ptr = b;
  b->nex_ptr = c;
  Node *head = a;// start
  for (Node* p = head; p != nullptr; p = p->nex_ptr)
         cout << p->data << " -> ";

  cout << "NULL" << endl;

}
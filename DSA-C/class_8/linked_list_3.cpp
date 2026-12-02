#include<iostream>
using namespace std;

class Node{
  public:
  char data;
    Node *nex_ptr;
     Node (char x){
       data = x;
       nex_ptr = NULL;
     }
};

class  linked_list{
  Node *str_ptr;
  Node *end_ptr;
  public:
     linked_list(){
       str_ptr = NULL;
       end_ptr = NULL;
     }
     void Inser_at_start(char y){
       Node *node_1 = new Node(y);// pointing A | pointing B |pointing C
       if(str_ptr == NULL){
         str_ptr = node_1;// pointing A |
         end_ptr = node_1;// pointing A |
       }
       else {
         node_1->nex_ptr = str_ptr; // this new pointer will point --> pointing start (A's node); and start pointer will point this new one.//this new pointer will point --> pointing start (A's node); and start pointer will point this new one
         str_ptr = node_1;  
       }
     }
     void print(){
       for (Node *i = str_ptr; i != NULL; i = i->nex_ptr){
         cout << i->data << " <-- ";
       }
     }
};

int main (){
  linked_list object_1;
  object_1.Inser_at_start('A');
  object_1.Inser_at_start('B');
  object_1.Inser_at_start('C');
  object_1.Inser_at_start('D');
  object_1.Inser_at_start('E');
  object_1.print();
}
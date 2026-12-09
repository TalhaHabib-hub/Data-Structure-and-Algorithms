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
     //inserting at start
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
     //starting f
     void Insert_at_end(char j){
       Node *node = new Node(j);
       if(str_ptr == NULL){
         str_ptr = node;
         end_ptr = node;
       }else{
         end_ptr->nex_ptr = node;
         end_ptr = node;
          }
     }
     void delete_from_start(){
      if(str_ptr == NULL){
        cout << "Linked list is empty " << endl;
        return;
      }else{
        Node *temp_ptr = str_ptr;
        str_ptr = str_ptr->nex_ptr;
        temp_ptr->nex_ptr = NULL;
        delete temp_ptr;
      }

     }
     void print(){
       for (Node *i = str_ptr; i != NULL; i = i->nex_ptr){
         cout << i->data << " -> ";
       }
     }

     // delete from the end
     void delete_from_end(){
      if (str_ptr == NULL){
        cout<<"empty linked list "<<endl;
        return;
      }else{
        Node *temp = str_ptr;
        while(temp->nex_ptr != end_ptr){
          temp = temp->nex_ptr;
        } 
        end_ptr = temp;
        delete temp->nex_ptr;
        end_ptr->nex_ptr = NULL;
      }
     }
};

int main (){
  linked_list object_1;
  object_1.Insert_at_end('A');
  object_1.Insert_at_end('B');
  object_1.Insert_at_end('C');
  // object_1.Inser_at_start('B');
  // object_1.Inser_at_start('C');
  // object_1.Inser_at_start('D');
  // object_1.Inser_at_start('E');
  object_1.print();
  cout << endl;
  object_1.delete_from_end();
  object_1.print();

  // cout << "__________________";
  
}
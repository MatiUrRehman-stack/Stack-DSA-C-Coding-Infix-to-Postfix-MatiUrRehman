#include <iostream>
using namespace std;

#include "stackNode.hpp"
/*============Stack Class==============*/
class Stack{
private:
   Node *head, *tail;
public:
   //====Constructer
   Stack(): head(nullptr), tail(nullptr){}
   //====Destructer
   ~Stack(){
      Node *curr = head;
      while(curr != nullptr){
         Node *next = curr->nextNode;
         delete curr;
         curr = next;
      }
      head = tail = nullptr;
   }
   //=======Push To Satck at top(tail)
   void push(int val){
      Node *newNode = new Node(val);
      if(head == nullptr){
         head = tail = newNode; 
      }else{
         tail->nextNode = newNode;
         tail = newNode;
      }
   }
   //======POP function to remove and return most recent digit
   int pop(){
      if(head == nullptr){throw runtime_error("Stack is Empty can't pop");}
      else if(head == tail){
         int val = head->get();
         delete head;
         head = tail = nullptr;
         return val;
      }
      else{
         Node *curr = head ;
         while(curr->nextNode != nullptr && curr->nextNode->nextNode != nullptr){
            curr = curr->nextNode;
         }
         int val = tail->get();
         delete tail;
         tail = curr;
         tail->nextNode = nullptr;
         return val;
      }
   }
   //======Return top integer without removing it
   int top(){
      if (isEmpty()) {
      throw runtime_error("Stack is empty");
   }
   return tail->get();
   }
   //======Check if Stack is Empty
   bool isEmpty(){return head == nullptr;}
};

class Node{
public:
   int data;
   Node *nextNode;

   Node(int val) : data(val), nextNode(nullptr){}
/*========Getter and Setter for Class Node========*/
   int get(){return data;}
   Node *getNext(){return nextNode;};
   void setNext(Node *n){ nextNode = n;}
};

#include <iostream>
using namespace std;


#include "StackList.cpp"
/*=========Node Calss Defination=============*/

/*===========Class for Processing infix, postfix==========*/
class EvaPostfix : public  Stack{
public:
   int postfixGetResutl(const string expression){
      Stack stack;

      for(int i = 0; expression[i] != '\0'; i++){
         char ch = expression[i];

         if(ch == ' ') continue;

         if(ch >= '0' && ch <= '9'){
            stack.push(ch - '0');
         }else {
            int op2 = stack.top(); stack.pop();
            int op1 = stack.top(); stack.pop();
         
             int result = applyOperator(op1 ,op2, ch);
            stack.push(result);
         }
      }
      return stack.top();
   }
private:
   int applyOperator(int op1, int op2, char op){
      switch(op){
         case '+': return op1 + op2;
         case '-': return op1 - op2; 
         case '*': return op1 * op2;
         case '/': return op1 / op2;
         case '^': return op1 ^ op2;
         default : return 0;
      }
   }
};


// ========== POSTFIX EVALUATION USING THE STACK ==========
int evaluatePostfix(const char* expr) {
    Stack st;
    
    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        
        if (ch == ' ') continue;  // Skip spaces
        
        // If digit (0-9)
        if (ch >= '0' && ch <= '9') {
            st.push(ch - '0');
        }
        // If operator
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            int b = st.pop();
            int a = st.pop();
            int result;
            
            switch(ch) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/': result = a / b; break;
                default: result = 0;
            }
            st.push(result);
        }
    }
    
    return st.pop();
}



int prcd(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0; // For '('
}

string convertInfixToPostfix(string infix) {
    Stack s; // Custom template stack
    string postfix = "";

    for (int i = 0; i < infix.length(); i++) {
        char c = infix[i];

        // 1. If Operand, add to string
        if (isalnum(c)) {
            postfix += c;
        }
        // 2. If Opening Parenthesis, push it
        else if (c == '(') {
            s.push(c);
        }
        // 3. If Closing Parenthesis, pop until '('
        else if (c == ')') {
            while (!s.isEmpty() && s.top() != '(') {
                postfix += s.pop();
            }
            s.pop(); // Discard the '('
        }
        // 4. If Operator
        else {
            while (!s.isEmpty() && s.top() != '(' && prcd(s.top()) >= prcd(c)) {
                postfix += s.pop();
            }
            s.push(c);
        }
    }

    // 5. Pop remaining operators
    while (!s.isEmpty()) {
        postfix += s.pop();
    }

    return postfix;

}

int main(){
   EvaPostfix Eva;


   string expr1 = "432-*";
   cout<<"Result is :"<<Eva.postfixGetResutl(expr1)<<endl;

   string expr2 = "43*2-";
   cout<<"Result is :"<<Eva.postfixGetResutl(expr2)<<endl;
}
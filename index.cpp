#include <iostream>
#include <cmath>
using namespace std;

#define MAX 100

class Stack {
private:
    int arr[MAX];
    int top;

public:
    Stack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == MAX - 1;
    }

    void push(int value) {
        if (isFull()) {
            cout << "Stack Overflow! Cannot push.\n";
            return;
        }
        arr[++top] = value;
        cout << "Pushed " << value << " onto stack.\n";
    }

    int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow! Cannot pop.\n";
            return -1;
        }
        return arr[top--];
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return -1;
        }
        return arr[top];
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        cout << "Stack elements: ";
        for (int i = top; i >= 0; i--) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

int evaluatePostfix(string exp) {
    Stack s;

    for (int i = 0; i < exp.length(); i++) {
        char ch = exp[i];

        if (isdigit(ch)) {
            s.push(ch - '0');
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^') {
            int b = s.pop();
            int a = s.pop();

            switch (ch) {
                case '+': s.push(a + b); break;
                case '-': s.push(a - b); break;
                case '*': s.push(a * b); break;
                case '/': s.push(a / b); break;
                case '^': s.push(pow(a, b)); break;
            }
        }
    }
    return s.pop();
}

int main() {
    Stack stack;
    int choice, value;
    string expression;

    do {
        cout << "\n--- Stack Evaluator Menu ---\n";
        cout << "1. Push\n";
        cout << "2. Pop\n";
        cout << "3. Peek\n";
        cout << "4. Display Stack\n";
        cout << "5. Evaluate Postfix Expression\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                stack.push(value);
                break;

            case 2:
                value = stack.pop();
                if (value != -1)
                    cout << "Popped element: " << value << endl;
                break;

            case 3:
                value = stack.peek();
                if (value != -1)
                    cout << "Top element: " << value << endl;
                break;

            case 4:
                stack.display();
                break;

            case 5:
                cout << "Enter postfix expression (no spaces, e.g. 23*54*+9-): ";
                cin >> expression;
                cout << "Result: " << evaluatePostfix(expression) << endl;
                break;

            case 6:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}

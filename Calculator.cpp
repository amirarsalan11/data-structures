#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
#include "Stack.h"

using namespace std;


// Operator precedence

int precedence(char op) {

    if (op == '+' || op == '-')
        return 1;

    if (op == '*' || op == '/')
        return 2;

    if (op == '~' || op == '#')
        return 3;

    if (op == '^')
        return 4;

    return 0;
}


// Check operator

bool isOperator(char ch) {

    return ch == '+' || ch == '-' ||
           ch == '*' || ch == '/' ||
           ch == '^';
}


// Perform calculation

void calculate(stack<double>& s1,
               stack<char>& s2) {

    if (s2.empty()) {
        throw "Missing operator";
    }

    char op = s2.top();
    s2.pop();

    // Unary minus and unary plus

    if (op == '~' || op == '#') {

        if (s1.empty())
            throw "Missing operand";

        double value = s1.top();
        s1.pop();

        if (op == '~')
            s1.push(-value);
        else
            s1.push(value);

        return;
    }

    if (s1.size() < 2) {
        throw "Missing operands";
    }

    double b = s1.top();
    s1.pop();

    double a = s1.top();
    s1.pop();

    double result;

    switch (op) {

        case '+':
            result = a + b;
            break;

        case '-':
            result = a - b;
            break;

        case '*':
            result = a * b;
            break;

        case '/':

            if (b == 0)
                throw "Division by zero";

            result = a / b;
            break;

        case '^':
            result = pow(a, b);
            break;

        default:
            throw "Invalid operator";
    }

    if (!isfinite(result)) {
        throw "Invalid mathematical result";
    }

    s1.push(result);
}


// Evaluate expression

double evaluate(string expression) {

    stack<double> s1;
    stack<char> s2;

    bool expectOperand = true;

    for (int i = 0; i < expression.size(); i++) {

        char ch = expression[i];

        // Ignore spaces

        if (isspace(static_cast<unsigned char>(ch))) {
            continue;
        }


        // Detect numbers

        if (isdigit(static_cast<unsigned char>(ch))
            || ch == '.') {

            if (!expectOperand)
                throw "Missing operator";

            string number = "";

            int dotCount = 0;
            int digitCount = 0;

            while (i < expression.size() &&
                  (isdigit(static_cast<unsigned char>(
                      expression[i]))
                   || expression[i] == '.')) {

                if (expression[i] == '.') {

                    dotCount++;

                    if (dotCount > 1)
                        throw "Invalid number";
                }
                else {
                    digitCount++;
                }

                number += expression[i];
                i++;
            }

            if (digitCount == 0)
                throw "Invalid number";

            s1.push(stod(number));

            i--;

            expectOperand = false;
        }


        // Opening parenthesis

        else if (ch == '(') {

            if (!expectOperand)
                throw "Missing operator";

            s2.push(ch);

            expectOperand = true;
        }


        // Closing parenthesis

        else if (ch == ')') {

            if (expectOperand)
                throw "Invalid expression";

            while (!s2.empty() &&
                   s2.top() != '(') {

                calculate(s1, s2);
            }

            if (s2.empty()) {
                throw "Invalid parentheses";
            }

            s2.pop();

            expectOperand = false;
        }


        // Detect operators

        else if (isOperator(ch)) {

            // Unary operators

            if (expectOperand) {

                if (ch == '-') {
                    s2.push('~');
                    continue;
                }

                if (ch == '+') {
                    s2.push('#');
                    continue;
                }

                throw "Invalid operator";
            }


            // Compare precedence

            while (!s2.empty() &&
                   s2.top() != '(' &&
                  (precedence(s2.top()) > precedence(ch) ||

                  (precedence(s2.top()) == precedence(ch)
                   && ch != '^'))) {

                calculate(s1, s2);
            }

            s2.push(ch);

            expectOperand = true;
        }


        else {
            throw "Invalid character";
        }
    }


    // Validate expression

    if (expectOperand) {
        throw "Incomplete expression";
    }


    // Calculate remaining operators

    while (!s2.empty()) {

        if (s2.top() == '(') {
            throw "Invalid parentheses";
        }

        calculate(s1, s2);
    }


    if (s1.size() != 1) {
        throw "Invalid expression";
    }

    return s1.top();
}


// Main function

int main() {

    string expression;

    cout << "Enter expression: ";

    getline(cin, expression);

    try {

        double result = evaluate(expression);

        cout << "Result: " << result << endl;
    }

    catch (const char* message) {

        cout << "Error: " << message << endl;
    }

    catch (const exception& e) {

        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
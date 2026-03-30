#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
using namespace std;

bool isOperator(const string &s) {
    return s == "+" || s == "-" || s == "*" || s == "/" || s == "^";
}

int precedence(const string &op) {
    if (op == "^") return 3;
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

bool isRightAssociative(const string &op) {
    return op == "^";
}

bool isNumber(const string &s) {
    if (s.empty()) return false;
    bool dotSeen = false;
    int digitCount = 0;

    for (char ch : s) {
        if (isdigit(ch)) {
            digitCount++;
        } else if (ch == '.') {
            if (dotSeen) return false;
            dotSeen = true;
        } else {
            return false;
        }
    }
    return digitCount > 0;
}

vector<string> tokenize(const string &expr) {
    vector<string> tokens;
    for (int i = 0; i < (int)expr.size(); ) {
        if (isspace(expr[i])) {
            i++;
        } else if (isdigit(expr[i]) || expr[i] == '.') {
            string num;
            while (i < (int)expr.size() && (isdigit(expr[i]) || expr[i] == '.')) {
                num += expr[i];
                i++;
            }
            if (!isNumber(num)) return {};
            tokens.push_back(num);
        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' ||
                   expr[i] == '/' || expr[i] == '^' || expr[i] == '(' || expr[i] == ')') {
            tokens.push_back(string(1, expr[i]));
            i++;
        } else {
            return {};
        }
    }
    return tokens;
}

vector<string> infixToPostfix(const vector<string> &tokens, bool &ok) {
    vector<string> output;
    stack<string> ops;
    ok = true;

    for (int i = 0; i < (int)tokens.size(); i++) {
        string token = tokens[i];

        if (isNumber(token)) {
            output.push_back(token);
        } else if (token == "(") {
            ops.push(token);
        } else if (token == ")") {
            bool found = false;
            while (!ops.empty()) {
                if (ops.top() == "(") {
                    found = true;
                    ops.pop();
                    break;
                }
                output.push_back(ops.top());
                ops.pop();
            }
            if (!found) {
                ok = false;
                return {};
            }
        } else if (isOperator(token)) {
            while (!ops.empty() && isOperator(ops.top())) {
                if ((!isRightAssociative(token) && precedence(ops.top()) >= precedence(token)) ||
                    (isRightAssociative(token) && precedence(ops.top()) > precedence(token))) {
                    output.push_back(ops.top());
                    ops.pop();
                } else {
                    break;
                }
            }
            ops.push(token);
        } else {
            ok = false;
            return {};
        }
    }

    while (!ops.empty()) {
        if (ops.top() == "(" || ops.top() == ")") {
            ok = false;
            return {};
        }
        output.push_back(ops.top());
        ops.pop();
    }

    return output;
}

double applyOp(double a, double b, const string &op, bool &ok) {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;
    if (op == "/") {
        if (b == 0) {
            ok = false;
            return 0;
        }
        return a / b;
    }
    if (op == "^") return pow(a, b);
    ok = false;
    return 0;
}

bool evaluatePostfix(const vector<string> &postfix, double &result) {
    stack<double> st;
    bool ok = true;

    for (string token : postfix) {
        if (isNumber(token)) {
            st.push(stod(token));
        } else if (isOperator(token)) {
            if (st.size() < 2) return false;
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();

            double val = applyOp(a, b, token, ok);
            if (!ok) return false;

            st.push(val);
        } else {
            return false;
        }
    }

    if (st.size() != 1) return false;
    result = st.top();
    return true;
}

int main() {
    string expr;
    cout << "Enter arithmetic expression: ";
    getline(cin, expr);

    vector<string> tokens = tokenize(expr);
    if (tokens.empty()) {
        cout << "Invalid expression" << endl;
        return 0;
    }

    bool ok;
    vector<string> postfix = infixToPostfix(tokens, ok);
    if (!ok || postfix.empty()) {
        cout << "Invalid expression" << endl;
        return 0;
    }

    double result;
    if (!evaluatePostfix(postfix, result)) {
        cout << "Invalid expression" << endl;
        return 0;
    }

    if (result == (long long)result)
        cout << "Result = " << (long long)result << endl;
    else
        cout << "Result = " << result << endl;

    return 0;
}
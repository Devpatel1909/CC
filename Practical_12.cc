#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <cctype>
#include <sstream>
#include <iomanip>
using namespace std;

struct Node {
    string value;
    bool isConstant;
    double constantValue;
};

bool isOperator(const string &s) {
    return s == "+" || s == "-" || s == "*" || s == "/";
}

int precedence(const string &op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    return 0;
}

bool isNumber(const string &s) {
    if (s.empty()) return false;

    int start = 0;
    bool hasDigit = false;
    bool dotSeen = false;

    if (s[0] == '-') {
        if (s.size() == 1) return false;
        start = 1;
    }

    for (int i = start; i < (int)s.size(); i++) {
        if (isdigit(s[i])) {
            hasDigit = true;
        } else if (s[i] == '.') {
            if (dotSeen) return false;
            dotSeen = true;
        } else {
            return false;
        }
    }

    return hasDigit;
}

vector<string> tokenize(const string &expr) {
    vector<string> tokens;
    for (int i = 0; i < (int)expr.size();) {
        if (isspace(expr[i])) {
            i++;
        } else if (isdigit(expr[i]) || expr[i] == '.') {
            string num;
            while (i < (int)expr.size() && (isdigit(expr[i]) || expr[i] == '.')) {
                num += expr[i];
                i++;
            }
            tokens.push_back(num);
        } else if (isalpha(expr[i])) {
            string var;
            while (i < (int)expr.size() && (isalnum(expr[i]) || expr[i] == '_')) {
                var += expr[i];
                i++;
            }
            tokens.push_back(var);
        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/' || expr[i] == '(' || expr[i] == ')') {
            tokens.push_back(string(1, expr[i]));
            i++;
        } else {
            cout << "Invalid character in expression: " << expr[i] << endl;
            exit(0);
        }
    }
    return tokens;
}

vector<string> infixToPostfix(const vector<string> &tokens) {
    vector<string> output;
    stack<string> ops;

    for (string token : tokens) {
        if (isNumber(token) || isalpha(token[0])) {
            output.push_back(token);
        } else if (token == "(") {
            ops.push(token);
        } else if (token == ")") {
            while (!ops.empty() && ops.top() != "(") {
                output.push_back(ops.top());
                ops.pop();
            }
            if (!ops.empty()) ops.pop();
        } else if (isOperator(token)) {
            while (!ops.empty() && ops.top() != "(" && precedence(ops.top()) >= precedence(token)) {
                output.push_back(ops.top());
                ops.pop();
            }
            ops.push(token);
        }
    }

    while (!ops.empty()) {
        output.push_back(ops.top());
        ops.pop();
    }

    return output;
}

string formatNumber(double x) {
    ostringstream out;
    if (x == (long long)x)
        out << (long long)x;
    else
        out << fixed << setprecision(2) << x;
    return out.str();
}

Node evaluatePostfix(const vector<string> &postfix) {
    stack<Node> st;

    for (string token : postfix) {
        if (isNumber(token)) {
            st.push({token, true, stod(token)});
        } else if (isalpha(token[0])) {
            st.push({token, false, 0});
        } else if (isOperator(token)) {
            if (st.size() < 2) {
                cout << "Invalid expression" << endl;
                exit(0);
            }

            Node b = st.top(); st.pop();
            Node a = st.top(); st.pop();

            if (a.isConstant && b.isConstant) {
                double result = 0;
                if (token == "+") result = a.constantValue + b.constantValue;
                else if (token == "-") result = a.constantValue - b.constantValue;
                else if (token == "*") result = a.constantValue * b.constantValue;
                else if (token == "/") result = a.constantValue / b.constantValue;

                st.push({formatNumber(result), true, result});
            } else {
                string expr = a.value + " " + token + " " + b.value;
                st.push({expr, false, 0});
            }
        }
    }

    if (st.empty()) {
        cout << "Invalid expression" << endl;
        exit(0);
    }

    return st.top();
}

int main() {
    string expr;
    cout << "Enter arithmetic expression: ";
    getline(cin, expr);

    vector<string> tokens = tokenize(expr);
    vector<string> postfix = infixToPostfix(tokens);
    Node result = evaluatePostfix(postfix);

    cout << "Optimized expression: " << result.value << endl;

    return 0;
}
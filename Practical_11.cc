#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

struct Quad {
    string op, arg1, arg2, result;
};

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

vector<string> tokenize(const string& s) {
    vector<string> tokens;
    for (int i = 0; i < (int)s.size();) {
        if (isspace(s[i])) {
            i++;
        } else if (isdigit(s[i]) || s[i] == '.') {
            string num;
            while (i < (int)s.size() && (isdigit(s[i]) || s[i] == '.')) {
                num += s[i];
                i++;
            }
            tokens.push_back(num);
        } else if (s[i] == '(' || s[i] == ')' || isOperator(s[i])) {
            tokens.push_back(string(1, s[i]));
            i++;
        } else {
            cout << "Invalid expression\n";
            exit(0);
        }
    }
    return tokens;
}

vector<string> infixToPostfix(const vector<string>& tokens) {
    vector<string> postfix;
    stack<string> st;

    for (auto token : tokens) {
        if (isdigit(token[0]) || (token.size() > 1 && (isdigit(token[1]) || token[0] == '.')) || token[0] == '.') {
            postfix.push_back(token);
        } else if (token == "(") {
            st.push(token);
        } else if (token == ")") {
            while (!st.empty() && st.top() != "(") {
                postfix.push_back(st.top());
                st.pop();
            }
            if (st.empty()) {
                cout << "Invalid expression\n";
                exit(0);
            }
            st.pop();
        } else {
            while (!st.empty() && st.top() != "(" &&
                   precedence(st.top()[0]) >= precedence(token[0])) {
                postfix.push_back(st.top());
                st.pop();
            }
            st.push(token);
        }
    }

    while (!st.empty()) {
        if (st.top() == "(") {
            cout << "Invalid expression\n";
            exit(0);
        }
        postfix.push_back(st.top());
        st.pop();
    }

    return postfix;
}

vector<Quad> generateQuadruples(const vector<string>& postfix) {
    vector<Quad> quads;
    stack<string> st;
    int tempCount = 1;

    for (auto token : postfix) {
        if (!token.empty() && (isdigit(token[0]) || token[0] == '.')) {
            st.push(token);
        } else {
            if (st.size() < 2) {
                cout << "Invalid expression\n";
                exit(0);
            }
            string op2 = st.top(); st.pop();
            string op1 = st.top(); st.pop();

            string temp = "t" + to_string(tempCount++);
            quads.push_back({token, op1, op2, temp});
            st.push(temp);
        }
    }

    if (st.size() != 1) {
        cout << "Invalid expression\n";
        exit(0);
    }

    return quads;
}

int main() {
    string expr;
    cout << "Enter arithmetic expression: ";
    getline(cin, expr);

    vector<string> tokens = tokenize(expr);
    vector<string> postfix = infixToPostfix(tokens);
    vector<Quad> quads = generateQuadruples(postfix);

    cout << "\nQuadruple Table\n";
    cout << "Operator\tOperand1\tOperand2\tResult\n";
    for (auto q : quads) {
        cout << q.op << "\t\t" << q.arg1 << "\t\t" << q.arg2 << "\t\t" << q.result << "\n";
    }

    return 0;
}
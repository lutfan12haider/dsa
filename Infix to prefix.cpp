#include<iostream>
#include<stack>
#include<algorithm>
using namespace std;

int precedence(char c) {
    if(c == '^') return 3;
    if(c == '*' || c == '/') return 2;
    if(c == '+' || c == '-') return 1;
    return 0;
}

string infixToPostfix(string s) {
    stack<char> st;
    string result = "";

    int i;
    for(i = 0; i < s.length(); i++) {
        char c = s[i];

        if(isalnum(c)) {
            result += c;
        }
        else if(c == '(') {
            st.push(c);
        }
        else if(c == ')') {
            while(!st.empty() && st.top() != '(') {
                result += st.top();
                st.pop();
            }
            st.pop();
        }
        else {
            while(!st.empty() && precedence(st.top()) > precedence(c)) {
                result += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while(!st.empty()) {
        result += st.top();
        st.pop();
    }

    return result;
}

string infixToPrefix(string s) {
    reverse(s.begin(), s.end());

    for(int i = 0; i < s.length(); i++) {
        if(s[i] == '(')
            s[i] = ')';
        else if(s[i] == ')')
            s[i] = '(';
    }

    string postfix = infixToPostfix(s);

    reverse(postfix.begin(), postfix.end());

    return postfix;
}

int main() {
    string exp = "a+b*(c-d)";

    cout << infixToPrefix(exp);

    return 0;
}

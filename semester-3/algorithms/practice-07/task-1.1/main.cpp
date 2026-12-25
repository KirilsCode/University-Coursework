// #include <iostream>
// #include <stack>
// #include <string>
// using namespace std;
//
// bool checkBrackets(const string& stroka) {
//     stack<char> st;
//
//     for (int i = 0; i < stroka.size(); i++) {
//         char c = stroka[i];
//
//         if (c == '(' || c == '[' || c == '{' || c == '<') {
//             st.push(c);
//         }
//         else if (c == ')' || c == ']' || c == '}' || c == '>') {
//
//             if (st.empty()) {
//                 return false;
//             }
//
//             char last_stack_item = st.top();
//             st.pop();
//
//
//             if (c == ')' && last_stack_item != '(') return false;
//             if (c == ']' && last_stack_item != '[') return false;
//             if (c == '}' && last_stack_item != '{') return false;
//             if (c == '>' && last_stack_item != '<') return false;
//         }
//
//     }
//
//     return st.empty();
// }
//
// int main() {
//     string stroka;
//     cout << "Введіть речення: ";
//     getline(cin, stroka);
//
//     if (checkBrackets(stroka))
//         cout << "Дужки розставлені правильно\n";
//     else
//         cout << "Помилка в дужках\n";
//
//     return 0;
// }


#include <iostream>
#include <string>
using namespace std;

bool checkBrackets(const string& stroka) {
    const int MAX_SIZE = 1000;
    char st[MAX_SIZE];
    int top = -1;

    for (int i = 0; i < stroka.size(); i++) {
        char c = stroka[i];


        if (c == '(' || c == '[' || c == '{' || c == '<') {
            top++;
            st[top] = c;
        }


        else if (c == ')' || c == ']' || c == '}' || c == '>') {


            if (top == -1) {
                return false;
            }

            char last_stack_item = st[top];
            top--;


            if (c == ')' && last_stack_item != '(') return false;
            if (c == ']' && last_stack_item != '[') return false;
            if (c == '}' && last_stack_item != '{') return false;
            if (c == '>' && last_stack_item != '<') return false;
        }
    }


    return top == -1;
}

int main() {
    string stroka;
    cout << "Введіть речення: ";
    getline(cin, stroka);

    if (checkBrackets(stroka))
        cout << "Дужки розставлені правильно\n";
    else
        cout << "Помилка в дужках\n";

    return 0;
}
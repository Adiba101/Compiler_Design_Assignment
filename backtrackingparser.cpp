
#include <iostream>
#include <string>
using namespace std;

string s;
int i = 0;

bool S() {
    int save = i;

    cout << "\nStack\tInput\tAction\n";
    cout << "S\t" << s.substr(i) << "\tTry S -> ab\n";

    if (i < s.length() && s[i] == 'a') {
        i++;
        cout << "a\t" << s.substr(i) << "\tMatch a\n";

        if (i < s.length() && s[i] == 'b') {
            i++;
            cout << "ab\t" << s.substr(i) << "\tMatch b\n";
            return true;
        }
    }

    i = save;
    cout << "S\t" << s.substr(i) << "\tBacktrack, try S -> ac\n";

    if (i < s.length() && s[i] == 'a') {
        i++;
        cout << "a\t" << s.substr(i) << "\tMatch a\n";

        if (i < s.length() && s[i] == 'c') {
            i++;
            cout << "ac\t" << s.substr(i) << "\tMatch c\n";
            return true;
        }
    }

    i = save;
    return false;
}

int main() {
    cout << "Enter string: ";
    cin >> s;

    if (S() && i == s.length())
        cout << "\nString Accepted";
    else
        cout << "\nString Rejected";

    return 0;
}

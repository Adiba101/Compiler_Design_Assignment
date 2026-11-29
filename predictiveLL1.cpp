
#include <iostream>
#include <string>
using namespace std;

string s;
int i = 0;

bool T() {
    if (s.substr(i, 2) == "id") {
        i += 2;
        return true;
    }
    return false;
}

bool Eprime() {
    if (i < s.length() && s[i] == '+') {
        i++;

        if (!T())
            return false;

        return Eprime();
    }

    return true;  // epsilon
}

bool E() {
    if (!T())
        return false;

    return Eprime();
}

int main() {
    cout << "Enter expression (use id): ";
    cin >> s;

    if (E() && i == s.length())
        cout << "String Accepted";
    else
        cout << "String Rejected";

    return 0;
}



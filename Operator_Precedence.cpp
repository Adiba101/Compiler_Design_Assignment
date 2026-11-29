
#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    string s;
    cout << "Enter expression: ";
    cin >> s;

    vector<string> in, st = {"$"};

    for (int i = 0; i < s.size();) {
        if (s.substr(i, 2) == "id") {
            in.push_back("id");
            i += 2;
        }
        else {
            in.push_back(string(1, s[i++]));
        }
    }
    in.push_back("$");

    string sym[] = {"id", "+", "*", "$"};
    char p[4][4] = {
        {' ', '>', '>', '>'},
        {'<', '>', '<', '>'},
        {'<', '>', '>', '>'},
        {'<', '<', '<', '='}
    };

    int i = 0;
    cout << "\nStack\tInput\tAction\n";

    while (true) {
        int a = 0, b = 0;

        for (int j = st.size()-1; j >= 0; j--) {
            for (int k = 0; k < 4; k++)
                if (st[j] == sym[k]) a = k;
            if (st[j] != "E") break;
        }

        for (int k = 0; k < 4; k++)
            if (in[i] == sym[k]) b = k;

        for (string x : st) cout << x;
        cout << "\t";

        for (int j = i; j < in.size(); j++)
            cout << in[j];
        cout << "\t";

        if (p[a][b] == '<') {
            cout << "Shift\n";
            st.push_back(in[i++]);
        }
        else if (p[a][b] == '>') {
            if (st.back() == "id") {
                st.back() = "E";
            }
            else if (st.size() >= 4 &&
                     st[st.size()-3] == "E" &&
                     (st[st.size()-2] == "+" ||
                      st[st.size()-2] == "*") &&
                     st.back() == "E") {
                st.pop_back();
                st.pop_back();
                st.back() = "E";
            }
            else {
                cout << "Rejected";
                return 0;
            }
            cout << "Reduce\n";
        }
        else if (p[a][b] == '=' && st.size() == 2 &&
                 st[1] == "E" && in[i] == "$") {
            cout << "Accept\nString Accepted";
            return 0;
        }
        else {
            cout << "Rejected\nString Rejected";
            return 0;
        }
    }
}

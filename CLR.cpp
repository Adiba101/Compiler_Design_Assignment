#include <bits/stdc++.h>
using namespace std;
struct Item {
    int p, dot;
    char la;
    bool operator<(const Item &x) const {
        if (p != x.p) return p < x.p;
        if (dot != x.dot) return dot < x.dot;
        return la < x.la;
    }
};
string lhs[] = {"S'", "S", "C", "C"};
string rhs[] = {"S", "CC", "cC", "d"};
vector<Item> states[20];
map<string, int> ids;
set<char> first(char c) {
    if (c == 'C') return {'c', 'd'};
    if (c == 'S') return {'c', 'd'};
    return {c};
}
set<Item> closure(set<Item> I) {
    bool change = true;
    while (change) {
        change = false;
        set<Item> temp = I;
        for (auto x : temp) {
            string r = rhs[x.p];
            if (x.dot < r.size() && r[x.dot] == 'C') {
                set<char> f;
                if (x.dot + 1 < r.size())
                    f = first(r[x.dot + 1]);
                else
                    f.insert(x.la);
                for (int p = 2; p <= 3; p++)
                    for (char a : f) {
                        Item y = {p, 0, a};
                        if (I.insert(y).second)
                            change = true;
                    }
            }
        }
    }
    return I;
}
int goTo(int s, char ch) {
    set<Item> I;
    for (auto x : states[s]) {
        string r = rhs[x.p];
        if (x.dot < r.size() && r[x.dot] == ch)
            I.insert({x.p, x.dot + 1, x.la});
    }
    if (I.empty()) return -1;
    I = closure(I);
    string key;
    for (auto x : I)
        key += to_string(x.p) + to_string(x.dot) + x.la;
    if (ids.count(key)) return ids[key];
    int n = ids.size();
    ids[key] = n;
    states[n] = vector<Item>(I.begin(), I.end());
    return n;
}
int main() 
{
    set<Item> I = closure({{0, 0, '$'}});
    states[0] = vector<Item>(I.begin(), I.end());
    ids["000$"] = 0;
    for (int i = 0; i < ids.size(); i++)
        for (char c : string("SCcd"))
            goTo(i, c);
    string action[20][3], gt[20][2];
    char terminals[] = {'c', 'd', '$'};
    char nonterminals[] = {'S', 'C'};
    for (int i = 0; i < ids.size(); i++) {
        for (auto x : states[i]) {
            string r = rhs[x.p];
            if (x.dot < r.size()) {
                char ch = r[x.dot];
                int j = goTo(i, ch);
                if (ch == 'c' || ch == 'd') {
                    int col = ch == 'c' ? 0 : 1;
                    action[i][col] = "s" + to_string(j);
                }
            }
            else if (x.p == 0 && x.la == '$')
                action[i][2] = "acc";
            else {
                int col = x.la == 'c' ? 0 : x.la == 'd' ? 1 : 2;
                action[i][col] = "r" + to_string(x.p);
            }
        }
        for (int j = 0; j < 2; j++) {
            int n = goTo(i, nonterminals[j]);
            if (n != -1) gt[i][j] = to_string(n);
        }
    }
    cout << "\nCLR(1) PARSING TABLE\n\n";
    cout << setw(8) << "State"
         << setw(8) << "c" << setw(8) << "d"
         << setw(8) << "$" << setw(8) << "S"
         << setw(8) << "C" << endl;
    for (int i = 0; i < ids.size(); i++) {
        cout << setw(8) << i;
        for (int j = 0; j < 3; j++)
            cout << setw(8) << action[i][j];
        for (int j = 0; j < 2; j++)
            cout << setw(8) << gt[i][j];
        cout << endl;
    }
    return 0;
}

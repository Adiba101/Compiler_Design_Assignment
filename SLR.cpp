#include <bits/stdc++.h>
using namespace std;
string lhs[] = {"S'", "S", "A"};
string rhs[] = {"S", "Aa", "b"};
struct Item {
    int p, dot;
    bool operator<(const Item &x) const {
        return p != x.p ? p < x.p : dot < x.dot;
    }
};
set<Item> closure(set<Item> I) {
    bool change = true;

    while (change) {
        change = false;

        for (auto x : I) {
            string r = rhs[x.p];

            if (x.dot < r.size() && r[x.dot] == 'A') {
                if (I.insert({2, 0}).second)
                    change = true;
            }
        }
    }
    return I;
}

int main() {
    vector<set<Item>> states;
    map<set<Item>, int> id;
    map<pair<int,char>, int> trans;

    states.push_back(closure({{0,0}}));
    id[states[0]] = 0;

    for (int i = 0; i < states.size(); i++) {
        for (char ch : string("SAb")) {
            set<Item> I;

            for (auto x : states[i]) {
                string r = rhs[x.p];

                if (x.dot < r.size() && r[x.dot] == ch)
                    I.insert({x.p, x.dot + 1});
            }

            if (!I.empty()) {
                I = closure(I);

                if (!id.count(I)) {
                    id[I] = states.size();
                    states.push_back(I);
                }

                trans[{i,ch}] = id[I];
            }
        }
    }

    string act[10][3], go[10][2];

    for (int i = 0; i < states.size(); i++) {
        for (auto x : states[i]) {
            string r = rhs[x.p];

            if (x.dot < r.size()) {
                char ch = r[x.dot];
                if (ch == 'a' || ch == 'b') {
                    int col = ch == 'a' ? 0 : 1;
                    act[i][col] = "s" + to_string(trans[{i,ch}]);
                }
            }
            else if (x.p == 0)
                act[i][2] = "acc";
            else if (x.p == 1)
                act[i][2] = "r1";
            else
                act[i][0] = "r2";  // FOLLOW(A) = {a}
        }
        if (trans.count({i,'S'}))
            go[i][0] = to_string(trans[{i,'S'}]);
        if (trans.count({i,'A'}))
            go[i][1] = to_string(trans[{i,'A'}]);
    }
    cout << "\nSLR PARSING TABLE\n\n";
    cout << setw(8) << "State"
         << setw(8) << "a" << setw(8) << "b"
         << setw(8) << "$" << setw(8) << "S"
         << setw(8) << "A" << endl;
    for (int i = 0; i < states.size(); i++) {
        cout << setw(8) << i;
        for (int j = 0; j < 3; j++)
            cout << setw(8) << act[i][j];

        for (int j = 0; j < 2; j++)
            cout << setw(8) << go[i][j];

        cout << endl;
    }
    return 0;
}

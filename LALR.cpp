
#include <bits/stdc++.h>
using namespace std;

string lhs[] = {"S'", "S", "A", "A"};
string rhs[] = {"S", "AA", "aA", "b"};

struct Item {
    int p, dot;
    char la;

    bool operator<(const Item &x) const {
        if (p != x.p) return p < x.p;
        if (dot != x.dot) return dot < x.dot;
        return la < x.la;
    }
};

set<Item> closure(set<Item> I) {
    bool change = true;

    while (change) {
        change = false;
        set<Item> temp = I;

        for (auto x : temp) {
            string r = rhs[x.p];

            if (x.dot < r.size() && r[x.dot] == 'A') {
                set<char> f;

                if (x.dot + 1 < r.size()) {
                    char ch = r[x.dot + 1];

                    if (ch == 'A')
                        f = {'a', 'b'};
                    else
                        f.insert(ch);
                }
                else
                    f.insert(x.la);

                for (int p = 2; p <= 3; p++)
                    for (char a : f)
                        if (I.insert({p, 0, a}).second)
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

    states.push_back(closure({{0,0,'$'}}));
    id[states[0]] = 0;

    for (int i = 0; i < states.size(); i++) {
        for (char ch : string("SAab")) {
            set<Item> I;

            for (auto x : states[i]) {
                string r = rhs[x.p];

                if (x.dot < r.size() && r[x.dot] == ch)
                    I.insert({x.p, x.dot + 1, x.la});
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
    vector<set<Item>> merged;
    map<set<pair<int,int>>, int> coreID;
    vector<int> oldToNew(states.size());

    for (int i = 0; i < states.size(); i++) {
        set<pair<int,int>> core;

        for (auto x : states[i])
            core.insert({x.p, x.dot});

        if (!coreID.count(core)) {
            coreID[core] = merged.size();
            merged.push_back({});
        }

        int n = coreID[core];
        oldToNew[i] = n;
        merged[n].insert(states[i].begin(), states[i].end());
    }

    string act[20][3], go[20][2];

    for (int i = 0; i < states.size(); i++) {
        for (auto x : states[i]) {
            string r = rhs[x.p];

            if (x.dot < r.size()) {
                char ch = r[x.dot];

                if (ch == 'a' || ch == 'b') {
                    int col = ch == 'a' ? 0 : 1;
                    int n = oldToNew[trans[{i,ch}]];
                    act[oldToNew[i]][col] = "s" + to_string(n);
                }
            }
            else if (x.p == 0)
                act[oldToNew[i]][2] = "acc";
            else {
                int col = x.la == 'a' ? 0 :
                          x.la == 'b' ? 1 : 2;

                act[oldToNew[i]][col] = "r" + to_string(x.p);
            }
        }

        for (char ch : string("SA")) {
            if (trans.count({i,ch})) {
                int col = ch == 'S' ? 0 : 1;
                go[oldToNew[i]][col] =
                    to_string(oldToNew[trans[{i,ch}]]);
            }
        }
    }

    cout << "\nLALR PARSING TABLE\n\n";
    cout << setw(8) << "State"
         << setw(8) << "a" << setw(8) << "b"
         << setw(8) << "$" << setw(8) << "S"
         << setw(8) << "A" << endl;

    for (int i = 0; i < merged.size(); i++) {
        cout << setw(8) << i;

        for (int j = 0; j < 3; j++)
            cout << setw(8) << act[i][j];
        for (int j = 0; j < 2; j++)
            cout << setw(8) << go[i][j];
        cout << endl;
    }
    return 0;
}

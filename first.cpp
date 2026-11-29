#include <bits/stdc++.h>
using namespace std;
#define N 5
#define P 8
char grammar[P][20] =
{
    "E=TE",
    "E=+TA",
    "A=E",
    "T=FB",
    "B=*FB",
    "B=E",
    "F=id",
    "F=(E)"
};
char nt[N] = {'E','A','T','B','F'};
string FIRST[N];
int getNT(char c)
{
    for(int i=0;i<N;i++)
        if(nt[i]==c) return i;
    return -1;
}
bool isNT(char c)
{
    return getNT(c)!=-1;
}
void add(string &s,string x)
{
    if(s.find(x)==string::npos)
        s += x+" ";
}
void first(char c)
{
    int n=getNT(c);
    for(int i=0;i<P;i++)
    {
        if(grammar[i][0]!=c) continue;
        if(grammar[i][2]=='i')
            add(FIRST[n],"id");
        else if(grammar[i][2]=='(')
            add(FIRST[n],"(");
        else if(grammar[i][2]=='+')
            add(FIRST[n],"+");
        else if(grammar[i][2]=='*')
            add(FIRST[n],"*");
        else
        {
            first(grammar[i][2]);
            int k=getNT(grammar[i][2]);
            stringstream ss(FIRST[k]);
            string x;
            while(ss>>x)
                add(FIRST[n],x);
        }
    }
}
int main()
{
    for(int i=0;i<N;i++)
        first(nt[i]);

    for(int i=0;i<N;i++)
        cout<<"FIRST("<<nt[i]<<") = { "
            <<FIRST[i]<<"}\n";
    return 0;
}
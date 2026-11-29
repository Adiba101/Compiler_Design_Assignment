#include <bits/stdc++.h>
using namespace std;
#define N 4
#define P 7
#define T 4

char grammar[P][20] = 
{
    "S=M", "S=O", "M=iMeM", "M=u","O=iT", 
    "T=MeO", "T=S"
};
char nt[N] = {'S','M','O','T'};
char t[T] = {'i','u','e','$'};
string FIRST[N], FOLLOW[N];
string table[N][T];
int getNT(char c) 
{
    for(int i=0;i<N;i++)
        if(nt[i]==c) return i;
    return -1;
}
bool isNT(char c) 
{
    return getNT(c) != -1;
}
void add(string &s, char c) 
{
    if(s.find(c)==string::npos)
        s += c;
}
void first(char c) 
{
    int x = getNT(c);
    for(int i=0;i<P;i++) 
    {
        if(grammar[i][0] != c) continue;
        char a = grammar[i][2];
        if(!isNT(a))
            add(FIRST[x],a);
        else 
        {
            first(a);
            int y = getNT(a);
            for(char z : FIRST[y])
                add(FIRST[x],z);
        }
    }
}
void follow() 
{

    add(FOLLOW[0],'$');       
    bool change = true;
    while(change) 
    {
        change = false;
        for(int p=0;p<P;p++) 
        {
            int A = getNT(grammar[p][0]);
            int len = strlen(grammar[p]);
            for(int i=2;i<len;i++) 
            {
                char B = grammar[p][i];
                if(!isNT(B)) continue;
                int b = getNT(B);
                if(i+1 < len) 
                {
                    char x = grammar[p][i+1];
                    if(!isNT(x)) 
                    {
                        int old = FOLLOW[b].size();
                        add(FOLLOW[b],x);
                        if(old != FOLLOW[b].size())
                            change=true;
                    }
                    else 
                    {
                        int y = getNT(x);
                        for(char z:FIRST[y]) 
                        {
                            int old=FOLLOW[b].size();
                            add(FOLLOW[b],z);
                            if(old != FOLLOW[b].size())
                                change=true;
                        }
                    }
                }
                else 
                {
                    for(char z:FOLLOW[A]) 
                    {
                        int old=FOLLOW[b].size();
                        add(FOLLOW[b],z);
                        if(old != FOLLOW[b].size())
                            change=true;
                    }
                }
            }
        }
    }
}
void makeTable() 
{
    for(int p=0;p<P;p++) 
    {
        int A=getNT(grammar[p][0]);
        char x=grammar[p][2];
        if(!isNT(x)) 
        {
            int k=string(t).find(x);
            table[A][k]=grammar[p];
        }
        else 
        {
            int X=getNT(x);
            for(char z:FIRST[X]) 
            {
                int k=string(t).find(z);
                table[A][k]=grammar[p];
            }
        }
    }
}
void printTable() 
{
    cout << "\nLL(1) PARSING TABLE\n\n";
    cout << setw(10) << " ";
    for(int j=0;j<T;j++)
        cout << setw(15) << t[j];
    cout << "\n";
    for(int i=0;i<N;i++) 
    {
        cout << setw(10) << nt[i];
        for(int j=0;j<T;j++)
            cout << setw(15) << table[i][j];

        cout << "\n";
    }
}

int main() 
{
    for(int i=0;i<N;i++)
        first(nt[i]);
    follow();
    makeTable();
    printTable();
    return 0;
}



#include <bits/stdc++.h>
using namespace std;
#define N 5
#define P 8
char grammar[P][20] =
{
    "E=TA","A=+TA","A=#","T=FB","B=*FB","B=#","F=id","F=(E)"
};
char nt[N] = {'E','A','T','B','F'};
string FOLLOW[N];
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
void add(string &s,char c)
{
    if(s.find(c)==string::npos)
        s += c;
}
void follow()
{
    add(FOLLOW[getNT('E')],'$');
    bool change=true;
    while(change)
    {
        change=false;
        for(int p=0;p<P;p++)
        {
            int A=getNT(grammar[p][0]);
            int len=strlen(grammar[p]);
            for(int i=2;i<len;i++)
            {
                char B=grammar[p][i];
                if(!isNT(B))
                    continue;
                int b=getNT(B);
                if(i==len-1)
                {
                    for(char c:FOLLOW[A])
                    {
                        int old=FOLLOW[b].size();
                        add(FOLLOW[b],c);
                        if(old!=FOLLOW[b].size())
                            change=true;
                    }
                }
                else
                {
                    char x=grammar[p][i+1];
                    if(!isNT(x))
                    {
                        int old=FOLLOW[b].size();
                        add(FOLLOW[b],x);
                        if(old!=FOLLOW[b].size())
                            change=true;
                    }
                    else if(x=='A')
                    {
                        int old=FOLLOW[b].size();
                        add(FOLLOW[b],'+');
                        if(old!=FOLLOW[b].size())
                            change=true;
                        for(char c:FOLLOW[A])
                        {
                            old=FOLLOW[b].size();
                            add(FOLLOW[b],c);
                            if(old!=FOLLOW[b].size())
                                change=true;
                        }
                    }
                    else if(x=='B')
                    {
                        int old=FOLLOW[b].size();
                        add(FOLLOW[b],'*');
                        if(old!=FOLLOW[b].size())
                            change=true;
                        for(char c:FOLLOW[A])
                        {
                            old=FOLLOW[b].size();
                            add(FOLLOW[b],c);
                            if(old!=FOLLOW[b].size())
                                change=true;
                        }
                    }
                }
            }
        }
    }
}

int main()
{
    follow();
    for(int i=0;i<N;i++)
    {
        cout<<"FOLLOW("<<nt[i]<<") = { ";
        for(char c:FOLLOW[i])
            cout<<c<<" ";
        cout<<"}\n";
    }
    return 0;
}
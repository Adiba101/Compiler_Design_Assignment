#include <iostream>
#include <string>
using namespace std;
string s;
int i = 0;
bool T() 
{
    cout << "T\t" << s.substr(i) << "\tT -> id\n";
    if (s.substr(i, 2) == "id") 
    {
        i += 2;
        cout << "id\t" << s.substr(i) << "\tMatch id\n";
        return true;
    }
    return false;
}
bool E() 
{
    cout << "E\t" << s.substr(i) << "\tE -> T\n";
    if (!T())
        return false;
    if (i < s.length() && s[i] == '+') 
    {
        cout << "E\t" << s.substr(i) << "\tE -> +E\n";
        i++;
        cout << "+\t" << s.substr(i) << "\tMatch +\n";
        return E();
    }
    return true;
}
int main() 
{
    cout << "Enter expression (use id): ";
    cin >> s;
    cout << "\nStack\tInput\tAction\n";
    if (E() && i == s.length())
        cout << "\nString Accepted";
    else
        cout << "\nString Rejected";
    return 0;
}




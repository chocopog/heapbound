#include <iostream>
#include <string>
using namespace std;

int main() {
    string s = "bad8";
    cout << s.size() << "\n";
    cout << s[2] - 'a' << "\n";
    cout << s[3] - '0' + 1 << "\n";
    string t;
    t += s[0];
    t += 'e';
    cout << t << "\n";
    return 0;
}

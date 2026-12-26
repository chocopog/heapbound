#include <iostream>
#include <string>
using namespace std;

int main() {
    string s = "sunflower";
    cout << s.substr(3, 2) << "\n";
    cout << s.substr(5) << "\n";
    cout << s.find("low") << "\n";
    cout << (s.find('z') == string::npos) << "\n";
    string n = "10";
    cout << n + "5" << " " << stoi(n) + 5 << "\n";
    return 0;
}

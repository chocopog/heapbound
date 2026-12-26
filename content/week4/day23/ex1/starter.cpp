#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

int main() {
    string s = "ababa";
    unordered_map<char, int> last;
    for (int i = 0; i < (int)s.size(); i++) {
        if (last.count(s[i])) cout << s[i] << i - last[s[i]] << " ";
        last[s[i]] = i;
    }
    cout << "\n" << last['a'] << last['b'] << "\n";
    return 0;
}

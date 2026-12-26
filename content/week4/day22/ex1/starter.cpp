#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

int main() {
    unordered_map<string, int> m;
    for (string w : {"fig", "plum", "fig"}) m[w]++;
    cout << m["fig"] << " " << m.size() << "\n";
    if (m["pear"] == 0) cout << m.size() << "\n";
    cout << m.count("kiwi") << " " << m.size() << "\n";
    return 0;
}

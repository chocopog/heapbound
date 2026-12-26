#include <string>
#include <vector>
using namespace std;

string commonStart(const vector<string>& words) {
    string start = words[0];
    for (const string& word : words) {
        while (word.substr(0, start.size()) != start) start.pop_back();
    }
    return start;
}

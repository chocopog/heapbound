#include <sstream>
#include <string>
using namespace std;

string longestWord(const string& text) {
    stringstream in(text);
    string word, best;
    while (in >> word) {
        if (word.size() > best.size()) best = word;
    }
    return best;
}

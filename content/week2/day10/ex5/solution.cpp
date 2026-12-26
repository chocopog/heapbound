#include <string>
using namespace std;

string shorten(const string& word) {
    if (word.size() <= 4) return word;
    return word.substr(0, 1) + to_string(word.size() - 2) + word.back();
}

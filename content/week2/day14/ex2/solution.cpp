#include <algorithm>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

string reverseWords(const string& text) {
    stringstream in(text);
    vector<string> words;
    string word;
    while (in >> word) words.push_back(word);
    reverse(words.begin(), words.end());
    string result;
    for (const string& w : words) {
        if (!result.empty()) result += ' ';
        result += w;
    }
    return result;
}

#include <string>
using namespace std;

string squeeze(const string& s) {
    string result;
    for (char c : s) {
        if (result.empty() || result.back() != c) result += c;
    }
    return result;
}

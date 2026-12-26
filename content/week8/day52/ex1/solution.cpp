#include <cctype>
#include <string>
using namespace std;

string tidy(string s) {
    string result;
    for (char c : s) {
        if (!result.empty() && result.back() != c && tolower(result.back()) == tolower(c)) {
            result.pop_back();
        } else {
            result.push_back(c);
        }
    }
    return result;
}

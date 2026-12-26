#include <string>
using namespace std;

string removeLetter(const string& s, char letter) {
    string result;
    for (char c : s) {
        if (c != letter) result += c;
    }
    return result;
}

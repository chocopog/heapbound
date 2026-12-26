#include <string>
using namespace std;

int countVowels(const string& s) {
    int count = 0;
    for (char c : s) {
        bool vowel = false;  // TODO: is c one of a, e, i, o, u?
        (void)c;             // delete this line
        if (vowel) count++;
    }
    return count;
}

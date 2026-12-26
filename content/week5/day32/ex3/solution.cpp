#include <algorithm>
#include <string>
using namespace std;

string zip(const string& a, const string& b) {
    string result;
    for (size_t i = 0; i < max(a.size(), b.size()); i++) {
        if (i < a.size()) result += a[i];
        if (i < b.size()) result += b[i];
    }
    return result;
}

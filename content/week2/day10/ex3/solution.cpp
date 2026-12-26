#include <string>
using namespace std;

string inner(const string& s) {
    return s.substr(1, s.size() - 2);
}

#include <string>
using namespace std;

bool contains(const string& text, const string& part) {
    if (text.find(part)) return true;
    return false;
}

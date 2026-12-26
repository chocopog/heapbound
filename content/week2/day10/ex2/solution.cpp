#include <string>
using namespace std;

bool contains(const string& text, const string& part) {
    return text.find(part) != string::npos;
}

#include <string>
using namespace std;

int digitSum(const string& s) {
    int sum = 0;
    for (char c : s) {
        if (c >= '0' && c <= '9') sum += c - '0';
    }
    return sum;
}

#include <unordered_set>
using namespace std;

int squareDigits(int n) {
    int sum = 0;
    while (n > 0) {
        int digit = n % 10;
        sum += digit * digit;
        n /= 10;
    }
    return sum;
}

int stepsUntilRepeat(int n) {
    unordered_set<int> seen;
    int steps = 0;
    while (!seen.count(n)) {
        seen.insert(n);
        n = squareDigits(n);
        steps++;
    }
    return steps;
}

#include <numeric>
using namespace std;

class Fraction {
public:
    Fraction(int top, int bottom) : up(top / gcd(top, bottom)), down(bottom / gcd(top, bottom)) {}
    int top() const { return up; }
    int bottom() const { return down; }
    Fraction operator+(const Fraction& other) const {
        return Fraction(up * other.down + other.up * down, down * other.down);
    }
    Fraction operator*(const Fraction& other) const {
        return Fraction(up * other.up, down * other.down);
    }

private:
    int up;
    int down;
};

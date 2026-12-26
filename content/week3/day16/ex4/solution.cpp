#include <string>
using namespace std;

class Clock {
public:
    Clock(int hours, int minutes) : total(hours * 60 + minutes) {}
    void add(int minutes) { total = (total + minutes) % (24 * 60); }
    string text() const { return twoDigits(total / 60) + ":" + twoDigits(total % 60); }
    bool operator==(const Clock& other) const { return total == other.total; }

private:
    static string twoDigits(int n) {
        string digits = to_string(n);
        return n < 10 ? "0" + digits : digits;
    }
    int total;
};

#include <string>
#include <vector>
using namespace std;

class Backpack {
public:
    void add(const string& item, int amount) {
        int i = find(item);
        if (i == -1) slots.push_back({item, amount});
        else slots[i].amount += amount;
    }
    bool use(const string& item, int amount) {
        int i = find(item);
        if (i == -1 || slots[i].amount < amount) return false;
        slots[i].amount -= amount;
        return true;
    }
    int count(const string& item) {
        int i = find(item);
        return i == -1 ? 0 : slots[i].amount;
    }

private:
    struct Slot {
        string name;
        int amount;
    };
    int find(const string& item) {
        for (int i = 0; i < (int)slots.size(); i++) {
            if (slots[i].name == item) return i;
        }
        return -1;
    }
    vector<Slot> slots;
};

#include "solution.cpp"
#include "harness.h"

void show(const char* name, const Scores& s) {
    std::cout << name << ":";
    for (int i = 0; i < s.count(); i++) std::cout << " " << s.get(i);
    std::cout << "\n";
}

// Copies in both ways, then changes the first value of each copy.
int main() {
    auto nums = read<std::vector<int>>();
    Scores original((int)nums.size());
    for (int i = 0; i < original.count(); i++) original.set(i, nums[i]);
    Scores built = original;
    built.set(0, 100);
    Scores assigned(1);
    assigned = original;
    assigned.set(0, 200);
    Scores& same = assigned;
    assigned = same;
    show("original", original);
    show("built", built);
    show("assigned", assigned);
}

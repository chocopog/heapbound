#include "solution.cpp"
#include "harness.h"

// Input: the capacity on one line, the values on the next.
int main() {
    int capacity = read<int>();
    auto nums = read<std::vector<int>>();
    Recorder recorder(capacity);
    for (int x : nums) print(recorder.add(x));
    const Recorder& view = recorder;
    print(view.sum());
}

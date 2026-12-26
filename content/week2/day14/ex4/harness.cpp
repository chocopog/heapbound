#include "solution.cpp"
#include "harness.h"

int main() {
    auto meetings = read<std::vector<std::vector<int>>>();
    print(joinMeetings(meetings));
}

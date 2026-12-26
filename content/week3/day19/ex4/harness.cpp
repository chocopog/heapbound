#include "solution.cpp"
#include "harness.h"

static_assert(!std::is_copy_constructible_v<Visit>, "Visit must forbid the copy constructor");
static_assert(!std::is_copy_assignable_v<Visit>, "Visit must forbid the copy assignment");

int inside = 0;

// Visits nest `depth` levels deep and leave early at the bottom.
void enter(int depth) {
    if (depth == 0) return;
    Visit visit(inside);
    std::cout << "inside " << inside << "\n";
    if (depth == 1) return;
    enter(depth - 1);
}

int main() {
    int depth = read<int>();
    enter(depth);
    std::cout << "at the end " << inside << "\n";
}

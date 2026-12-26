#include <stack>
#include <string>
#include <vector>
using namespace std;

int remaining(const vector<string>& actions) {
    stack<string> done;
    for (const string& action : actions) {
        // TODO: undo, or store the action
        (void)action;  // delete this line
    }
    return done.size();
}

#include <stack>
#include <string>
#include <vector>
using namespace std;

int remaining(const vector<string>& actions) {
    stack<string> done;
    for (const string& action : actions) {
        if (action != "undo") done.push(action);
        else if (!done.empty()) done.pop();
    }
    return done.size();
}

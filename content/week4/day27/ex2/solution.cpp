#include <stack>
#include <vector>
using namespace std;

vector<int> daysUntilWarmer(const vector<int>& temps) {
    vector<int> answer(temps.size(), 0);
    stack<int> waiting;
    for (int i = 0; i < (int)temps.size(); i++) {
        while (!waiting.empty() && temps[waiting.top()] < temps[i]) {
            answer[waiting.top()] = i - waiting.top();
            waiting.pop();
        }
        waiting.push(i);
    }
    return answer;
}

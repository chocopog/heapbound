#include <queue>
#include <vector>
using namespace std;

int hungry(const vector<int>& students, const vector<int>& pile) {
    queue<int> line;
    for (int s : students) line.push(s);
    size_t next = 0;   // the sandwich on top
    size_t refused = 0;  // students in a row who said no
    while (!line.empty() && refused < line.size()) {
        if (line.front() == pile[next]) {
            next++;
            refused = 0;
        } else {
            line.push(line.front());
            refused++;
        }
        line.pop();
    }
    return line.size();
}

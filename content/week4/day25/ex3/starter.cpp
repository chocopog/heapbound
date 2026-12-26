#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

vector<string> atTable(const vector<string>& guests, const vector<int>& table, int t) {
    unordered_map<int, vector<string>> box;
    for (size_t i = 0; i < guests.size(); i++) {
        // TODO: put this guest into the box of their table
        (void)table;  // delete this line
    }
    return box[t];
}

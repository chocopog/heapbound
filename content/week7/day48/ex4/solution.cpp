#include <unordered_map>
#include <vector>
using namespace std;

int majority(const vector<int>& votes) {
    unordered_map<int, int> count;
    for (int vote : votes) {
        if (++count[vote] > (int)votes.size() / 2) return vote;
    }
    return -1;
}

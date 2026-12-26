#include <vector>
using namespace std;

vector<int> seaView(const vector<int>& heights) {
    vector<int> view;
    for (int i = 0; i < (int)heights.size(); i++) {
        while (!view.empty() && heights[view.back()] <= heights[i]) view.pop_back();
        view.push_back(i);
    }
    return view;
}

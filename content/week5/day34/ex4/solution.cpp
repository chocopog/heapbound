#include <algorithm>
#include <vector>
using namespace std;

int longestOnes(const vector<int>& bits, int k) {
    int left = 0, zeros = 0, best = 0;
    for (int right = 0; right < (int)bits.size(); right++) {
        if (bits[right] == 0) zeros++;
        while (zeros > k) {
            if (bits[left] == 0) zeros--;
            left++;
        }
        best = max(best, right - left + 1);
    }
    return best;
}

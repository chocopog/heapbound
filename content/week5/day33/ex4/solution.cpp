#include <algorithm>
#include <string>
using namespace std;

int paint(const string& tiles, int k) {
    int white = 0, best = k;
    for (int i = 0; i < (int)tiles.size(); i++) {
        if (tiles[i] == 'W') white++;
        if (i >= k && tiles[i - k] == 'W') white--;
        if (i >= k - 1) best = min(best, white);
    }
    return best;
}

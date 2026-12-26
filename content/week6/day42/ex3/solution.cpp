#include <vector>
using namespace std;

bool canPlant(vector<int> bed, int n) {
    int size = bed.size();
    for (int i = 0; i < size; i++) {
        bool leftFree = i == 0 || bed[i - 1] == 0;
        bool rightFree = i == size - 1 || bed[i + 1] == 0;
        if (bed[i] == 0 && leftFree && rightFree) {
            bed[i] = 1;
            n--;
        }
    }
    return n <= 0;
}

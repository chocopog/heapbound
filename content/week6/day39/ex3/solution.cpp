bool broken(int version);  // provided by the tests

int firstBroken(int n) {
    int low = 1, high = n;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (broken(mid)) high = mid;
        else low = mid + 1;
    }
    return low;
}

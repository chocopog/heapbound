bool broken(int version);  // provided by the tests

int firstBroken(int n) {
    int low = 1, high = n;
    while (low < high) {
        int mid = low + (high - low) / 2;
        // TODO: keep the half that contains the border
        (void)mid;  // delete this line
        break;      // delete this line
    }
    return low;
}

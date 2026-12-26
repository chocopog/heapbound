int fullRows(int n) {
    long long low = 0, high = n, best = 0;
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        long long cost = mid * (mid + 1) / 2;
        // TODO: affordable: remember mid and go higher. Otherwise go lower.
        (void)cost;  // delete this line
        break;       // delete this line
    }
    return best;
}

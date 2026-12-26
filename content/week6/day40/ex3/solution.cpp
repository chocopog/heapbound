int fullRows(int n) {
    long long low = 0, high = n, best = 0;
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        long long cost = mid * (mid + 1) / 2;
        if (cost <= n) {
            best = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return best;
}

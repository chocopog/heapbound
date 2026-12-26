int secondLargest(const int a[], int n) {
    int best = a[0], second = a[1];
    if (second > best) {
        best = a[1];
        second = a[0];
    }
    for (int i = 2; i < n; i++) {
        if (a[i] > best) {
            second = best;
            best = a[i];
        } else if (a[i] > second) {
            second = a[i];
        }
    }
    return second;
}

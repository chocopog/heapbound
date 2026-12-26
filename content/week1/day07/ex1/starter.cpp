int secondLargest(const int a[], int n) {
    int best = 0, second = 0;
    for (int i = 0; i <= n; i++) {
        if (a[i] > best) {
            best = a[i];
        } else if (a[i] > second) {
            second = a[i];
        }
    }
    return second;
}

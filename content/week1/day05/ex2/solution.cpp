bool isSorted(const int a[], int n) {
    for (int i = 0; i + 1 < n; i++) {
        if (a[i] > a[i + 1]) return false;
    }
    return true;
}

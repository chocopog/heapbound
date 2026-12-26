bool isMirrored(const int* a, int n) {
    int* copy = new int[n];
    for (int i = 0; i < n; i++) copy[i] = a[n - 1 - i];
    for (int i = 0; i < n; i++) {
        if (copy[i] != a[i]) {
            delete[] copy;
            return false;
        }
    }
    delete[] copy;
    return true;
}

int* cloneArray(const int* a, int n) {
    int* result = new int[n];
    for (int i = 0; i < n; i++) result[i] = a[i];
    return result;
}

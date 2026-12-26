int* evens(const int* a, int n, int& count) {
    count = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] % 2 == 0) count++;
    }
    if (count == 0) return nullptr;
    int* result = new int[count];
    int write = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] % 2 == 0) result[write++] = a[i];
    }
    return result;
}

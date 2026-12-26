void pushZeros(int a[], int n) {
    int place = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] != 0) a[place++] = a[i];
    }
    while (place < n) a[place++] = 0;
}

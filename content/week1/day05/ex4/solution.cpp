int aboveAverage(const int a[], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    double average = double(sum) / n;
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] > average) count++;
    }
    return count;
}

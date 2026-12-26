int longestRun(const int a[], int n) {
    int best = 0, run = 0;
    for (int i = 0; i < n; i++) {
        if (i > 0 && a[i] == a[i - 1]) run++;
        else run = 1;
        if (run > best) best = run;
    }
    return best;
}

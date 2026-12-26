void reverseArray(int a[], int n) {
    int left = 0, right = n - 1;
    while (left < right) {
        int saved = a[left];
        a[left] = a[right];
        a[right] = saved;
        left++;
        right--;
    }
}

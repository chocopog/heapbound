int reverseNumber(int n) {
    int result = 0;
    while (n > 0) {
        int digit = n % 10;
        // TODO: attach digit to the end of result
        (void)digit;  // delete this line when you use digit
        n /= 10;
    }
    return result;
}

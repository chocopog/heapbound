int power(int base, int exponent) {
    if (exponent < 0) return 0;
    return base * power(base, exponent);
}

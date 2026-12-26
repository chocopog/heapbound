void clamp(int& value, int low, int high) {
    if (value < low) value = low;
    if (value > high) value = high;
}

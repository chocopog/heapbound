void rotate3(int& a, int& b, int& c) {
    int saved = a;
    a = b;
    b = c;
    c = saved;
}

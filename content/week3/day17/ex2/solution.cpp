void exchange(int* a, int* b) {
    int saved = *a;
    *a = *b;
    *b = saved;
}

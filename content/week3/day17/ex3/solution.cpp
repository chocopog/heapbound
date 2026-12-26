const int* locate(const int* begin, const int* end, int target) {
    for (const int* p = begin; p != end; p++) {
        if (*p == target) return p;
    }
    return nullptr;
}

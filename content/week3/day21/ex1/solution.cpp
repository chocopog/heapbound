class Recorder {
public:
    explicit Recorder(int c) : capacity(c), data(new int[c]) {}
    ~Recorder() { delete[] data; }
    Recorder(const Recorder&) = delete;
    Recorder& operator=(const Recorder&) = delete;

    bool add(int x) {
        if (count == capacity) return false;
        data[count++] = x;
        return true;
    }
    int sum() const {
        int total = 0;
        for (int i = 0; i < count; i++) total += data[i];
        return total;
    }

private:
    int capacity;
    int count = 0;
    int* data;
};

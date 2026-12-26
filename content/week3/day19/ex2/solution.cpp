class Scores {
public:
    explicit Scores(int n) : size(n), data(new int[n]()) {}
    ~Scores() { delete[] data; }

    Scores(const Scores& other) : size(other.size), data(new int[other.size]) {
        for (int i = 0; i < size; i++) data[i] = other.data[i];
    }
    Scores& operator=(const Scores& other) {
        if (this == &other) return *this;
        int* fresh = new int[other.size];
        for (int i = 0; i < other.size; i++) fresh[i] = other.data[i];
        delete[] data;
        data = fresh;
        size = other.size;
        return *this;
    }

    void set(int i, int value) { data[i] = value; }
    int get(int i) const { return data[i]; }
    int count() const { return size; }

private:
    int size;
    int* data;
};

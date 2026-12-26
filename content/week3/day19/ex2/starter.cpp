class Scores {
public:
    explicit Scores(int n) : size(n), data(new int[n]()) {}
    ~Scores() { delete[] data; }

    void set(int i, int value) { data[i] = value; }
    int get(int i) const { return data[i]; }
    int count() const { return size; }

private:
    int size;
    int* data;
};

class Volume {
public:
    void up(int n) {
        // TODO: louder, but never above 10
        (void)n;  // delete this line
    }
    void down(int n) {
        // TODO: quieter, but never below 0
        (void)n;  // delete this line
    }
    int get() { return level; }

private:
    int level = 5;
};

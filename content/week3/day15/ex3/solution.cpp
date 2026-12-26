class Volume {
public:
    void up(int n) {
        level += n;
        if (level > 10) level = 10;
    }
    void down(int n) {
        level -= n;
        if (level < 0) level = 0;
    }
    int get() { return level; }

private:
    int level = 5;
};

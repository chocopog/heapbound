class Garden {
public:
    Garden(int width, int length) {
        width = width;
        length = length;
    }
    int area() { return width * length; }
    int fence() { return 2 * (width + length); }

private:
    int width = 0;
    int length = 0;
};

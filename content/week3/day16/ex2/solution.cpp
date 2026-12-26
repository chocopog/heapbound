class Garden {
public:
    Garden(int width, int length) : width(width), length(length) {}
    int area() const { return width * length; }
    int fence() const { return 2 * (width + length); }

private:
    int width = 0;
    int length = 0;
};

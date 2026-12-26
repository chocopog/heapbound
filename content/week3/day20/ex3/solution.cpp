class Shape {
public:
    virtual ~Shape() = default;
    virtual int area() const = 0;
    virtual int perimeter() const = 0;
};

class Rectangle : public Shape {
public:
    Rectangle(int w, int h) : width(w), height(h) {}
    int area() const override { return width * height; }
    int perimeter() const override { return 2 * (width + height); }

private:
    int width, height;
};

class Square : public Shape {
public:
    explicit Square(int s) : side(s) {}
    int area() const override { return side * side; }
    int perimeter() const override { return 4 * side; }

private:
    int side;
};

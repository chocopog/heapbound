class Shape {
public:
    virtual ~Shape() = default;
    virtual int area() const = 0;
    virtual int perimeter() const = 0;
};

class Rectangle : public Shape {
public:
    Rectangle(int w, int h) : width(w), height(h) {}
    int area() const override {
        return 0;  // TODO
    }
    int perimeter() const override {
        return 0;  // TODO
    }

private:
    int width, height;
};

class Square : public Shape {
public:
    explicit Square(int s) : side(s) {}
    // TODO: area and perimeter

private:
    int side;
};

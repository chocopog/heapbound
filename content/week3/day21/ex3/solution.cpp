class Pile {
public:
    Pile() = default;
    ~Pile() {
        while (!empty()) pop();
    }
    Pile(const Pile&) = delete;
    Pile& operator=(const Pile&) = delete;

    void push(int x) { top = new Box{x, top}; }
    int pop() {
        int value = top->value;
        Box* below = top->below;
        delete top;
        top = below;
        return value;
    }
    bool empty() const { return top == nullptr; }

private:
    struct Box {
        int value;
        Box* below;
    };
    Box* top = nullptr;
};

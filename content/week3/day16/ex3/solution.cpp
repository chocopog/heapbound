class Duration {
public:
    explicit Duration(int minutes) : total(minutes) {}
    int hours() const { return total / 60; }
    int rest() const { return total % 60; }

private:
    int total = 0;
};

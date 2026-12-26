class StepCounter {
public:
    void addDay(int steps) {
        sum += steps;
        if (steps > most) most = steps;
        count++;
    }
    int total() { return sum; }
    int best() { return most; }
    int days() { return count; }

private:
    int sum = 0;
    int most = 0;
    int count = 0;
};

class Visit {
public:
    explicit Visit(int& counter) : counter(counter) { this->counter++; }
    ~Visit() { counter--; }

    Visit(const Visit&) = delete;
    Visit& operator=(const Visit&) = delete;

private:
    int& counter;
};

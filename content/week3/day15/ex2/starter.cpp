class PiggyBank {
public:
    void add(int amount) {
        int coins = 0;
        coins += amount;
    }
    bool take(int amount) {
        coins -= amount;
        return true;
    }
    int count() { return coins; }

private:
    int coins = 0;
};

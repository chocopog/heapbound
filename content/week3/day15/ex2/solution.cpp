class PiggyBank {
public:
    void add(int amount) { coins += amount; }
    bool take(int amount) {
        if (amount > coins) return false;
        coins -= amount;
        return true;
    }
    int count() { return coins; }

private:
    int coins = 0;
};

bool transfer(Account* from, Account* to, int amount) {
    if (from == nullptr || to == nullptr) return false;
    if (from->balance < amount) return false;
    from->balance -= amount;
    to->balance += amount;
    return true;
}

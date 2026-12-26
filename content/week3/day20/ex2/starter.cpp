class Ticket {
public:
    int price() const { return 12; }
};

class ChildTicket : public Ticket {
public:
    int price() const { return 6; }
};

class GroupTicket : public Ticket {
public:
    explicit GroupTicket(int people) : people(people) {}
    int price() { return 10 * people; }

private:
    int people;
};

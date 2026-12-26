class Ticket {
public:
    virtual ~Ticket() = default;
    virtual int price() const { return 12; }
};

class ChildTicket : public Ticket {
public:
    int price() const override { return 6; }
};

class GroupTicket : public Ticket {
public:
    explicit GroupTicket(int people) : people(people) {}
    int price() const override { return 10 * people; }

private:
    int people;
};

#include <stdexcept>
using namespace std;

class IntList {
public:
    IntList() : data(nullptr), capacity(0), used(0) {}
    ~IntList() { delete[] data; }

    IntList(const IntList&) = delete;
    IntList& operator=(const IntList&) = delete;

    void push(int x) {
        if (used == capacity) grow();
        data[used++] = x;
    }
    int get(int i) const {
        if (i < 0 || i >= used) throw out_of_range("no such index");
        return data[i];
    }
    int size() const { return used; }

private:
    void grow() {
        int larger = capacity == 0 ? 4 : capacity * 2;
        int* fresh = new int[larger];
        for (int i = 0; i < used; i++) fresh[i] = data[i];
        delete[] data;
        data = fresh;
        capacity = larger;
    }
    int* data;
    int capacity;
    int used;
};

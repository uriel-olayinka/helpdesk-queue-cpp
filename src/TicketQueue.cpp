#include "TicketQueue.h"
#include <stdexcept>

// Creates empty queue with a fixed capacity
TicketQueue::TicketQueue(int capacity)
    : data(new Ticket[capacity]), cap(capacity), front(0), count(0) {}

// Frees array
TicketQueue::~TicketQueue() { delete[] data; }

// Converts a line position (0 = front) to the real array index
int TicketQueue::index(int pos) const { return (front + pos) % cap; }

// True when no tickets are waiting
bool TicketQueue::isEmpty() const { return count == 0; }

// True when every slot is used
bool TicketQueue::isFull() const { return count == cap; }

// Number of waiting tickets
int TicketQueue::size() const { return count; }

// Adds a ticket at the rear
bool TicketQueue::enqueue(const Ticket& t) {
    if (isFull()) return false;
    data[index(count)] = t;
    ++count;
    return true;
}

// Removes the front ticket and returns it through out
bool TicketQueue::dequeue(Ticket& out) {
    if (isEmpty()) return false;
    out = data[front];
    front = (front + 1) % cap;
    --count;
    return true;
}

// Looks at the front ticket without removing it
bool TicketQueue::peekFront(Ticket& out) const {
    if (isEmpty()) return false;
    out = data[front];
    return true;
}

// Returns the ticket at a line position
const Ticket& TicketQueue::at(int pos) const {
    if (pos < 0 || pos >= count) throw std::out_of_range("bad queue position");
    return data[index(pos)];
}

// Inserts a ticket at a line position, shifting the ones behind it back
bool TicketQueue::insertAt(int pos, const Ticket& t) {
    if (isFull() || pos < 0 || pos > count) return false;
    for (int i = count; i > pos; --i)
        data[index(i)] = data[index(i - 1)];
    data[index(pos)] = t;
    ++count;
    return true;
}

// Removes the ticket at a line position, shifting the ones behind it forward
bool TicketQueue::removeAt(int pos, Ticket& out) {
    if (pos < 0 || pos >= count) return false;
    out = data[index(pos)];
    for (int i = pos; i < count - 1; ++i)
        data[index(i)] = data[index(i + 1)];
    --count;
    return true;
}

// Returns the line position of a ticket id, or -1 if not found
int TicketQueue::findById(int id) const {
    for (int pos = 0; pos < count; ++pos)
        if (data[index(pos)].id == id) return pos;
    return -1;
}

// Returns the line position of the first ticket with this name, or -1
int TicketQueue::findByName(const std::string& name) const {
    for (int pos = 0; pos < count; ++pos)
        if (data[index(pos)].name == name) return pos;
    return -1;
}

// Sums the minutes of every ticket in front of a position
int TicketQueue::waitBefore(int pos) const {
    int total = 0;
    for (int i = 0; i < pos && i < count; ++i)
        total += data[index(i)].minutes;
    return total;
}

// Sums the minutes of every waiting ticket
int TicketQueue::totalMinutes() const { return waitBefore(count); }

// Lists tickets from front to rear with the total waiting minutes
void TicketQueue::print(std::ostream& out) const {
    if (isEmpty()) {
        out << "(no tickets waiting)\n";
        return;
    }
    for (int pos = 0; pos < count; ++pos) {
        out << pos + 1 << ". ";
        printTicket(at(pos), out);
    }
    out << "Total waiting minutes: " << totalMinutes() << "\n";
}

// Empties the queue
void TicketQueue::clear() {
    front = 0;
    count = 0;
}
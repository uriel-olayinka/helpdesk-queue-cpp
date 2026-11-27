#include <cassert>
#include <iostream>
#include "TicketQueue.h"
#include "ActionStack.h"

// Builds a test ticket
Ticket make(int id, const std::string& name, int minutes) {
    return Ticket{id, name, "Wi-Fi", minutes, 0};
}

// Queue with nothing in it
void testEmptyQueue() {
    TicketQueue q(3);
    Ticket t;
    assert(q.isEmpty() && !q.isFull() && q.size() == 0);
    assert(!q.dequeue(t));
    assert(!q.peekFront(t));
    assert(!q.removeAt(0, t));
    assert(q.findById(1) == -1);
    assert(q.findByName("Ana") == -1);
    assert(q.totalMinutes() == 0);
}

// Queue with exactly one ticket
void testOneTicketQueue() {
    TicketQueue q(3);
    Ticket t;
    assert(q.enqueue(make(1, "Ana", 10)));
    assert(q.size() == 1 && !q.isEmpty());
    assert(q.findById(1) == 0);
    assert(q.findByName("Ana") == 0);
    assert(q.waitBefore(0) == 0);
    assert(q.totalMinutes() == 10);
    assert(q.dequeue(t) && t.id == 1);
    assert(q.isEmpty());
}

// Queue at capacity
void testFullQueue() {
    TicketQueue q(3);
    q.enqueue(make(1, "Ana", 10));
    q.enqueue(make(2, "Ben", 5));
    q.enqueue(make(3, "Cy", 20));
    assert(q.isFull());
    assert(!q.enqueue(make(4, "Dee", 5)));
    assert(!q.insertAt(1, make(4, "Dee", 5)));
    assert(q.totalMinutes() == 35);
    assert(q.waitBefore(2) == 15);
    assert(q.findByName("Cy") == 2);
}

// Rear wraps past the end of the array
void testWrapAround() {
    TicketQueue q(3);
    Ticket t;
    q.enqueue(make(1, "Ana", 10));
    q.enqueue(make(2, "Ben", 5));
    q.enqueue(make(3, "Cy", 20));
    q.dequeue(t);
    q.dequeue(t);
    q.enqueue(make(4, "Dee", 5));
    q.enqueue(make(5, "Eve", 15));
    assert(q.isFull());
    assert(q.at(0).id == 3 && q.at(1).id == 4 && q.at(2).id == 5);

    assert(q.removeAt(1, t) && t.id == 4);
    assert(q.at(0).id == 3 && q.at(1).id == 5 && q.size() == 2);
    assert(q.insertAt(1, t));
    assert(q.at(0).id == 3 && q.at(1).id == 4 && q.at(2).id == 5);
}

// Remove and re-insert at front, middle and rear
void testRemoveInsertPositions() {
    TicketQueue q(5);
    Ticket t;
    for (int id = 1; id <= 4; ++id) q.enqueue(make(id, "S" + std::to_string(id), 5));

    assert(q.removeAt(0, t) && t.id == 1);
    assert(q.insertAt(0, t) && q.at(0).id == 1);

    assert(q.removeAt(2, t) && t.id == 3);
    assert(q.at(0).id == 1 && q.at(1).id == 2 && q.at(2).id == 4);
    assert(q.insertAt(2, t) && q.at(2).id == 3);

    assert(q.removeAt(3, t) && t.id == 4);
    assert(q.insertAt(3, t) && q.at(3).id == 4);
    assert(!q.insertAt(9, t));
}

// Stack with nothing in it
void testEmptyStack() {
    ActionStack s(2);
    Action a;
    assert(s.isEmpty() && !s.isFull() && s.size() == 0);
    assert(!s.pop(a));
    assert(!s.peek(a));
    assert(s.findByTicketId(1) == -1);
}

// Stack with exactly one action
void testOneActionStack() {
    ActionStack s(2);
    Action a;
    assert(s.push(Action{ActionType::Add, make(1, "Ana", 10), 0}));
    assert(s.size() == 1);
    assert(s.peek(a) && a.ticket.id == 1);
    assert(s.findByTicketId(1) == 0);
    assert(s.pop(a) && a.type == ActionType::Add);
    assert(s.isEmpty());
}

// Stack at capacity, and LIFO order
void testFullStack() {
    ActionStack s(2);
    Action a;
    s.push(Action{ActionType::Add, make(1, "Ana", 10), 0});
    s.push(Action{ActionType::Cancel, make(2, "Ben", 5), 1});
    assert(s.isFull());
    assert(!s.push(Action{ActionType::Serve, make(3, "Cy", 20), 0}));
    assert(s.findByTicketId(1) == 1);
    assert(s.pop(a) && a.ticket.id == 2 && a.type == ActionType::Cancel);
    assert(s.pop(a) && a.ticket.id == 1);
    assert(s.isEmpty());
}

int main() {
    testEmptyQueue();
    testOneTicketQueue();
    testFullQueue();
    testWrapAround();
    testRemoveInsertPositions();
    testEmptyStack();
    testOneActionStack();
    testFullStack();

    TicketQueue q(5);
    q.enqueue(make(1, "Ana", 10));
    q.enqueue(make(2, "Ben", 5));
    q.print();

    ActionStack s(5);
    s.push(Action{ActionType::Add, make(1, "Ana", 10), 0});
    s.push(Action{ActionType::Add, make(2, "Ben", 5), 1});
    s.print();

    std::cout << "All M1 tests passed.\n";
    return 0;
}
#pragma once
#include <iostream>
#include "Ticket.h"

enum class ActionType { Add, Serve, Cancel };

struct Action {
    ActionType type = ActionType::Add;
    Ticket ticket;
    int position = 0;
};

class ActionStack {
public:
    explicit ActionStack(int capacity = 100);
    ~ActionStack();
    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;

    bool isEmpty() const;
    bool isFull() const;
    int size() const;

    bool push(const Action& a);
    bool pop(Action& out);
    bool peek(Action& out) const;

    int findByTicketId(int id) const;
    void print(std::ostream& out = std::cout) const;
    void clear();

private:
    Action* data;
    int cap;
    int count;
};
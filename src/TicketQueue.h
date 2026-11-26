#pragma once
#include <iostream>
#include <string>
#include "Ticket.h"

class TicketQueue {
public:
    explicit TicketQueue(int capacity = 100);
    ~TicketQueue();
    TicketQueue(const TicketQueue&) = delete;
    TicketQueue& operator=(const TicketQueue&) = delete;

    bool isEmpty() const;
    bool isFull() const;
    int size() const;

    bool enqueue(const Ticket& t);
    bool dequeue(Ticket& out);
    bool peekFront(Ticket& out) const;

    const Ticket& at(int pos) const;
    bool insertAt(int pos, const Ticket& t);
    bool removeAt(int pos, Ticket& out);

    int findById(int id) const;
    int findByName(const std::string& name) const;
    int waitBefore(int pos) const;
    int totalMinutes() const;

    void print(std::ostream& out = std::cout) const;
    void clear();

private:
    Ticket* data;
    int cap;
    int front;
    int count;

    int index(int pos) const;
};
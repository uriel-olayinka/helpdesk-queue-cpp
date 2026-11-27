#include "HelpDesk.h"

// Creates empty help desk with ids starting at 1
HelpDesk::HelpDesk(int queueCapacity, int historyCapacity)
    : queue(queueCapacity), actions(historyCapacity), nextId(1) {}

// Adds ticket with the next id at the rear and logs it
bool HelpDesk::addTicket(const std::string& name, const std::string& category, int minutes, Ticket& created) {
    if (queue.isFull()) return false;
    created = Ticket{nextId, name, category, minutes};
    queue.enqueue(created);
    actions.push(Action{ActionType::Add, created, queue.size() - 1});
    ++nextId;
    return true;
}

// Serves front ticket, records it as served and logs it
bool HelpDesk::serveNext(Ticket& servedTicket) {
    if (!queue.dequeue(servedTicket)) return false;
    served.push_back(servedTicket);
    actions.push(Action{ActionType::Serve, servedTicket, 0});
    return true;
}

// Removes a ticket from anywhere in the line and logs its old position
bool HelpDesk::cancelTicket(int id, Ticket& cancelled) {
    int pos = queue.findById(id);
    if (pos == -1) return false;
    queue.removeAt(pos, cancelled);
    actions.push(Action{ActionType::Cancel, cancelled, pos});
    return true;
}

// Line position of a ticket id, or -1
int HelpDesk::positionOfId(int id) const { return queue.findById(id); }

// Line position of the first ticket with this name, or -1
int HelpDesk::positionOfName(const std::string& name) const { return queue.findByName(name); }

// Read-only view of the waiting line
const TicketQueue& HelpDesk::line() const { return queue; }

// Read-only view of the action log
const ActionStack& HelpDesk::history() const { return actions; }

// Read-only view of tickets already served
const std::vector<Ticket>& HelpDesk::servedTickets() const { return served; }
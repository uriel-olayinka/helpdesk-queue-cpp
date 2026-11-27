#pragma once
#include <string>
#include <vector>
#include "TicketQueue.h"
#include "ActionStack.h"

class HelpDesk {
public:
    HelpDesk(int queueCapacity = 200, int historyCapacity = 500);

    bool addTicket(const std::string& name, const std::string& category, int minutes, Ticket& created);
    bool serveNext(Ticket& servedTicket);
    bool cancelTicket(int id, Ticket& cancelled);

    int positionOfId(int id) const;
    int positionOfName(const std::string& name) const;

    const TicketQueue& line() const;
    const ActionStack& history() const;
    const std::vector<Ticket>& servedTickets() const;

private:
    TicketQueue queue;
    ActionStack actions;
    std::vector<Ticket> served;
    int nextId;
};
#pragma once
#include <string>
#include <vector>
#include "TicketQueue.h"
#include "ActionStack.h"

class HelpDesk {
public:
    HelpDesk(int queueCapacity = 200, int historyCapacity = 500);

    bool addTicket(const std::string& name, const std::string& category, int minutes, Ticket& created, int arrival = 0);
    bool serveNext(Ticket& servedTicket);
    bool cancelTicket(int id, Ticket& cancelled);
    bool undo(Action& undone);

    bool loadFile(const std::string& path, int& loaded, std::vector<int>& badLines);
    bool saveFile(const std::string& path) const;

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
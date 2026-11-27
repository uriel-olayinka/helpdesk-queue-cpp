#include "HelpDesk.h"
#include <fstream>
#include "Utils.h"

// Creates an empty help desk with ids starting at 1
HelpDesk::HelpDesk(int queueCapacity, int historyCapacity)
    : queue(queueCapacity), actions(historyCapacity), nextId(1) {}

// Adds a ticket with the next id at the rear and logs it
bool HelpDesk::addTicket(const std::string& name, const std::string& category, int minutes, Ticket& created, int arrival) {
    if (queue.isFull()) return false;
    created = Ticket{nextId, name, category, minutes, arrival};
    queue.enqueue(created);
    actions.push(Action{ActionType::Add, created, queue.size() - 1});
    ++nextId;
    return true;
}

// Serves the front ticket, records it as served and logs it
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

// Pops the most recent action and reverses it
bool HelpDesk::undo(Action& undone) {
    if (!actions.pop(undone)) return false;
    Ticket removed;
    switch (undone.type) {
        case ActionType::Add:
            queue.removeAt(undone.position, removed);
            --nextId;
            break;
        case ActionType::Serve:
            queue.insertAt(0, undone.ticket);
            served.pop_back();
            break;
        case ActionType::Cancel:
            queue.insertAt(undone.position, undone.ticket);
            break;
    }
    return true;
}

// Adds every valid row of a CSV file; returns false if the file can't be opened
bool HelpDesk::loadFile(const std::string& path, int& loaded, std::vector<int>& badLines) {
    std::ifstream in(path);
    if (!in) return false;
    loaded = 0;
    badLines.clear();

    std::string line;
    int lineNumber = 0;
    while (std::getline(in, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty() || line.substr(0, 7) == "arrival") continue;

        std::vector<std::string> f = splitCsv(line);
        int arrival = f.size() == 4 ? parseTime(f[0]) : -1;
        int minutes = f.size() == 4 ? toPositiveInt(f[3]) : -1;
        Ticket t;
        if (arrival == -1 || minutes == -1 || f[1].empty() || f[2].empty()
            || !addTicket(f[1], f[2], minutes, t, arrival)) {
            badLines.push_back(lineNumber);
            continue;
        }
        ++loaded;
    }
    return true;
}

// Writes the waiting tickets, front to rear, in the same CSV format
bool HelpDesk::saveFile(const std::string& path) const {
    std::ofstream out(path);
    if (!out) return false;
    out << "arrival,name,category,minutes\n";
    for (int pos = 0; pos < queue.size(); ++pos) {
        const Ticket& t = queue.at(pos);
        out << formatTime(t.arrival) << "," << t.name << "," << t.category << ","
            << t.minutes << "\n";
    }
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
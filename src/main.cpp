#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include "HelpDesk.h"
#include "Utils.h"
#include "Simulation.h"

// Shows a prompt and returns the trimmed answer
std::string ask(const std::string& prompt) {
    std::cout << prompt;
    std::string answer;
    std::getline(std::cin, answer);
    return trim(answer);
}

// Lists the available commands
void printHelp() {
    std::cout << "Commands:\n"
              << "  add                   add a new ticket\n"
              << "  serve                 serve the ticket at the front\n"
              << "  print                 show the waiting line\n"
              << "  search id <number>    find a ticket by id\n"
              << "  search name <name>    find a ticket by student name\n"
              << "  cancel <id>           remove a ticket from the line\n"
              << "  undo                  reverse the last add, serve or cancel\n"
              << "  load <file>           add tickets from a CSV file\n"
              << "  save <file>           save the waiting line to a CSV file\n"
              << "  simulate <file>       compare waits with 1 and 2 agents\n"
              << "  history               show the action log (newest first)\n"
              << "  help                  show this list\n"
              << "  quit                  exit\n";
}

// Asks for ticket details and adds the ticket
void handleAdd(HelpDesk& desk) {
    std::string name = ask("  Student name: ");
    std::string category = ask("  Category: ");
    int minutes = toPositiveInt(ask("  Minutes needed: "));
    int arrival = parseTime(ask("  Arrival time (HH:MM): "));
    bool hasComma = name.find(',') != std::string::npos || category.find(',') != std::string::npos;
    if (name.empty() || category.empty() || hasComma || minutes == -1 || arrival == -1) {
        std::cout << "Ticket not added: name and category can't be blank or contain commas, "
                     "minutes must be a positive whole number, and the time must look like 09:05.\n";
        return;
    }
    Ticket t;
    if (!desk.addTicket(name, category, minutes, t, arrival)) {
        std::cout << "The queue is full. Ticket not added.\n";
        return;
    }
    std::cout << "Added ticket #" << t.id << " at position " << desk.line().size() << ".\n";
}

// Serves the front ticket
void handleServe(HelpDesk& desk) {
    Ticket t;
    if (!desk.serveNext(t)) {
        std::cout << "No tickets waiting.\n";
        return;
    }
    std::cout << "Now serving: ";
    printTicket(t);
}

// Prints a ticket's place in line and its estimated wait
void reportPosition(const HelpDesk& desk, int pos) {
    const Ticket& t = desk.line().at(pos);
    std::cout << "Ticket #" << t.id << " (" << t.name << ") is at position " << pos + 1
              << " of " << desk.line().size() << ". Estimated wait: "
              << desk.line().waitBefore(pos) << " min.\n";
}

// Handles "search id <n>" and "search name <name>"
void handleSearch(const HelpDesk& desk, const std::string& args) {
    std::istringstream in(args);
    std::string kind, value;
    in >> kind;
    std::getline(in, value);
    value = trim(value);

    int pos = -1;
    if (kind == "id" && toPositiveInt(value) != -1) {
        pos = desk.positionOfId(toPositiveInt(value));
    } else if (kind == "name" && !value.empty()) {
        pos = desk.positionOfName(value);
    } else {
        std::cout << "Usage: search id <number>   or   search name <student name>\n";
        return;
    }

    if (pos == -1) std::cout << "No waiting ticket matches \"" << value << "\".\n";
    else reportPosition(desk, pos);
}

// Handles "cancel <id>"
void handleCancel(HelpDesk& desk, const std::string& args) {
    int id = toPositiveInt(args);
    if (id == -1) {
        std::cout << "Usage: cancel <id>\n";
        return;
    }
    Ticket t;
    if (!desk.cancelTicket(id, t)) {
        std::cout << "No waiting ticket #" << id << ".\n";
        return;
    }
    std::cout << "Cancelled: ";
    printTicket(t);
}

// Reverses the most recent action and says what changed
void handleUndo(HelpDesk& desk) {
    Action a;
    if (!desk.undo(a)) {
        std::cout << "Nothing to undo.\n";
        return;
    }
    const Ticket& t = a.ticket;
    if (a.type == ActionType::Add)
        std::cout << "Undid add: ticket #" << t.id << " (" << t.name << ") removed from the line.\n";
    else if (a.type == ActionType::Serve)
        std::cout << "Undid serve: ticket #" << t.id << " (" << t.name << ") is back at the front.\n";
    else
        std::cout << "Undid cancel: ticket #" << t.id << " (" << t.name << ") is back at position "
                  << a.position + 1 << ".\n";
}

// Handles "load <file>"
void handleLoad(HelpDesk& desk, const std::string& path) {
    if (path.empty()) {
        std::cout << "Usage: load <file>\n";
        return;
    }
    int loaded = 0;
    std::vector<int> badLines;
    if (!desk.loadFile(path, loaded, badLines)) {
        std::cout << "Could not open " << path << ".\n";
        return;
    }
    std::cout << "Loaded " << loaded << " ticket(s) from " << path << ".\n";
    if (!badLines.empty()) {
        std::cout << "Skipped " << badLines.size() << " bad line(s):";
        for (int n : badLines) std::cout << " " << n;
        std::cout << "\n";
    }
}

// Handles "save <file>"
void handleSave(const HelpDesk& desk, const std::string& path) {
    if (path.empty()) {
        std::cout << "Usage: save <file>\n";
        return;
    }
    if (!desk.saveFile(path)) {
        std::cout << "Could not write " << path << ".\n";
        return;
    }
    std::cout << "Saved " << desk.line().size() << " waiting ticket(s) to " << path << ".\n";
}

// Handles "simulate <file>": replays the day with 1 and 2 agents and reports the waits
void handleSimulate(const std::string& path) {
    if (path.empty()) {
        std::cout << "Usage: simulate <file>\n";
        return;
    }
    std::cout << "Simulating " << path << "\n" << std::fixed << std::setprecision(1);
    for (int agents = 1; agents <= 2; ++agents) {
        SimResult r;
        if (!simulateDay(path, agents, r)) {
            std::cout << "Could not open " << path << ".\n";
            return;
        }
        if (r.ticketsServed == 0) {
            std::cout << "No tickets to simulate.\n";
            return;
        }
        if (agents == 1 && !r.inOrder)
            std::cout << "Warning: the file is not sorted by arrival time.\n";
        std::cout << r.agents << (r.agents == 1 ? " agent:\n" : " agents:\n")
                  << "  tickets served:    " << r.ticketsServed << "\n"
                  << "  average wait:      " << r.averageWait << " min\n"
                  << "  longest wait:      " << r.longestWait << " min (ticket #"
                  << r.longestTicket.id << ", " << r.longestTicket.name << ")\n"
                  << "  last ticket done:  " << formatTime(r.lastFinish) << "\n";
    }
}

// Reads commands until quit or end of input
int main() {
    HelpDesk desk;
    std::cout << "Help Desk Ticket System. Type 'help' for commands.\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        line = trim(line);
        if (line.empty()) continue;

        std::istringstream in(line);
        std::string command, args;
        in >> command;
        std::getline(in, args);
        args = trim(args);

        if (command == "add") handleAdd(desk);
        else if (command == "serve") handleServe(desk);
        else if (command == "print") desk.line().print();
        else if (command == "search") handleSearch(desk, args);
        else if (command == "cancel") handleCancel(desk, args);
        else if (command == "undo") handleUndo(desk);
        else if (command == "load") handleLoad(desk, args);
        else if (command == "save") handleSave(desk, args);
        else if (command == "simulate") handleSimulate(args);
        else if (command == "history") desk.history().print();
        else if (command == "help") printHelp();
        else if (command == "quit" || command == "exit") break;
        else std::cout << "Unknown command \"" << command << "\". Type 'help'.\n";
    }
    std::cout << "Goodbye.\n";
    return 0;
}
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include "HelpDesk.h"

// Removes spaces, tabs and \r from both ends of a string
std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r");
    return s.substr(start, end - start + 1);
}

// Shows a prompt and returns the trimmed answer
std::string ask(const std::string& prompt) {
    std::cout << prompt;
    std::string answer;
    std::getline(std::cin, answer);
    return trim(answer);
}

// Converts text to a positive whole number, or returns -1 if it isn't one
int toPositiveInt(const std::string& text) {
    if (text.empty() || text.size() > 6) return -1;
    for (char c : text)
        if (!std::isdigit(static_cast<unsigned char>(c))) return -1;
    int value = std::stoi(text);
    return value > 0 ? value : -1;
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
              << "  history               show the action log (newest first)\n"
              << "  help                  show this list\n"
              << "  quit                  exit\n";
}

// Asks for ticket details and adds the ticket
void handleAdd(HelpDesk& desk) {
    std::string name = ask("  Student name: ");
    std::string category = ask("  Category: ");
    int minutes = toPositiveInt(ask("  Minutes needed: "));
    if (name.empty() || category.empty() || minutes == -1) {
        std::cout << "Ticket not added: name and category can't be blank, "
                     "and minutes must be a positive whole number.\n";
        return;
    }
    Ticket t;
    if (!desk.addTicket(name, category, minutes, t)) {
        std::cout << "The queue is full. Ticket not added.\n";
        return;
    }
    std::cout << "Added ticket #" << t.id << " at position " << desk.line().size() << ".\n";
}

// Serves front ticket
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
        else if (command == "history") desk.history().print();
        else if (command == "help") printHelp();
        else if (command == "quit" || command == "exit") break;
        else std::cout << "Unknown command \"" << command << "\". Type 'help'.\n";
    }
    std::cout << "Goodbye.\n";
    return 0;
}
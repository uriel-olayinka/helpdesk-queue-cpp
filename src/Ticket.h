#pragma once
#include <iostream>
#include <string>

struct Ticket {
    int id = 0;
    std::string name;
    std::string category;
    int minutes = 0;
};

// Prints one ticket on a single line
inline void printTicket(const Ticket& t, std::ostream& out = std::cout) {
    out << "#" << t.id << "  " << t.name << "  [" << t.category << "]  "
        << t.minutes << " min\n";
}
#pragma once
#include <iostream>
#include <string>
#include "Utils.h"

struct Ticket {
    int id = 0;
    std::string name;
    std::string category;
    int minutes = 0;
    int arrival = 0;
};

// Prints one ticket on a single line
inline void printTicket(const Ticket& t, std::ostream& out = std::cout) {
    out << "#" << t.id << "  " << formatTime(t.arrival) << "  " << t.name
        << "  [" << t.category << "]  " << t.minutes << " min\n";
}
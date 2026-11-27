#pragma once
#include <string>
#include "Ticket.h"

struct SimResult {
    int agents = 0;
    int ticketsServed = 0;
    int totalWait = 0;
    double averageWait = 0.0;
    int longestWait = 0;
    Ticket longestTicket;
    int lastFinish = 0;
    bool inOrder = true;
};

bool simulateDay(const std::string& path, int agents, SimResult& result);
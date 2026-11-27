#include "Simulation.h"
#include <algorithm>
#include <vector>
#include "HelpDesk.h"

// Replays a CSV day: tickets leave the queue in arrival order and go to the agent free first
bool simulateDay(const std::string& path, int agents, SimResult& result) {
    HelpDesk desk;
    int loaded = 0;
    std::vector<int> bad;
    if (agents < 1 || !desk.loadFile(path, loaded, bad)) return false;

    result = SimResult{};
    result.agents = agents;
    std::vector<int> freeAt(agents, 0);
    int lastArrival = 0;
    Ticket t;

    while (desk.serveNext(t)) {
        if (t.arrival < lastArrival) result.inOrder = false;
        lastArrival = t.arrival;

        int a = 0;
        for (int i = 1; i < agents; ++i)
            if (freeAt[i] < freeAt[a]) a = i;

        int start = std::max(t.arrival, freeAt[a]);
        int wait = start - t.arrival;
        freeAt[a] = start + t.minutes;

        ++result.ticketsServed;
        result.totalWait += wait;
        if (result.ticketsServed == 1 || wait > result.longestWait) {
            result.longestWait = wait;
            result.longestTicket = t;
        }
        result.lastFinish = std::max(result.lastFinish, freeAt[a]);
    }

    if (result.ticketsServed > 0)
        result.averageWait = static_cast<double>(result.totalWait) / result.ticketsServed;
    return true;
}
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include "Simulation.h"

// Writes text to a file for a test
void writeFile(const std::string& path, const std::string& text) {
    std::ofstream out(path);
    out << text;
}

// Three students at opening: 1 agent vs 2 agents
void testRushAtOpening() {
    writeFile("test_m4_rush.csv",
              "arrival,name,category,minutes\n"
              "09:00,Ana,Password,10\n"
              "09:00,Ben,Printer,10\n"
              "09:00,Cy,Wi-Fi,10\n");
    SimResult one, two;
    assert(simulateDay("test_m4_rush.csv", 1, one));
    assert(one.ticketsServed == 3 && one.totalWait == 30 && one.averageWait == 10.0);
    assert(one.longestWait == 20 && one.longestTicket.name == "Cy");
    assert(one.lastFinish == parseTime("09:30"));

    assert(simulateDay("test_m4_rush.csv", 2, two));
    assert(two.totalWait == 10 && two.longestWait == 10);
    assert(two.lastFinish == parseTime("09:20"));
    std::remove("test_m4_rush.csv");
}

// Students spread out so nobody waits
void testNoWaiting() {
    writeFile("test_m4_spread.csv",
              "arrival,name,category,minutes\n"
              "09:00,Ana,Password,10\n"
              "09:15,Ben,Printer,5\n"
              "09:30,Cy,Wi-Fi,5\n");
    SimResult r;
    assert(simulateDay("test_m4_spread.csv", 1, r));
    assert(r.totalWait == 0 && r.longestWait == 0 && r.averageWait == 0.0);
    assert(r.lastFinish == parseTime("09:35"));
    std::remove("test_m4_spread.csv");
}

// Results for the sample day in data/
void testSampleDay() {
    SimResult one, two;
    assert(simulateDay("data/tickets.csv", 1, one));
    assert(one.ticketsServed == 24 && one.inOrder);
    assert(one.totalWait == 1724 && one.longestWait == 130 && one.longestTicket.id == 24);
    assert(one.lastFinish == parseTime("13:25"));

    assert(simulateDay("data/tickets.csv", 2, two));
    assert(two.totalWait == 119 && two.longestWait == 11 && two.longestTicket.id == 9);
    assert(two.lastFinish == parseTime("11:15"));
}

// Bad agent counts, missing files, unsorted and empty files
void testBadInput() {
    SimResult r;
    assert(!simulateDay("data/tickets.csv", 0, r));
    assert(!simulateDay("no_such_file.csv", 1, r));

    writeFile("test_m4_unsorted.csv",
              "arrival,name,category,minutes\n"
              "09:10,Ana,Password,5\n"
              "09:00,Ben,Printer,5\n");
    assert(simulateDay("test_m4_unsorted.csv", 1, r) && !r.inOrder);
    std::remove("test_m4_unsorted.csv");

    writeFile("test_m4_empty.csv", "arrival,name,category,minutes\n");
    assert(simulateDay("test_m4_empty.csv", 1, r) && r.ticketsServed == 0);
    std::remove("test_m4_empty.csv");
}

int main() {
    testRushAtOpening();
    testNoWaiting();
    testSampleDay();
    testBadInput();
    std::cout << "All M4 tests passed.\n";
    return 0;
}
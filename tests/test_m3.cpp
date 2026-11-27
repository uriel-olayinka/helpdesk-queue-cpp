#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>
#include "HelpDesk.h"

// Adds tickets #1 to #5 arriving from 09:00
void fill(HelpDesk& desk) {
    Ticket t;
    desk.addTicket("Ana", "Password", 10, t, 540);
    desk.addTicket("Ben", "Printer", 5, t, 545);
    desk.addTicket("Cy", "Wi-Fi", 20, t, 550);
    desk.addTicket("Dee", "Wi-Fi", 15, t, 555);
    desk.addTicket("Eve", "Password", 5, t, 560);
}

// Copies the waiting line into a vector so two moments can be compared
std::vector<Ticket> snapshot(const HelpDesk& desk) {
    std::vector<Ticket> out;
    for (int i = 0; i < desk.line().size(); ++i) out.push_back(desk.line().at(i));
    return out;
}

// True if two lines match in every field of every ticket
bool sameLine(const std::vector<Ticket>& a, const std::vector<Ticket>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i].id != b[i].id || a[i].name != b[i].name || a[i].category != b[i].category
            || a[i].minutes != b[i].minutes || a[i].arrival != b[i].arrival)
            return false;
    }
    return true;
}

// Undo of each action type on its own
void testUndoEachType() {
    HelpDesk desk;
    Ticket t;
    Action a;
    assert(!desk.undo(a));
    fill(desk);
    std::vector<Ticket> before = snapshot(desk);

    desk.addTicket("Fay", "Email", 10, t, 565);
    assert(desk.undo(a) && a.type == ActionType::Add);
    assert(sameLine(snapshot(desk), before));

    desk.serveNext(t);
    assert(desk.undo(a) && a.type == ActionType::Serve);
    assert(sameLine(snapshot(desk), before));
    assert(desk.servedTickets().empty());

    desk.cancelTicket(3, t);
    assert(desk.undo(a) && a.type == ActionType::Cancel && a.position == 2);
    assert(sameLine(snapshot(desk), before));
}

// Three undos in a row restore the earlier queue exactly
void testThreeUndos() {
    HelpDesk desk;
    Ticket t;
    Action a;
    fill(desk);
    std::vector<Ticket> before = snapshot(desk);

    desk.cancelTicket(3, t);
    desk.serveNext(t);
    desk.addTicket("Fay", "Email", 10, t, 565);
    assert(t.id == 6);

    assert(desk.undo(a) && desk.undo(a) && desk.undo(a));
    assert(sameLine(snapshot(desk), before));
    assert(desk.servedTickets().empty());
    assert(desk.history().size() == 5);

    desk.addTicket("Fay", "Email", 10, t, 565);
    assert(t.id == 6);
}

// Cancels at the front, rear and middle, then undoes all three
void testUndoCancels() {
    HelpDesk desk;
    Ticket t;
    Action a;
    fill(desk);
    std::vector<Ticket> before = snapshot(desk);

    desk.cancelTicket(1, t);
    desk.cancelTicket(5, t);
    desk.cancelTicket(3, t);
    assert(desk.line().size() == 2);

    assert(desk.undo(a) && desk.undo(a) && desk.undo(a));
    assert(sameLine(snapshot(desk), before));
}

// Saving and loading gives back the same tickets
void testSaveLoad() {
    HelpDesk desk;
    fill(desk);
    assert(desk.saveFile("test_m3_tmp.csv"));

    HelpDesk copy;
    int loaded = 0;
    std::vector<int> bad;
    assert(copy.loadFile("test_m3_tmp.csv", loaded, bad));
    assert(loaded == 5 && bad.empty());
    assert(sameLine(snapshot(copy), snapshot(desk)));
    std::remove("test_m3_tmp.csv");
}

// Bad rows are skipped and reported, and loaded tickets can be undone
void testBadLines() {
    {
        std::ofstream out("test_m3_bad.csv");
        out << "arrival,name,category,minutes\n"
            << "09:00,Ana,Password,10\n"
            << "9:5,Ben,Printer,5\n"
            << "09:10,Cy,Wi-Fi\n"
            << "09:15,Dee,Wi-Fi,abc\n"
            << "25:00,Eve,Password,5\n"
            << "\n"
            << "09:20,Fay,Printer,5\n";
    }
    HelpDesk desk;
    int loaded = 0;
    std::vector<int> bad;
    Action a;
    assert(desk.loadFile("test_m3_bad.csv", loaded, bad));
    assert(loaded == 2);
    assert((bad == std::vector<int>{3, 4, 5, 6}));
    assert(desk.undo(a) && a.ticket.name == "Fay");
    assert(desk.line().size() == 1);
    assert(!desk.loadFile("no_such_file.csv", loaded, bad));
    std::remove("test_m3_bad.csv");
}

// The sample day in data/ loads cleanly
void testSampleDay() {
    HelpDesk desk;
    int loaded = 0;
    std::vector<int> bad;
    assert(desk.loadFile("data/tickets.csv", loaded, bad));
    assert(loaded == 24 && bad.empty());
    assert(desk.line().totalMinutes() == 265);
}

int main() {
    testUndoEachType();
    testThreeUndos();
    testUndoCancels();
    testSaveLoad();
    testBadLines();
    testSampleDay();
    std::cout << "All M3 tests passed.\n";
    return 0;
}
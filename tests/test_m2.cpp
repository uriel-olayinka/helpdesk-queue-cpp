#include <cassert>
#include <iostream>
#include <vector>
#include "HelpDesk.h"

// Adds tickets #1 to #5 to a desk
void fill(HelpDesk& desk) {
    Ticket t;
    desk.addTicket("Ana", "Password", 10, t);
    desk.addTicket("Ben", "Printer", 5, t);
    desk.addTicket("Cy", "Wi-Fi", 20, t);
    desk.addTicket("Dee", "Wi-Fi", 15, t);
    desk.addTicket("Eve", "Password", 5, t);
}

// True if the line holds exactly these ids from front to rear
bool lineIs(const HelpDesk& desk, const std::vector<int>& ids) {
    if (desk.line().size() != static_cast<int>(ids.size())) return false;
    for (int i = 0; i < desk.line().size(); ++i)
        if (desk.line().at(i).id != ids[i]) return false;
    return true;
}

// Ids count up and add logs an action at the rear
void testAdd() {
    HelpDesk desk;
    fill(desk);
    assert(lineIs(desk, {1, 2, 3, 4, 5}));
    assert(desk.line().totalMinutes() == 55);
    Action a;
    assert(desk.history().size() == 5);
    assert(desk.history().peek(a) && a.type == ActionType::Add && a.ticket.id == 5 && a.position == 4);
}

// Serve takes the front, records it, and ids keep counting
void testServe() {
    HelpDesk desk;
    Ticket t;
    assert(!desk.serveNext(t));
    fill(desk);
    assert(desk.serveNext(t) && t.id == 1);
    assert(desk.servedTickets().size() == 1 && desk.servedTickets()[0].id == 1);
    assert(lineIs(desk, {2, 3, 4, 5}));
    desk.addTicket("Fay", "Printer", 5, t);
    assert(t.id == 6);
}

// Search returns the position and the wait in front of it
void testSearch() {
    HelpDesk desk;
    fill(desk);
    assert(desk.positionOfId(3) == 2);
    assert(desk.line().waitBefore(2) == 15);
    assert(desk.positionOfName("Eve") == 4);
    assert(desk.line().waitBefore(4) == 50);
    assert(desk.positionOfId(99) == -1);
    assert(desk.positionOfName("Zed") == -1);
}

// Cancel at the front, middle and rear keeps the others in order
void testCancel() {
    Ticket t;
    Action a;

    HelpDesk front;
    fill(front);
    assert(front.cancelTicket(1, t) && t.id == 1);
    assert(lineIs(front, {2, 3, 4, 5}));
    assert(front.history().peek(a) && a.type == ActionType::Cancel && a.position == 0);

    HelpDesk middle;
    fill(middle);
    assert(middle.cancelTicket(3, t) && t.name == "Cy");
    assert(lineIs(middle, {1, 2, 4, 5}));
    assert(middle.history().peek(a) && a.position == 2);

    HelpDesk rear;
    fill(rear);
    assert(rear.cancelTicket(5, t));
    assert(lineIs(rear, {1, 2, 3, 4}));
    assert(rear.history().peek(a) && a.position == 4);

    assert(!rear.cancelTicket(99, t));
    assert(lineIs(rear, {1, 2, 3, 4}));
    assert(rear.history().size() == 6);

    HelpDesk empty;
    assert(!empty.cancelTicket(1, t));
}

int main() {
    testAdd();
    testServe();
    testSearch();
    testCancel();
    std::cout << "All M2 tests passed.\n";
    return 0;
}
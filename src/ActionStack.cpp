#include "ActionStack.h"

// Creates empty stack with a fixed capacity
ActionStack::ActionStack(int capacity)
    : data(new Action[capacity]), cap(capacity), count(0) {}

// Frees array
ActionStack::~ActionStack() { delete[] data; }

// True when there is nothing to undo
bool ActionStack::isEmpty() const { return count == 0; }

// True when every slot is used
bool ActionStack::isFull() const { return count == cap; }

// Number of stored actions
int ActionStack::size() const { return count; }

// Puts an action on top
bool ActionStack::push(const Action& a) {
    if (isFull()) return false;
    data[count++] = a;
    return true;
}

// Removes the top action and returns it through out
bool ActionStack::pop(Action& out) {
    if (isEmpty()) return false;
    out = data[--count];
    return true;
}

// Looks at the top action without removing it
bool ActionStack::peek(Action& out) const {
    if (isEmpty()) return false;
    out = data[count - 1];
    return true;
}

// Returns how far from the top the newest action for a ticket is (0 = top), or -1
int ActionStack::findByTicketId(int id) const {
    for (int i = count - 1; i >= 0; --i)
        if (data[i].ticket.id == id) return count - 1 - i;
    return -1;
}

// Converts an action type to a label for printing
static const char* actionName(ActionType type) {
    switch (type) {
        case ActionType::Add:    return "ADD";
        case ActionType::Serve:  return "SERVE";
        case ActionType::Cancel: return "CANCEL";
    }
    return "?";
}

// Lists actions from top (most recent) to bottom
void ActionStack::print(std::ostream& out) const {
    if (isEmpty()) {
        out << "(no actions to undo)\n";
        return;
    }
    for (int i = count - 1; i >= 0; --i) {
        out << count - i << ". " << actionName(data[i].type)
            << " ticket #" << data[i].ticket.id << " (" << data[i].ticket.name
            << "), position " << data[i].position + 1 << "\n";
    }
}

// Removes every action
void ActionStack::clear() { count = 0; }
// LinkedList.hpp
// A singly linked list of doubles.
//
// This is a cleaned up version of a data structures lab exercise.
// README.md lists every change from the original and the reason for it.

#ifndef LINKEDLIST_HPP
#define LINKEDLIST_HPP

#include <cmath>
#include <cstddef>
#include <iostream>

struct Listnode {
    double val;
    Listnode* next;

    explicit Listnode(double v) : val(v), next(nullptr) {}
};

class LinkedList {
public:
    LinkedList() : head(nullptr), count(0) {}

    // The class owns raw nodes, so it needs all three of these.
    LinkedList(const LinkedList& other);
    LinkedList& operator=(const LinkedList& other);
    ~LinkedList();

    // Inserts val so that it ends up at index pos.
    // Returns false and leaves the list unchanged if pos < 0 or pos > size().
    bool insertNode(int pos, double val);

    // Index of the first node holding val, or -1 when no node matches.
    // Values are compared with a tolerance, because 0.1 + 0.2 is not 0.3.
    int findNodeByVal(double val, double tolerance = 1e-9) const;

    // Copies the value at pos into out. Returns false when pos is out of range.
    // The old version returned an int, which turned 4.5 into 4 and made a
    // stored -1.0 look exactly like the "not found" answer.
    bool findNodeByPos(int pos, double& out) const;

    // Read only pointer to the node at pos, or nullptr. Const on purpose:
    // callers can look, nobody can rewire the list behind our back.
    const Listnode* nodeAt(int pos) const;

    // Node before node, or nullptr when node is the head, is not in the list,
    // or is nullptr itself.
    const Listnode* getPreviousNode(const Listnode* node) const;

    int size() const { return count; }
    bool empty() const { return head == nullptr; }

    void printList(std::ostream& out = std::cout) const;

private:
    Listnode* head;
    int count;

    void clear();
};

inline LinkedList::LinkedList(const LinkedList& other) : head(nullptr), count(0) {
    for (const Listnode* p = other.head; p != nullptr; p = p->next) {
        insertNode(count, p->val);
    }
}

inline LinkedList& LinkedList::operator=(const LinkedList& other) {
    if (this == &other) {
        return *this;
    }
    clear();
    for (const Listnode* p = other.head; p != nullptr; p = p->next) {
        insertNode(count, p->val);
    }
    return *this;
}

inline LinkedList::~LinkedList() {
    clear();
}

inline void LinkedList::clear() {
    Listnode* p = head;
    while (p != nullptr) {
        Listnode* next = p->next;
        delete p;
        p = next;
    }
    head = nullptr;
    count = 0;
}

inline bool LinkedList::insertNode(int pos, double val) {
    if (pos < 0 || pos > count) {
        return false;
    }

    Listnode* newNode = new Listnode(val);

    if (pos == 0) {
        newNode->next = head;
        head = newNode;
        count++;
        return true;
    }

    Listnode* prev = head;
    for (int i = 0; i < pos - 1; i++) {
        prev = prev->next;
    }
    newNode->next = prev->next;
    prev->next = newNode;
    count++;
    return true;
}

inline int LinkedList::findNodeByVal(double val, double tolerance) const {
    int pos = 0;
    for (const Listnode* p = head; p != nullptr; p = p->next) {
        if (std::fabs(p->val - val) <= tolerance) {
            return pos;
        }
        pos++;
    }
    return -1;
}

inline bool LinkedList::findNodeByPos(int pos, double& out) const {
    if (pos < 0 || pos >= count) {
        return false;
    }

    const Listnode* p = head;
    for (int i = 0; i < pos; i++) {
        p = p->next;
    }
    out = p->val;
    return true;
}

inline const Listnode* LinkedList::nodeAt(int pos) const {
    if (pos < 0 || pos >= count) {
        return nullptr;
    }

    const Listnode* p = head;
    for (int i = 0; i < pos; i++) {
        p = p->next;
    }
    return p;
}

inline const Listnode* LinkedList::getPreviousNode(const Listnode* node) const {
    if (node == nullptr || head == nullptr || head == node) {
        return nullptr;
    }

    for (const Listnode* p = head; p != nullptr; p = p->next) {
        if (p->next == node) {
            return p;
        }
    }
    return nullptr;  // node is not in this list
}

inline void LinkedList::printList(std::ostream& out) const {
    for (const Listnode* p = head; p != nullptr; p = p->next) {
        out << p->val;
        if (p->next != nullptr) {
            out << " -> ";
        }
    }
    out << " -> NULL\n";
}

#endif

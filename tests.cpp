// tests.cpp
// Plain assert style tests for LinkedList. No framework, no dependencies.
// Build: g++ -std=c++17 -Wall -Wextra -o tests tests.cpp && ./tests

#include "LinkedList.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static int checks = 0;
static int failures = 0;

static void check(bool ok, const std::string& what, int line) {
    checks++;
    if (!ok) {
        failures++;
        std::cout << "FAIL  line " << line << ": " << what << "\n";
    }
}

#define CHECK(cond) check((cond), #cond, __LINE__)

// Reads the whole list into a vector so a test can compare order in one line.
static std::vector<double> values(const LinkedList& list) {
    std::vector<double> out;
    for (const Listnode* p = list.nodeAt(0); p != nullptr; p = p->next) {
        out.push_back(p->val);
    }
    return out;
}

static bool sameAs(const LinkedList& list, const std::vector<double>& expected) {
    std::vector<double> actual = values(list);
    if (actual.size() != expected.size()) {
        return false;
    }
    for (size_t i = 0; i < expected.size(); i++) {
        if (std::fabs(actual[i] - expected[i]) > 1e-12) {
            return false;
        }
    }
    return true;
}

static void testInsertPositions() {
    LinkedList list;

    CHECK(list.insertNode(0, 9));          // empty list, head insert
    CHECK(list.insertNode(0, 4));          // head again
    CHECK(list.insertNode(0, 3));
    CHECK(sameAs(list, {3, 4, 9}));
    CHECK(list.size() == 3);

    CHECK(list.insertNode(1, 2));          // middle
    CHECK(sameAs(list, {3, 2, 4, 9}));

    CHECK(list.insertNode(4, 7));          // tail, pos == size
    CHECK(sameAs(list, {3, 2, 4, 9, 7}));
    CHECK(list.size() == 5);
}

static void testInsertOutOfRange() {
    LinkedList list;
    CHECK(list.insertNode(0, 1));

    CHECK(!list.insertNode(5, 99));        // past the end
    CHECK(!list.insertNode(-1, 99));       // negative
    CHECK(sameAs(list, {1}));
    CHECK(list.size() == 1);

    LinkedList empty;
    CHECK(!empty.insertNode(1, 5));        // cannot skip the head
    CHECK(empty.empty());
}

static void testFindByVal() {
    LinkedList list;
    list.insertNode(0, 9);
    list.insertNode(0, 4);
    list.insertNode(0, 3);

    CHECK(list.findNodeByVal(9) == 2);
    CHECK(list.findNodeByVal(3) == 0);
    CHECK(list.findNodeByVal(10) == -1);
    CHECK(list.findNodeByVal(4) == 1);
}

static void testFindByPosDoesNotTruncate() {
    LinkedList list;
    list.insertNode(0, 4.5);
    list.insertNode(1, 2.25);

    double out = 0.0;
    CHECK(list.findNodeByPos(0, out));
    CHECK(std::fabs(out - 4.5) < 1e-12);   // the old int return gave 4 here
    CHECK(list.findNodeByPos(1, out));
    CHECK(std::fabs(out - 2.25) < 1e-12);
}

static void testFindByPosOutOfRange() {
    LinkedList list;
    list.insertNode(0, 1);

    double out = 123.0;
    CHECK(!list.findNodeByPos(1, out));
    CHECK(!list.findNodeByPos(-1, out));
    CHECK(std::fabs(out - 123.0) < 1e-12); // out is untouched on failure
    CHECK(list.nodeAt(1) == nullptr);
}

static void testStoredNegativeOne() {
    // -1.0 is a legal value. It must not be confused with the "not found" index.
    LinkedList list;
    list.insertNode(0, 5);
    list.insertNode(1, -1.0);

    CHECK(list.findNodeByVal(-1.0) == 1);  // found at index 1
    CHECK(list.findNodeByVal(-2.0) == -1); // genuinely missing

    double out = 0.0;
    CHECK(list.findNodeByPos(1, out));
    CHECK(std::fabs(out + 1.0) < 1e-12);   // the value survives as -1.0
}

static void testFloatTolerance() {
    LinkedList list;
    double stored = 0.1 + 0.2;             // 0.30000000000000004
    list.insertNode(0, stored);

    CHECK(list.findNodeByVal(0.3) == 0);   // old == comparison said -1
    CHECK(list.findNodeByVal(0.3, 1e-15) == 0);
    CHECK(list.findNodeByVal(0.31) == -1);
}

static void testPreviousNode() {
    LinkedList list;
    list.insertNode(0, 3);
    list.insertNode(1, 4);
    list.insertNode(2, 5);

    const Listnode* second = list.nodeAt(1);
    const Listnode* third = list.nodeAt(2);

    CHECK(list.getPreviousNode(second) == list.nodeAt(0));
    CHECK(list.getPreviousNode(third) == second);
    CHECK(list.getPreviousNode(list.nodeAt(0)) == nullptr);  // head has no previous
    CHECK(list.getPreviousNode(nullptr) == nullptr);

    LinkedList other;
    other.insertNode(0, 42);
    CHECK(list.getPreviousNode(other.nodeAt(0)) == nullptr); // foreign node
}

static void testCopyAndDestroy() {
    // The old class leaked every node. With a destructor added, a shallow copy
    // would have double freed, so this test exists to keep the Rule of Three honest.
    LinkedList original;
    original.insertNode(0, 1);
    original.insertNode(1, 2);
    original.insertNode(2, 3);

    {
        LinkedList copy(original);
        CHECK(sameAs(copy, {1, 2, 3}));
        CHECK(copy.size() == 3);

        CHECK(copy.insertNode(3, 4));      // touching the copy must not touch the original
        CHECK(sameAs(original, {1, 2, 3}));
    } // copy destroyed here

    CHECK(sameAs(original, {1, 2, 3}));    // original still intact

    LinkedList assigned;
    assigned.insertNode(0, 99);
    assigned = original;
    CHECK(sameAs(assigned, {1, 2, 3}));
    CHECK(assigned.size() == 3);
}

static void testSelfAssignment() {
    LinkedList list;
    list.insertNode(0, 7);
    list.insertNode(1, 8);

    list = list;                            // must not destroy its own nodes
    CHECK(sameAs(list, {7, 8}));
}

static void testEmptyList() {
    LinkedList empty;
    CHECK(empty.empty());
    CHECK(empty.size() == 0);
    CHECK(empty.findNodeByVal(1) == -1);
    CHECK(empty.getPreviousNode(nullptr) == nullptr);

    double out = 0.0;
    CHECK(!empty.findNodeByPos(0, out));

    std::ostringstream printed;
    empty.printList(printed);
    CHECK(printed.str() == " -> NULL\n");
}

static void testPrint() {
    LinkedList list;
    list.insertNode(0, 6);
    list.insertNode(1, 3);
    list.insertNode(2, 9);

    std::ostringstream printed;
    list.printList(printed);
    CHECK(printed.str() == "6 -> 3 -> 9 -> NULL\n");
}

int main() {
    testInsertPositions();
    testInsertOutOfRange();
    testFindByVal();
    testFindByPosDoesNotTruncate();
    testFindByPosOutOfRange();
    testStoredNegativeOne();
    testFloatTolerance();
    testPreviousNode();
    testCopyAndDestroy();
    testSelfAssignment();
    testEmptyList();
    testPrint();

    std::cout << checks - failures << "/" << checks << " checks passed\n";
    if (failures > 0) {
        std::cout << failures << " FAILED\n";
        return 1;
    }
    std::cout << "all tests passed\n";
    return 0;
}

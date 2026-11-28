# Linked List (C++)

A singly linked list of doubles, written for a data structures lab and then cleaned up:
one implementation instead of five copies, the bugs fixed, and a test suite that proves it.

The original lab files are kept in `lab-originals/` so the difference is visible.

## Files

| File | What it is |
| --- | --- |
| `LinkedList.hpp` | The class. Header only, no dependencies. |
| `tests.cpp` | 56 checks, plain asserts, no test framework. |
| `lab-originals/` | The five original `main.cpp` files from the lab. |

## Build and run

```bash
g++ -std=c++17 -Wall -Wextra -o tests tests.cpp
./tests
```

With the address and undefined behaviour sanitizers, which is how I check for leaks and double frees:

```bash
g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined -o tests_asan tests.cpp
./tests_asan
```

Expected output: `56/56 checks passed` then `all tests passed`.

## The class

| Method | Does | Complexity |
| --- | --- | --- |
| `insertNode(pos, val)` | Inserts at index `pos`. Returns false if `pos` is out of range. | O(pos), O(1) at the head |
| `findNodeByVal(val, tol)` | Index of the first match, or -1. | O(n) |
| `findNodeByPos(pos, out)` | Copies the value at `pos` into `out`. Returns false if out of range. | O(pos) |
| `nodeAt(pos)` | Read only pointer to a node, or nullptr. | O(pos) |
| `getPreviousNode(node)` | Node before `node`, or nullptr. | O(n) |
| `size()` / `empty()` | Stored count, not a walk. | O(1) |
| copy, assignment, destructor | Deep copy, full cleanup. | O(n) |

## What changed from the lab version, and why

The lab gave me five files, each a copy of the same class with a different `main()`. Every
problem below was real in that code, not hypothetical.

**1. Five copies became one.** Each file had its own `LinkedList`, so a fix in one never reached
the others. Now there is one class and the tests are the only thing that runs it.

**2. `findNodeByPos` returned an `int` while the list stored `double`.** Storing `4.5` and asking
for position 0 printed `4`. It now returns `bool` and writes the value through a reference, so
nothing is truncated. This is the change I would defend hardest in a review: a return type that
silently loses data is worse than an error.

**3. `-1` was doing two jobs.** It was both the "not found" answer and a value the list could
store, so a list holding `-1.0` was indistinguishable from a failed lookup. The index returning
methods still use `-1` (a real index is never negative, so that is safe), and anything that
returns a value now returns `bool` plus an out parameter instead.

**4. Values were compared with `==`.** `0.1 + 0.2` is not `0.3`, so looking up `0.3` in a list
that held `0.1 + 0.2` reported "not found". `findNodeByVal` now takes a tolerance, default
`1e-9`, and the test covers exactly that case.

**5. There was no destructor.** Every node leaked on every run. Adding a destructor on its own
would have created a worse bug, because the compiler generated copy constructor would copy the
`head` pointer and both objects would try to free the same nodes. So the class now has all three
of the Rule of Three: destructor, copy constructor, assignment operator. The copy tests run under
the address sanitizer to prove it.

**6. `head` was public and nothing was `const`.** Any caller could rewire the list. `head` is
private now, nodes are reachable only through `const` accessors, and the query methods are `const`
so they can be called on a `const LinkedList&`.

**7. There were no tests.** The old `main()` blocks printed numbers and I read them by eye. That
is not a test. `tests.cpp` covers insert at head, middle and tail, out of range positions, both
find methods, the stored `-1.0` case, the float tolerance case, previous node including a node
from a different list, copy and destroy, self assignment, an empty list and the printer.

## Notes on the design

- An out of range `insertNode` changes nothing and returns `false`. The original silently
  returned, which made a failed insert look like a successful one.
- `findNodeByPos` and `nodeAt` reject negative positions rather than walking backwards.
- The tolerance is a parameter, not a constant, because for exact integer values you may want
  to pass `0` and get exact matching.
- I kept the original method names (`insertNode`, `findNodeByVal`, `findNodeByPos`,
  `getPreviousNode`) so the diff against the lab version is easy to read.

## What I would add next

- An iterator, so range based `for` works and the tests stop needing `nodeAt`.
- `removeAt(pos)`, which is the operation the lab never asked for and every real list needs.
- A templated version, once the double version is solid. Doing it now would just hide the
  pointer bugs behind a template.

/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║        std::flat_multiset  (C++23 — Sorted Vector, Duplicates OK)         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is flat_multiset?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Like flat_set, but the same value can appear MANY times
 *  ✔ Stored as a SORTED VECTOR (adaptor over vector<T>)
 *  ✔ Search O(log n), insert / erase O(n)
 *  ✔ Same header:  #include <flat_set>
 *
 *   CONTAINER         STORAGE         DUPLICATES
 *   ────────────────  ──────────────  ──────────
 *   multiset          tree            yes
 *   flat_multiset     sorted vector   yes
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <flat_set>
 *        flat_multiset<type> name;
 *        compile:  g++ -std=c++23 file.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ✔ Same as flat_set (see 23_FlatSet.cpp). Differences:
 *
 *   insert(value)         ─► always inserts (duplicates allowed).
 *   count(value)          ─► how many times the value appears.
 *   erase(value)          ─► removes ALL copies.
 *   erase(iterator)       ─► removes ONE copy.
 *   equal_range(value)    ─► range of all copies.
 *   insert(sorted_equivalent, range) ─► insert already-sorted data fast.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, insert(), count()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_set>
using namespace std;

int main() {

    flat_multiset<int> fm {30, 10, 20, 10};
    fm.insert(10);

    for (int x : fm) cout << x << " ";        // 10 10 10 20 30
    cout << endl;
    cout << fm.count(10) << endl;             // 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  erase() | equal_range()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_set>
#include <iterator>
using namespace std;

int main() {

    flat_multiset<int> fm {5, 5, 5, 8, 9};

    auto [first, last] = fm.equal_range(5);
    cout << distance(first, last) << endl;    // 3

    fm.erase(fm.find(5));                     // one copy
    cout << fm.count(5) << endl;              // 2

    fm.erase(5);                              // all copies
    for (int x : fm) cout << x << " ";        // 8 9

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — median of exam scores
│  ✔ Sorted + random access → the middle element is just begin() + n/2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_set>
using namespace std;

int main() {

    flat_multiset<int> scores {72, 95, 60, 88, 72, 81, 90};

    auto mid = scores.begin() + scores.size() / 2;
    cout << "Median: " << *mid << endl;       // Median: 81
    cout << "Lowest: " << *scores.begin() << endl;    // Lowest: 60

    return 0;
}

/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 std::multiset  (Sorted, Duplicates Allowed)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::multiset?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same as std::set, BUT the same value can appear MANY times
 *  ✔ Always kept SORTED (Red-Black Tree), operations are O(log n)
 *  ✔ Same header as set:  #include <set>
 *
 *        insert 30, 10, 20, 10, 30
 *
 *        set      → { 10, 20, 30 }
 *        multiset → { 10, 10, 20, 30, 30 }
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <set>
 *        multiset<type> name;                     // ascending
 *        multiset<type, greater<type>> name;      // descending
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ All exam scores in sorted order (many students can have same marks)
 *  ✔ Order book prices, a sorted list of ages, running median
 *  ✔ Sliding-window min / max with duplicates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ✔ Same functions as std::set (see 12_Set.cpp). Differences:
 *
 *   insert(value)         ─► always inserts (duplicates allowed). Returns
 *                            only an iterator (no bool).
 *   erase(value)          ─► removes ALL elements equal to value. Returns
 *                            how many were removed.
 *   erase(iterator)       ─► removes only ONE element.
 *   count(value)          ─► returns how many times value appears (can be
 *                            more than 1).
 *   find(value)           ─► iterator to ONE of the matching elements.
 *   equal_range(value)    ─► range [first, last) of ALL matching elements.
 *   lower_bound(value)    ─► first element not less than value.
 *   upper_bound(value)    ─► first element greater than value.
 *   contains / size / empty / clear / swap / merge / extract → like set
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & insert() (duplicates kept)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <functional>
using namespace std;

int main() {

    multiset<int> ms {30, 10, 20, 10, 30};
    for (int x : ms) cout << x << " ";        // 10 10 20 30 30
    cout << endl;

    ms.insert(20);                            // another 20
    for (int x : ms) cout << x << " ";        // 10 10 20 20 30 30
    cout << endl;

    multiset<int, greater<int>> desc {3, 1, 3, 2};
    for (int x : desc) cout << x << " ";      // 3 3 2 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  count() ->  ms.count(value);
│  ✔ How many times the value appears
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    // exam marks of a class
    multiset<int> marks {78, 92, 78, 65, 92, 92, 50};

    cout << marks.count(92) << endl;          // 3
    cout << marks.count(78) << endl;          // 2
    cout << marks.count(100) << endl;         // 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  erase(value) vs erase(iterator)
│  ✔ erase(value)    → removes ALL copies
│  ✔ erase(find(v))  → removes only ONE copy
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    multiset<int> a {5, 5, 5, 7};
    a.erase(5);                               // all 5s gone
    for (int x : a) cout << x << " ";         // 7
    cout << endl;

    multiset<int> b {5, 5, 5, 7};
    b.erase(b.find(5));                       // just one 5 gone
    for (int x : b) cout << x << " ";         // 5 5 7

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  equal_range() ->  auto [first, last] = ms.equal_range(value);
│  ✔ Gives ALL elements equal to value as a range
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <iterator>
using namespace std;

int main() {

    multiset<int> ms {10, 20, 20, 20, 30};

    auto [first, last] = ms.equal_range(20);
    for (auto it = first; it != last; ++it) cout << *it << " ";   // 20 20 20
    cout << endl;
    cout << distance(first, last) << endl;    // 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  lower_bound() | upper_bound()
│  ✔ Count values in a range [low, high]:
│        distance(lower_bound(low), upper_bound(high))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <iterator>
using namespace std;

int main() {

    // ages of customers
    multiset<int> ages {18, 22, 25, 25, 31, 40, 45, 60};

    auto from = ages.lower_bound(20);         // first age >= 20
    auto to   = ages.upper_bound(40);         // first age >  40
    cout << distance(from, to) << endl;       // 5   (aged 20 to 40)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — live min / max of prices
│  ✔ begin() = smallest, prev(end()) = largest, always up to date
│  ✔ When a price is cancelled, erase ONE copy
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <iterator>
using namespace std;

int main() {

    multiset<int> bids {105, 100, 110, 100};

    cout << *bids.begin() << " " << *prev(bids.end()) << endl;    // 100 110

    bids.erase(bids.find(110));               // highest bid cancelled
    bids.insert(102);
    cout << *bids.begin() << " " << *prev(bids.end()) << endl;    // 100 105

    return 0;
}

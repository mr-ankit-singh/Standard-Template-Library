/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 std::flat_set  (C++23 — Sorted Vector Set)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is flat_set?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same idea as std::set: UNIQUE elements, always SORTED
 *  ✔ BUT stored in a sorted VECTOR (one contiguous block), not a tree
 *  ✔ A CONTAINER ADAPTOR — uses vector<T> inside by default
 *  ✔ Search is O(log n) (binary search) and very cache-friendly → fast
 *  ✔ Insert / erase are O(n) — elements must shift (like vector)
 *
 *        set (tree, nodes scattered)     flat_set (one sorted array)
 *
 *               20                       ┌────┬────┬────┬────┐
 *              /  \                      │ 10 │ 20 │ 30 │ 40 │
 *            10    30                    └────┴────┴────┴────┘
 *                    \
 *                     40
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <flat_set>
 *        flat_set<type> name;
 *        flat_set<type, greater<type>> name;      // descending
 *        compile:  g++ -std=c++23 file.cpp
 *
 *  set  vs  flat_set
 *  ────────────────────────────────────────────────────────────────────────────
 *   POINT               set                  flat_set
 *   ──────────────────  ───────────────────  ─────────────────────────
 *   Storage             tree nodes           sorted vector
 *   find                O(log n)             O(log n), faster in practice
 *   insert / erase      O(log n)             O(n)  (shifting)
 *   Memory              more (pointers)      less
 *   Iterators stable    YES                  NO (insert can move items)
 *
 *  ✔ Build once, search MANY times → flat_set
 *  ✔ Lots of inserts / erases → set
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   MODIFIERS
 *   ─────────
 *   insert(value)         ─► Inserts an element in sorted place (ignored if
 *                            already there).
 *   insert(sorted_unique, ─► Inserts a range that is ALREADY sorted and
 *          range)            unique — faster.
 *   emplace(args)         ─► Constructs an element in place.
 *   erase(value)          ─► Removes an element.
 *   clear() / swap()      ─► Remove all / exchange contents.
 *   extract()             ─► Moves out the inner vector (set becomes empty).
 *   replace(vec)          ─► Puts a sorted, unique vector inside directly.
 *
 *   LOOKUP
 *   ──────
 *   find / contains / count            ─► same as set.
 *   lower_bound / upper_bound / equal_range ─► same as set.
 *
 *   CAPACITY / ACCESS
 *   ─────────────────
 *   empty() / size()      ─► Is it empty? / number of elements.
 *   begin() / end()       ─► random-access iterators (it + 2 works).
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, insert(), traverse
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_set>
#include <functional>
using namespace std;

int main() {

    flat_set<int> fs {30, 10, 20, 10};        // sorted + unique
    for (int x : fs) cout << x << " ";        // 10 20 30
    cout << endl;

    fs.insert(25);
    fs.insert(10);                            // ignored
    for (int x : fs) cout << x << " ";        // 10 20 25 30
    cout << endl;

    flat_set<int, greater<int>> desc {1, 3, 2};
    for (int x : desc) cout << x << " ";      // 3 2 1
    cout << endl;

    cout << *(fs.begin() + 2) << endl;        // 25   (random access!)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  find() | contains() | count() | lower_bound()
│  ✔ Binary search on a sorted array — very fast lookups
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_set>
using namespace std;

int main() {

    flat_set<int> fs {10, 20, 30, 40};

    cout << boolalpha << fs.contains(30) << endl;     // true
    cout << fs.count(99) << endl;             // 0
    cout << *fs.find(20) << endl;             // 20
    cout << *fs.lower_bound(25) << endl;      // 30
    cout << *fs.upper_bound(30) << endl;      // 40

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  erase() | size() | clear()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_set>
using namespace std;

int main() {

    flat_set<int> fs {10, 20, 30, 40};

    fs.erase(20);
    for (int x : fs) cout << x << " ";        // 10 30 40
    cout << endl;
    cout << fs.size() << endl;                // 3

    fs.clear();
    cout << fs.empty() << endl;               // 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Build from a vector | extract() | replace()
│  ✔ Pass a vector → it is sorted and duplicates removed
│  ✔ sorted_unique tag → "trust me, already sorted" → no sorting work
│  ✔ extract() gives the inner vector back (no copy)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_set>
#include <vector>
using namespace std;

int main() {

    vector<int> raw {5, 3, 5, 1};
    flat_set<int> fs(raw);
    for (int x : fs) cout << x << " ";        // 1 3 5
    cout << endl;

    flat_set<int> fast(sorted_unique, vector<int>{2, 4, 6});
    cout << fast.size() << endl;              // 3

    vector<int> inner = move(fs).extract();   // take the vector out
    cout << inner.size() << " " << inner[2] << endl;  // 3 5

    fast.replace(vector<int>{7, 8});          // put new sorted data in
    for (int x : fast) cout << x << " ";      // 7 8

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — allowed country codes (build once, check often)
│  ✔ Small, fixed lookup table → flat_set is faster and lighter than set
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_set>
#include <string>
using namespace std;

int main() {

    const flat_set<string> allowed {"IN", "US", "UK", "JP", "DE"};

    for (string c : {"IN", "CN", "JP"})
        cout << c << (allowed.contains(c) ? " ok" : " blocked") << endl;
    // IN ok
    // CN blocked
    // JP ok

    return 0;
}

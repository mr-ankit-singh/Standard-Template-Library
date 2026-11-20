/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               std::unordered_set  (Hash Set — Unique, Fast)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is unordered_set?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A collection of UNIQUE elements (like set)
 *  ✔ NOT sorted — elements are placed using a HASH function
 *  ✔ insert / erase / find are O(1) on AVERAGE  (set is O(log n))
 *  ✔ Order of elements is unpredictable (can even change after insert)
 *
 *        hash(x) decides the "bucket" where x goes:
 *
 *        bucket 0 │ 20 │
 *        bucket 1 │ 41 │ → │ 1 │        (two values in same bucket
 *        bucket 2 │    │                  = "collision")
 *        bucket 3 │ 13 │
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <unordered_set>
 *        unordered_set<type> name;
 *
 *  set  vs  unordered_set
 *  ────────────────────────────────────────────────────────────────────────────
 *   POINT              set                unordered_set
 *   ─────────────────  ─────────────────  ──────────────────────
 *   Order              sorted             no order
 *   find / insert      O(log n)           O(1) avg, O(n) worst
 *   lower_bound        YES                NO
 *   Needs              operator<          hash + operator==
 *
 *  ✔ Need sorted order / ranges → set.   Only fast lookup → unordered_set
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   MODIFIERS
 *   ─────────
 *   insert(value)         ─► Inserts an element (ignored if already there).
 *   emplace(args)         ─► Constructs an element in place.
 *   insert_range(range)   ─► Inserts a range of elements (C++23).
 *   erase(value)          ─► Removes an element from the set.
 *   clear()               ─► Removes all elements.
 *   swap(other)           ─► Exchanges the contents.
 *   extract / merge       ─► Take out a node / move elements from another.
 *
 *   LOOKUP
 *   ──────
 *   find(value)           ─► Returns an iterator to the element if found,
 *                            otherwise returns end().
 *   contains(value)       ─► Returns true if the value is present (C++20).
 *   count(value)          ─► Returns 0 or 1.
 *
 *   CAPACITY
 *   ────────
 *   empty() / size()      ─► Is it empty? / number of elements.
 *
 *   HASH / BUCKETS
 *   ──────────────
 *   bucket_count()        ─► Number of buckets.
 *   load_factor()         ─► Average elements per bucket (size / buckets).
 *   max_load_factor()     ─► Limit; above it the table grows (default 1.0).
 *   rehash(n)             ─► Sets at least n buckets.
 *   reserve(n)            ─► Makes room for n elements without rehashing.
 *   bucket(value)         ─► Which bucket a value is in.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, insert(), traverse
│  ✔ Duplicates are ignored, order is NOT sorted
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
#include <string>
using namespace std;

int main() {

    unordered_set<int> us {30, 10, 20, 10};
    cout << us.size() << endl;                // 3   (10 stored once)

    for (int x : us) cout << x << " ";        // e.g. 20 10 30  (any order)
    cout << endl;

    auto [it, added] = us.insert(10);
    cout << added << endl;                    // 0   (already there)

    us.emplace(40);
    cout << us.size() << endl;                // 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  find() | contains() | count()
│  ✔ The main reason to use unordered_set: very fast "is it there?"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
#include <string>
using namespace std;

int main() {

    unordered_set<string> banned {"spam", "scam", "fake"};

    cout << boolalpha;
    cout << banned.contains("scam") << endl;  // true
    cout << banned.count("hello") << endl;    // 0

    auto it = banned.find("fake");
    if (it != banned.end()) cout << "found " << *it << endl;  // found fake

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  erase() | clear() | empty()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
using namespace std;

int main() {

    unordered_set<int> us {1, 2, 3, 4};

    cout << us.erase(3) << endl;              // 1   (removed)
    cout << us.erase(9) << endl;              // 0   (not there)
    cout << us.size() << endl;                // 3

    erase_if(us, [](int x) { return x % 2 == 0; });   // C++20
    cout << us.size() << endl;                // 1   (only 1 left)

    us.clear();
    cout << us.empty() << endl;               // 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Buckets — bucket_count() | load_factor() | reserve()
│  ✔ When load_factor > max_load_factor, the table grows (rehash)
│  ✔ reserve(n) up front → no rehash while inserting n items
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
using namespace std;

int main() {

    unordered_set<int> us;
    us.reserve(1000);
    cout << (us.bucket_count() >= 1000) << endl;  // 1

    for (int i = 0; i < 500; i++) us.insert(i);
    cout << us.size() << endl;                // 500
    cout << (us.load_factor() <= us.max_load_factor()) << endl;   // 1
    cout << us.max_load_factor() << endl;     // 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Custom type — write your own hash
│  ✔ For your own struct you must give: a hash function + operator==
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
#include <string>
#include <functional>
using namespace std;

struct Point {
    int x, y;
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

struct PointHash {
    size_t operator()(const Point& p) const {
        return hash<int>()(p.x) ^ (hash<int>()(p.y) << 1);
    }
};

int main() {

    // cells already visited in a game map
    unordered_set<Point, PointHash> visited;
    visited.insert({1, 2});
    visited.insert({3, 4});
    visited.insert({1, 2});                   // duplicate

    cout << visited.size() << endl;           // 2
    cout << visited.contains({3, 4}) << endl; // 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — find duplicates / first repeated item
│  ✔ Classic O(n) trick: remember what you have SEEN
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<string> logins {"ravi", "neha", "amit", "neha", "ravi"};

    unordered_set<string> seen;
    for (const string& u : logins) {
        if (seen.contains(u)) {
            cout << "First repeat login: " << u << endl;  // First repeat login: neha
            break;
        }
        seen.insert(u);
    }

    // two-sum: is there a pair adding up to 10?
    vector<int> nums {3, 8, 4, 6};
    unordered_set<int> s;
    for (int n : nums) {
        if (s.contains(10 - n)) {
            cout << 10 - n << " + " << n << endl;     // 4 + 6
            break;
        }
        s.insert(n);
    }

    return 0;
}

/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     std::set  (Sorted Unique Elements)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::set?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A collection of UNIQUE elements — duplicates are ignored
 *  ✔ Elements are always kept in SORTED order (ascending by default)
 *  ✔ Implemented as a balanced binary search tree (Red-Black Tree)
 *  ✔ insert / erase / find are all O(log n)
 *  ✔ Elements can NOT be changed in place (it would break the order)
 *    → erase the old one and insert the new one
 *  ✔ No index: s[0] does NOT work
 *
 *        insert 30, 10, 20, 10
 *
 *                 20
 *                /  \             set = {10, 20, 30}
 *              10    30           (10 added once only)
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <set>
 *        set<type> name;                          // ascending
 *        set<type, greater<type>> name;           // descending
 *        set<type, MyCompare> name;               // custom order
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Unique visitors / unique tags / remove duplicates
 *  ✔ Always-sorted leaderboard or list of names
 *  ✔ "Find the nearest value" (lower_bound) — e.g. nearest bus time
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   MODIFIERS
 *   ─────────
 *   insert(value)         ─► Inserts an element into the set.
 *   insert_range(range)   ─► Inserts a range of elements into the set.
 *   emplace(value)        ─► Constructs an element in place in the set.
 *   emplace_hint(pos, v)  ─► Constructs an element in place at the
 *                            specified position.
 *   erase(value)          ─► Removes an element from the set.
 *   clear()               ─► Removes all elements from the set.
 *   swap(other_set)       ─► Exchanges the contents of this set with another
 *                            set of the same type.
 *   extract(value)        ─► Removes and returns the element from the set.
 *   merge(other_set)      ─► Merges another set into this set.
 *
 *   LOOKUP
 *   ──────
 *   find(value)           ─► Returns an iterator to the element if found,
 *                            otherwise returns end().
 *   contains(value)       ─► Returns true if the set contains the value,
 *                            false otherwise.
 *   count(value)          ─► Returns the number of occurrences of the value
 *                            in the set (0 or 1).
 *   equal_range(value)    ─► Returns a pair of iterators representing the
 *                            range of elements equal to the value.
 *   lower_bound(value)    ─► Returns an iterator to the first element not
 *                            less than the value.
 *   upper_bound(value)    ─► Returns an iterator to the first element
 *                            greater than the value.
 *
 *   CAPACITY
 *   ────────
 *   empty()               ─► Returns true if the set is empty, false
 *                            otherwise.
 *   size()                ─► Returns the number of elements in the set.
 *
 *   ITERATORS
 *   ─────────
 *   begin() / end()       ─► returns an iterator to the beginning / end.
 *   rbegin() / rend()     ─► returns a reverse iterator to the beginning /
 *                            end.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  lower_bound  vs  upper_bound                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        set = { 10, 20, 30, 40 }
 *
 *        lower_bound(20) → 20     (first element  >= 20)
 *        upper_bound(20) → 30     (first element  >  20)
 *        lower_bound(25) → 30     (25 not there → next bigger)
 *        upper_bound(40) → end()  (nothing bigger)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, initialize, traverse
│  ✔ Duplicates are removed and values come out SORTED
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <vector>
#include <functional>
using namespace std;

int main() {

    set<int> s1 {30, 10, 20, 10, 30};         // duplicates ignored
    for (int x : s1) cout << x << " ";        // 10 20 30
    cout << endl;

    vector<int> v {5, 1, 5, 3};
    set<int> s2(v.begin(), v.end());          // from a vector
    for (int x : s2) cout << x << " ";        // 1 3 5
    cout << endl;

    set<int, greater<int>> s3 {30, 10, 20};   // descending
    for (int x : s3) cout << x << " ";        // 30 20 10
    cout << endl;

    for (auto it = s1.rbegin(); it != s1.rend(); ++it)
        cout << *it << " ";                   // 30 20 10

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert() ->  s.insert(value);
│  ✔ Adds value in its sorted place. Already there → nothing happens
│  ✔ Returns pair<iterator, bool> → .second is true if it was added
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <string>
using namespace std;

int main() {

    set<int> s;
    s.insert(10);
    s.insert(20);
    s.insert(10);                             // duplicate, ignored
    for (int x : s) cout << x << " ";         // 10 20
    cout << endl;

    // username sign-up: must be unique
    set<string> users {"ravi", "neha"};
    auto [it, added] = users.insert("ravi");
    cout << (added ? "account created" : "username taken") << endl;  // username taken

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert_range()  (C++23) ->  s.insert_range(container);
│  ✔ Inserts every element of a range (duplicates ignored)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <vector>
using namespace std;

int main() {

    set<int> s {10};
    vector<int> vec = {30, 40, 50, 30};
    s.insert_range(vec);

    for (int x : s) cout << x << " ";         // 10 30 40 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace() | emplace_hint() ->  s.emplace(args...);
│                                 s.emplace_hint(position, args...);
│  ✔ Build the element in place
│  ✔ hint = "it probably goes near here" → faster if the hint is right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s;
    s.emplace(20);
    s.emplace(10);
    for (int x : s) cout << x << " ";         // 10 20
    cout << endl;

    // adding already-sorted data: hint = end()
    set<int> ids;
    for (int i = 1; i <= 5; i++) ids.emplace_hint(ids.end(), i * 100);
    for (int x : ids) cout << x << " ";       // 100 200 300 400 500

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  erase() ->  s.erase(value);           // by value (returns 0 or 1)
│              s.erase(iterator);        // by position
│              s.erase(first, last);     // a range
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s {10, 20, 30, 40, 50};

    s.erase(10);                              // by value
    for (int x : s) cout << x << " ";         // 20 30 40 50
    cout << endl;

    s.erase(s.begin());                       // smallest
    for (int x : s) cout << x << " ";         // 30 40 50
    cout << endl;

    s.erase(s.find(40), s.end());             // 40 and everything after
    for (int x : s) cout << x << " ";         // 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  clear() | swap() ->  s.clear();      s1.swap(s2);
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s1 {10}, s2 {20, 30};

    s1.swap(s2);
    for (int x : s1) cout << x << " ";        // 20 30
    cout << endl;
    for (int x : s2) cout << x << " ";        // 10
    cout << endl;

    s1.clear();
    cout << s1.size() << endl;                // 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  extract()  (C++17) ->  auto node = s.extract(value);
│  ✔ Takes the element OUT of the set as a "node" (no copy)
│  ✔ The only way to CHANGE a set element: extract → edit → insert
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s {10, 20, 30};

    auto node = s.extract(10);
    cout << node.value() << endl;             // 10
    for (int x : s) cout << x << " ";         // 20 30
    cout << endl;

    node.value() = 25;                        // change it
    s.insert(move(node));                     // put it back
    for (int x : s) cout << x << " ";         // 20 25 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  merge()  (C++17) ->  s1.merge(s2);
│  ✔ Moves elements from s2 into s1
│  ✔ Elements already in s1 STAY in s2 (duplicates are not moved)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <string>
using namespace std;

int main() {

    set<int> s1 {10, 20}, s2 {20, 30};
    s1.merge(s2);
    for (int x : s1) cout << x << " ";        // 10 20 30
    cout << endl;
    for (int x : s2) cout << x << " ";        // 20   (duplicate left behind)
    cout << endl;

    // combine skills from two resumes
    set<string> a {"C++", "SQL"}, b {"Git", "C++"};
    a.merge(b);
    for (const string& k : a) cout << k << " ";   // C++ Git SQL

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find() ->  auto it = s.find(value);
│  ✔ Iterator to the element, or end() if not found,  O(log n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s {10, 20, 30};

    auto it = s.find(20);
    if (it != s.end()) cout << "Found: " << *it << endl;  // Found: 20

    if (s.find(99) == s.end()) cout << "99 not found" << endl;    // 99 not found

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  contains()  (C++20) ->  s.contains(value);
│  ✔ Simple true / false check — easier than find() != end()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <string>
using namespace std;

int main() {

    set<int> s {10, 20};
    cout << boolalpha << s.contains(10) << endl;  // true

    // blocked websites
    set<string> blocked {"spam.com", "virus.net"};
    string site = "virus.net";
    if (blocked.contains(site)) cout << "Access denied" << endl;  // Access denied

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  count() ->  s.count(value);
│  ✔ In a set it is always 0 or 1 (no duplicates)
│  ✔ Was the usual "is it there?" check before contains()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s {10, 20, 30, 30, 40};

    cout << s.count(10) << endl;              // 1
    cout << s.count(30) << endl;              // 1   (stored once)
    cout << s.count(99) << endl;              // 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  equal_range() ->  auto [first, last] = s.equal_range(value);
│  ✔ Returns {lower_bound(value), upper_bound(value)}
│  ✔ In a set the range holds 0 or 1 element (more useful in multiset)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s {10, 20, 30};

    auto range = s.equal_range(20);
    cout << *range.first << endl;             // 20   (first >= 20)
    cout << *range.second << endl;            // 30   (first >  20)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  lower_bound() | upper_bound() ->  s.lower_bound(x);    // first element >= x
│                                    s.upper_bound(x);    // first element >  x
│  ✔ Both O(log n). Return end() if nothing qualifies.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s {10, 20, 30, 40};

    cout << *s.lower_bound(20) << endl;       // 20
    cout << *s.upper_bound(20) << endl;       // 30
    cout << *s.lower_bound(25) << endl;       // 30

    // next bus after 9:20 (times in minutes from midnight)
    set<int> bus {540, 555, 570, 600};        // 9:00 9:15 9:30 10:00
    auto next = bus.lower_bound(560);         // 9:20
    if (next != bus.end())
        cout << "Next bus at " << *next / 60 << ":" << *next % 60 << endl;
    // Next bus at 9:30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() | size() ->  s.empty();      s.size();
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <string>
using namespace std;

int main() {

    set<int> s;
    cout << s.empty() << endl;                // 1

    s.insert(10);
    s.insert(20);
    cout << s.empty() << endl;                // 0
    cout << s.size() << endl;                 // 2

    // unique visitors on a website today
    set<string> visitors;
    for (string ip : {"1.1.1.1", "2.2.2.2", "1.1.1.1", "3.3.3.3"})
        visitors.insert(ip);
    cout << "Unique visitors: " << visitors.size() << endl;   // Unique visitors: 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Custom order (comparator) with objects
│  ✔ Tell the set how to compare: struct with operator() or a lambda
│  ✔ Two items that compare "equal" count as duplicates
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <string>
using namespace std;

struct Product {
    string name;
    int price;
};

struct ByPrice {
    bool operator()(const Product& a, const Product& b) const {
        return a.price < b.price;
    }
};

int main() {

    // product list sorted by price (cheap → costly)
    set<Product, ByPrice> shop;
    shop.insert({"Mouse", 499});
    shop.insert({"Keyboard", 999});
    shop.insert({"Cable", 199});

    for (const Product& p : shop) cout << p.name << " ";  // Cable Mouse Keyboard

    return 0;
}

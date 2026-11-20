/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    std::map  (Sorted Key → Value Pairs)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::map?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A collection of KEY → VALUE pairs, where each key is UNIQUE
 *  ✔ Keys are always kept in SORTED order
 *  ✔ Implemented as a balanced binary search tree (Red-Black Tree)
 *  ✔ Find / insert / erase by key → O(log n)
 *  ✔ Each element is a pair<const Key, Value>
 *        it->first  = key   (can NOT be changed)
 *        it->second = value (can be changed)
 *
 *        map<string, int> marks;
 *
 *          KEY          VALUE
 *        ┌──────────┬────────┐
 *        │ "Amit"   │   72   │     ← sorted by key
 *        │ "Neha"   │   95   │
 *        │ "Ravi"   │   88   │
 *        └──────────┴────────┘
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <map>
 *        map<key_type, value_type> name;                  // ascending keys
 *        map<key_type, value_type, greater<key_type>> m;  // descending keys
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Phone book (name → number),  student → marks
 *  ✔ Word frequency count,  product id → stock
 *  ✔ Anything you need to look up BY A KEY and keep sorted
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ELEMENT ACCESS
 *   ──────────────
 *   m[key]                ─► Access value by key. If key is missing, it is
 *                            INSERTED with a default value.
 *   at(key)               ─► Access value by key with bounds checking
 *                            (throws out_of_range if missing).
 *
 *   MODIFIERS
 *   ─────────
 *   insert({key, value})  ─► Inserts a key-value pair into the map.
 *   insert_range(range)   ─► Inserts a range of key-value pairs into the map.
 *   insert_or_assign(k,v) ─► Inserts the pair, or updates the value if the
 *                            key already exists (C++17).
 *   emplace(key, value)   ─► Constructs a key-value pair in place in the
 *                            map.
 *   emplace_hint(pos,k,v) ─► Constructs a key-value pair in place at the
 *                            specified position.
 *   try_emplace(k, args)  ─► Inserts only if the key does not exist yet
 *                            (C++17).
 *   erase(key)            ─► Removes the key-value pair with the specified
 *                            key from the map.
 *   clear()               ─► Removes all elements from the map.
 *   swap(other_map)       ─► Exchanges the contents of this map with another
 *                            map of the same type.
 *   extract(key)          ─► Removes and returns the node (C++17).
 *   merge(other_map)      ─► Moves elements from another map (C++17).
 *
 *   LOOKUP
 *   ──────
 *   find(key)             ─► Returns an iterator to the key-value pair if
 *                            found, otherwise returns end().
 *   contains(key)         ─► Returns true if the map contains the key, false
 *                            otherwise.
 *   count(key)            ─► Returns the number of occurrences of the key in
 *                            the map (0 or 1).
 *   equal_range(key)      ─► Returns a pair of iterators representing the
 *                            range of elements equal to the key.
 *   lower_bound(key)      ─► Returns an iterator to the first element not
 *                            less than the key.
 *   upper_bound(key)      ─► Returns an iterator to the first element
 *                            greater than the key.
 *
 *   CAPACITY
 *   ────────
 *   empty()               ─► Returns true if the map is empty, false
 *                            otherwise.
 *   size()                ─► Returns the number of elements in the map.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  4 WAYS TO ADD — which one to use?                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   WAY                      KEY NOT THERE      KEY ALREADY THERE
 *   ───────────────────────  ─────────────────  ─────────────────────
 *   m[k] = v                 adds               OVERWRITES value
 *   m.insert({k, v})         adds               does nothing
 *   m.insert_or_assign(k,v)  adds               OVERWRITES value
 *   m.try_emplace(k, v)      adds               does nothing
 *
 *  ⚠ Just READING m[k] for a missing key ADDS that key (value 0 / "").
 *    To only check, use contains() / find().
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, initialize, traverse
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
#include <functional>
using namespace std;

int main() {

    map<string, int> marks {{"Ravi", 88}, {"Amit", 72}, {"Neha", 95}};

    // range-for with pair
    for (const auto& p : marks)
        cout << p.first << "=" << p.second << " ";    // Amit=72 Neha=95 Ravi=88
    cout << endl;

    // structured binding (C++17) — cleaner
    for (const auto& [name, m] : marks)
        cout << name << " ";                  // Amit Neha Ravi
    cout << endl;

    // iterator
    for (auto it = marks.begin(); it != marks.end(); ++it)
        cout << it->second << " ";            // 72 95 88
    cout << endl;

    // descending keys
    map<int, string, greater<int>> rank {{1, "Gold"}, {3, "Bronze"}, {2, "Silver"}};
    for (const auto& [k, v] : rank) cout << k << ":" << v << " ";  // 3:Bronze 2:Silver 1:Gold

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  operator [ ] ->  m[key] = value;      cout << m[key];
│  ✔ Add a new pair OR change the value of an existing key
│  ⚠ Missing key on READ → it gets added with default value (0, "")
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<string, int> stock;
    stock["pen"] = 50;                        // add
    stock["book"] = 20;
    stock["pen"] = 45;                        // update
    cout << stock["pen"] << endl;             // 45

    cout << stock["eraser"] << endl;          // 0   (just got ADDED!)
    cout << stock.size() << endl;             // 3

    // word frequency counter
    map<string, int> freq;
    for (string w : {"to", "be", "or", "not", "to", "be"}) freq[w]++;
    for (const auto& [w, c] : freq) cout << w << ":" << c << " ";  // be:2 not:1 or:1 to:2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  at() ->  m.at(key);
│  ✔ Read / change the value. Missing key → throws out_of_range
│  ✔ Never adds a key by mistake (safer than [] for reading)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
#include <stdexcept>
using namespace std;

int main() {

    map<string, string> phone {{"Ravi", "98765"}, {"Neha", "91234"}};

    cout << phone.at("Ravi") << endl;         // 98765
    phone.at("Neha") = "90000";
    cout << phone.at("Neha") << endl;         // 90000

    try {
        phone.at("Karan");
    } catch (const out_of_range&) {
        cout << "Contact not found" << endl;  // Contact not found
    }
    cout << phone.size() << endl;             // 2   (nothing added)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert() ->  m.insert({key, value});
│  ✔ Adds the pair only if the key is NOT already there
│  ✔ Returns pair<iterator, bool> → .second tells if it was added
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<int, string> m;
    m.insert({1, "One"});
    m.insert({2, "Two"});
    m.insert({1, "Uno"});                     // key 1 exists → ignored
    for (const auto& [k, v] : m) cout << k << ":" << v << " ";    // 1:One 2:Two
    cout << endl;

    auto [it, ok] = m.insert({3, "Three"});
    cout << ok << " " << it->second << endl;  // 1 Three

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert_range()  (C++23) ->  m.insert_range(container_of_pairs);
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <utility>
using namespace std;

int main() {

    map<int, string> m {{1, "One"}};
    vector<pair<int, string>> vec = {{3, "Three"}, {4, "Four"}};
    m.insert_range(vec);

    for (const auto& [k, v] : m) cout << k << ":" << v << " ";    // 1:One 3:Three 4:Four

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert_or_assign()  (C++17) ->  m.insert_or_assign(key, value);
│  ✔ New key → add.  Existing key → update the value.
│  ✔ Like m[key] = value, but also tells you which one happened
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<string, double> price {{"milk", 30}};

    auto [it1, added1] = price.insert_or_assign("milk", 32);
    auto [it2, added2] = price.insert_or_assign("bread", 45);

    cout << added1 << " " << price["milk"] << endl;   // 0 32   (updated)
    cout << added2 << " " << price["bread"] << endl;  // 1 45   (added)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace() | emplace_hint() | try_emplace() ->
│      m.emplace(key, value);
│      m.emplace_hint(position, key, value);
│      m.try_emplace(key, value_args...);      // C++17
│  ✔ Build the pair in place
│  ✔ try_emplace does NOTHING (not even build the value) if key exists
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<int, string> m;
    m.emplace(1, "One");
    m.emplace(2, "Two");
    for (const auto& [k, v] : m) cout << k << ":" << v << " ";    // 1:One 2:Two
    cout << endl;

    auto it = m.emplace_hint(m.end(), 3, "Three");
    cout << it->first << ":" << it->second << endl;   // 3:Three

    m.try_emplace(1, "Uno");                  // key 1 exists → skipped
    m.try_emplace(4, 3, '!');                 // value = string(3, '!')
    cout << m[1] << " " << m[4] << endl;      // One !!!

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  erase() ->  m.erase(key);          // returns 0 or 1
│              m.erase(iterator);
│              m.erase(first, last);
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<int, string> m {{1, "One"}, {2, "Two"}, {3, "Three"}, {4, "Four"}};

    m.erase(1);                               // by key
    for (const auto& [k, v] : m) cout << k << " ";    // 2 3 4
    cout << endl;

    m.erase(m.find(3), m.end());              // 3 and after
    for (const auto& [k, v] : m) cout << k << " ";    // 2
    cout << endl;

    // remove all out-of-stock items (C++20 erase_if)
    map<string, int> stock {{"pen", 0}, {"book", 5}, {"bag", 0}};
    erase_if(stock, [](const auto& p) { return p.second == 0; });
    for (const auto& [k, v] : stock) cout << k << " ";    // book

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  clear() | swap() ->  m.clear();      m1.swap(m2);
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<int, string> m1 {{1, "One"}}, m2 {{2, "Two"}, {3, "Three"}};

    m1.swap(m2);
    cout << m1.size() << " " << m2.size() << endl;    // 2 1
    cout << m1.begin()->second << endl;       // Two

    m1.clear();
    cout << m1.size() << endl;                // 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  extract() | merge()  (C++17) ->  auto node = m.extract(key);
│                                   m1.merge(m2);
│  ✔ extract → take a node out; you can even CHANGE its key, then insert
│  ✔ merge   → move pairs from m2 (keys already in m1 stay in m2)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<string, int> emp {{"rahul", 101}, {"sneha", 102}};

    auto node = emp.extract("rahul");         // fix a typo in a key
    node.key() = "Rahul";
    emp.insert(move(node));
    for (const auto& [k, v] : emp) cout << k << ":" << v << " ";  // Rahul:101 sneha:102
    cout << endl;

    map<int, string> a {{1, "A"}}, b {{1, "X"}, {2, "B"}};
    a.merge(b);
    for (const auto& [k, v] : a) cout << k << v << " ";   // 1A 2B
    cout << endl;
    for (const auto& [k, v] : b) cout << k << v << " ";   // 1X  (duplicate stays)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find() ->  auto it = m.find(key);
│  ✔ Iterator to the pair, or end() if not found
│  ✔ Use it when you want to READ without adding
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<string, double> rate {{"USD", 83.2}, {"EUR", 90.1}};

    auto it = rate.find("USD");
    if (it != rate.end())
        cout << it->first << " = Rs " << it->second << endl;  // USD = Rs 83.2

    if (rate.find("JPY") == rate.end())
        cout << "JPY rate not available" << endl;   // JPY rate not available

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  contains() | count() ->  m.contains(key);     // true / false  (C++20)
│                           m.count(key);        // 0 or 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<int, string> m {{1, "One"}, {2, "Two"}};

    cout << boolalpha << m.contains(1) << endl;   // true
    cout << m.count(1) << endl;               // 1
    cout << m.count(3) << endl;               // 0

    // login: does this user exist?
    map<string, string> users {{"ravi", "pass@123"}};
    string name = "karan";
    if (!users.contains(name)) cout << "User not registered" << endl;  // User not registered

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  equal_range() | lower_bound() | upper_bound() ->
│      m.lower_bound(k);    // first key >= k
│      m.upper_bound(k);    // first key >  k
│      m.equal_range(k);    // {lower_bound, upper_bound}
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<int, string> m {{1, "One"}, {2, "Two"}, {4, "Four"}};

    auto range = m.equal_range(2);
    cout << range.first->second << " / " << range.second->second << endl;   // Two / Four

    cout << m.lower_bound(3)->second << endl; // Four  (first key >= 3)
    cout << m.upper_bound(1)->second << endl; // Two   (first key >  1)

    // income tax slab: find slab for an income (key = slab start)
    map<int, int> slab {{0, 0}, {300000, 5}, {700000, 10}, {1000000, 15}};
    int income = 850000;
    auto it = prev(slab.upper_bound(income)); // last slab start <= income
    cout << "Tax rate: " << it->second << "%" << endl;    // Tax rate: 10%

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() | size() ->  m.empty();      m.size();
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<int, string> m;
    cout << m.empty() << endl;                // 1

    m[1] = "One";
    m[2] = "Two";
    cout << m.empty() << endl;                // 0
    cout << m.size() << endl;                 // 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — student report card
│  ✔ map<string, vector<int>> → each student has many marks
│  ✔ Output comes sorted by name automatically
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    map<string, vector<int>> report;
    report["Riya"]  = {90, 85, 95};
    report["Aman"]  = {70, 60, 80};
    report["Kabir"] = {88, 92, 79};

    for (const auto& [name, marks] : report) {
        int total = accumulate(marks.begin(), marks.end(), 0);
        cout << name << " avg " << total / (int)marks.size() << endl;
    }
    // Aman avg 70
    // Kabir avg 86
    // Riya avg 90

    return 0;
}

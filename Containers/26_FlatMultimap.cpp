/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║       std::flat_multimap  (C++23 — Sorted Vectors, Duplicate Keys)        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is flat_multimap?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Like flat_map, but one key can have MANY values
 *  ✔ Stored as two sorted vectors (keys + values)
 *  ✔ NO operator[] and NO at()
 *  ✔ Same header:  #include <flat_map>
 *
 *   CONTAINER         STORAGE           DUPLICATE KEYS
 *   ────────────────  ────────────────  ──────────────
 *   multimap          tree              yes
 *   flat_multimap     2 sorted vectors  yes
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <flat_map>
 *        flat_multimap<key_type, value_type> name;
 *        compile:  g++ -std=c++23 file.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ✔ Same as flat_map (see 25_FlatMap.cpp). Differences:
 *
 *   insert({key, value})  ─► always inserts, even if key exists.
 *   count(key)            ─► number of pairs with this key.
 *   equal_range(key)      ─► range of ALL pairs with this key.
 *   erase(key)            ─► removes ALL pairs with this key.
 *   erase(iterator)       ─► removes only ONE pair.
 *   keys() / values()     ─► the two inner vectors.
 *   [ ] / at()            ─► NOT available.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, insert(), count()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_map>
#include <string>
using namespace std;

int main() {

    flat_multimap<string, int> marks;
    marks.insert({"Ravi", 80});
    marks.insert({"Amit", 70});
    marks.insert({"Ravi", 92});

    for (const auto& [name, m] : marks)
        cout << name << ":" << m << " ";      // Amit:70 Ravi:80 Ravi:92
    cout << endl;
    cout << marks.count("Ravi") << endl;      // 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  equal_range() | erase()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_map>
#include <string>
using namespace std;

int main() {

    flat_multimap<int, string> m {{1, "a"}, {2, "b"}, {2, "c"}, {3, "d"}};

    auto [first, last] = m.equal_range(2);
    for (auto it = first; it != last; ++it) cout << it->second << " ";  // b c
    cout << endl;

    m.erase(2);
    cout << m.size() << endl;                 // 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — transactions by day
│  ✔ Many transactions per day, sorted by day, compact storage
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_map>
#include <string>
using namespace std;

int main() {

    flat_multimap<string, int> txn {
        {"Tue", 300}, {"Mon", 500}, {"Tue", -120}, {"Mon", 250}
    };

    auto [first, last] = txn.equal_range("Tue");
    int total = 0;
    for (auto it = first; it != last; ++it) total += it->second;
    cout << "Tue total: " << total << endl;   // Tue total: 180

    for (const string& d : txn.keys()) cout << d << " ";  // Mon Mon Tue Tue

    return 0;
}

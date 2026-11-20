/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              std::multimap  (Sorted Keys, Duplicate Keys OK)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::multimap?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same as std::map, BUT one key can have MANY values
 *  ✔ Keys always kept SORTED, operations O(log n)
 *  ✔ Same header as map:  #include <map>
 *  ✔ NO operator[] and NO at() — a key may have several values,
 *    so "m[key]" would not know which one to return
 *
 *        multimap<string, string> phone;
 *
 *          KEY        VALUE
 *        ┌─────────┬────────────┐
 *        │ "Ravi"  │ "98765"    │
 *        │ "Ravi"  │ "91111"    │   ← same key, 2 numbers
 *        │ "Sara"  │ "90000"    │
 *        └─────────┴────────────┘
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <map>
 *        multimap<key_type, value_type> name;
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Person → many phone numbers,  author → many books
 *  ✔ Date → many events (calendar),  score → many players
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ✔ Same functions as std::map (see 13_Map.cpp). Differences:
 *
 *   insert({key, value})  ─► always inserts, even if key exists. Returns
 *                            only an iterator.
 *   emplace(key, value)   ─► constructs a pair in place (always inserts).
 *   erase(key)            ─► removes ALL pairs with that key.
 *   erase(iterator)       ─► removes only ONE pair.
 *   count(key)            ─► number of pairs with that key (can be > 1).
 *   find(key)             ─► iterator to ONE of the pairs with that key.
 *   equal_range(key)      ─► range of ALL pairs with that key.
 *   [ ] / at()            ─► NOT available in multimap.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & insert() (same key many times)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    multimap<string, string> phone;
    phone.insert({"Ravi", "98765"});
    phone.insert({"Sara", "90000"});
    phone.insert({"Ravi", "91111"});          // same key again → kept
    phone.emplace("Amit", "88888");

    for (const auto& [name, num] : phone)
        cout << name << ":" << num << " ";    // Amit:88888 Ravi:98765 Ravi:91111 Sara:90000
    cout << endl;

    // phone["Ravi"];   ❌ error: multimap has no operator[]

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  count() | equal_range()
│  ✔ equal_range(key) → loop over ALL values of one key
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    // author → books
    multimap<string, string> books {
        {"Rowling", "Harry Potter 1"},
        {"Tolkien", "The Hobbit"},
        {"Rowling", "Harry Potter 2"},
        {"Rowling", "Harry Potter 3"}
    };

    cout << books.count("Rowling") << endl;   // 3

    auto [first, last] = books.equal_range("Rowling");
    for (auto it = first; it != last; ++it)
        cout << it->second << " | ";          // Harry Potter 1 | Harry Potter 2 | Harry Potter 3 |

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  find()
│  ✔ Returns an iterator to the FIRST pair with that key (or end())
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    multimap<int, string> mm {{1, "a"}, {2, "b"}, {2, "c"}};

    auto it = mm.find(2);
    if (it != mm.end()) cout << it->second << endl;   // b
    cout << (mm.find(5) == mm.end()) << endl;         // 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  erase(key) vs erase(iterator)
│  ✔ erase(key)      → all pairs with that key
│  ✔ erase(iterator) → just that one pair
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    multimap<string, int> m {{"x", 1}, {"x", 2}, {"y", 3}};
    auto removed = m.erase("x");
    cout << removed << " " << m.size() << endl;       // 2 1

    // remove one specific value: Ravi's old number
    multimap<string, string> phone {{"Ravi", "98765"}, {"Ravi", "91111"}};
    auto [first, last] = phone.equal_range("Ravi");
    for (auto it = first; it != last; ++it)
        if (it->second == "98765") { phone.erase(it); break; }
    for (const auto& [k, v] : phone) cout << k << ":" << v << endl;  // Ravi:91111

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — calendar (date → events)
│  ✔ Keys sorted → events come out in date order automatically
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    multimap<string, string> cal;
    cal.insert({"2026-11-22", "Dentist"});
    cal.insert({"2026-11-21", "Team meeting"});
    cal.insert({"2026-11-22", "Movie night"});
    cal.insert({"2026-11-21", "Gym"});

    for (const auto& [date, event] : cal)
        cout << date << " " << event << endl;
    // 2026-11-21 Team meeting
    // 2026-11-21 Gym
    // 2026-11-22 Dentist
    // 2026-11-22 Movie night

    return 0;
}

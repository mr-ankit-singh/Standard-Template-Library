/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║        std::unordered_multimap  (Hash Map — Duplicate Keys Allowed)       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is unordered_multimap?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Like unordered_map, but one key can have MANY values
 *  ✔ NOT sorted (hash table), operations O(1) on average
 *  ✔ NO operator[] and NO at()  (a key may have several values)
 *  ✔ Same header:  #include <unordered_map>
 *
 *   CONTAINER             SORTED   DUPLICATE KEYS   [ ] / at()
 *   ────────────────────  ───────  ───────────────  ──────────
 *   map                   yes      no               yes
 *   multimap              yes      yes              no
 *   unordered_map         no       no               yes
 *   unordered_multimap    no       yes              no
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <unordered_map>
 *        unordered_multimap<key_type, value_type> name;
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Tag → many posts,  city → many stores,  course → many students
 *  ✔ Grouping when key order does not matter
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ✔ Same as unordered_map (see 21_UnorderedMap.cpp). Differences:
 *
 *   insert({key, value})  ─► always inserts, even if key exists.
 *   emplace(key, value)   ─► constructs a pair in place (always inserts).
 *   count(key)            ─► number of pairs with this key.
 *   equal_range(key)      ─► range of ALL pairs with this key.
 *   erase(key)            ─► removes ALL pairs with this key.
 *   erase(iterator)       ─► removes only ONE pair.
 *   [ ] / at()            ─► NOT available.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, insert(), count()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int main() {

    // city → stores
    unordered_multimap<string, string> stores;
    stores.insert({"Pune", "Store A"});
    stores.insert({"Delhi", "Store B"});
    stores.insert({"Pune", "Store C"});
    stores.emplace("Pune", "Store D");

    cout << stores.size() << endl;            // 4
    cout << stores.count("Pune") << endl;     // 3
    cout << stores.count("Goa") << endl;      // 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  equal_range() — all values of one key
│  ✔ Values of the same key come together, but their order is not fixed
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // course → enrolled students
    unordered_multimap<string, string> course {
        {"DSA", "Ravi"}, {"Web", "Neha"}, {"DSA", "Amit"}, {"DSA", "Sara"}
    };

    auto [first, last] = course.equal_range("DSA");
    vector<string> names;
    for (auto it = first; it != last; ++it) names.push_back(it->second);

    sort(names.begin(), names.end());         // sort just for clean output
    for (const string& n : names) cout << n << " ";   // Amit Ravi Sara

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  find() | erase(key) | erase(iterator)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int main() {

    unordered_multimap<string, int> m {{"a", 1}, {"a", 2}, {"b", 3}};

    auto it = m.find("b");
    if (it != m.end()) cout << it->second << endl;    // 3

    m.erase(m.find("a"));                     // removes ONE "a"
    cout << m.count("a") << endl;             // 1

    m.erase("a");                             // removes ALL "a"
    cout << m.count("a") << " " << m.size() << endl;  // 0 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — group words by first letter
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
using namespace std;

int main() {

    vector<string> words {"apple", "banana", "avocado", "blueberry", "cherry"};

    unordered_multimap<char, string> byLetter;
    for (const string& w : words) byLetter.emplace(w[0], w);

    cout << byLetter.count('a') << endl;      // 2
    cout << byLetter.count('b') << endl;      // 2
    cout << byLetter.count('c') << endl;      // 1

    return 0;
}

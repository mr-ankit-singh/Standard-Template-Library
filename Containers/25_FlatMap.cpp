/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              std::flat_map  (C++23 — Sorted Vector Key → Value)           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is flat_map?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same idea as std::map: UNIQUE keys, sorted, key → value
 *  ✔ BUT stored in TWO sorted vectors — one for keys, one for values
 *  ✔ A CONTAINER ADAPTOR (vector<Key> + vector<Value> by default)
 *  ✔ Lookup O(log n) and very cache-friendly; insert / erase O(n)
 *
 *        flat_map<string, int> stock;
 *
 *        keys()   → [ "book", "pen", "tape" ]     (sorted)
 *        values() → [   20,     50,    10   ]     (same positions)
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <flat_map>
 *        flat_map<key_type, value_type> name;
 *        compile:  g++ -std=c++23 file.cpp
 *
 *  map  vs  flat_map
 *  ────────────────────────────────────────────────────────────────────────────
 *   POINT               map                  flat_map
 *   ──────────────────  ───────────────────  ─────────────────────────
 *   Storage             tree nodes           2 sorted vectors
 *   find / [ ]          O(log n)             O(log n), faster in practice
 *   insert / erase      O(log n)             O(n)
 *   Memory              more                 less
 *   Iterators stable    YES                  NO
 *
 *  ✔ Config tables, lookup tables, data loaded once and read a lot
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ELEMENT ACCESS
 *   ──────────────
 *   m[key]                ─► Access value by key (inserts if missing).
 *   at(key)               ─► Access value with bounds checking.
 *   keys()                ─► The sorted vector of keys (read-only).
 *   values()              ─► The vector of values (same order as keys).
 *
 *   MODIFIERS
 *   ─────────
 *   insert({key, value})  ─► Inserts a pair (ignored if key exists).
 *   insert_or_assign(k,v) ─► Inserts, or updates if key exists.
 *   emplace / try_emplace ─► Construct in place (like map).
 *   erase(key)            ─► Removes the pair with this key.
 *   clear() / swap()      ─► Remove all / exchange contents.
 *   extract()             ─► Moves out both vectors (map becomes empty).
 *   replace(keys, vals)   ─► Puts two sorted vectors inside directly.
 *
 *   LOOKUP
 *   ──────
 *   find / contains / count / lower_bound / upper_bound ─► like map.
 *
 *   CAPACITY
 *   ────────
 *   empty() / size()      ─► Is it empty? / number of pairs.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, [ ], traverse
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_map>
#include <string>
using namespace std;

int main() {

    flat_map<string, int> stock {{"pen", 50}, {"book", 20}};
    stock["tape"] = 10;
    stock["pen"] -= 5;

    for (const auto& [item, qty] : stock)
        cout << item << ":" << qty << " ";    // book:20 pen:45 tape:10
    cout << endl;

    cout << stock.at("book") << endl;         // 20

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  keys() | values()
│  ✔ Direct access to the two inner vectors — unique to flat_map
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_map>
#include <string>
#include <numeric>
using namespace std;

int main() {

    flat_map<string, int> sales {{"Mon", 1200}, {"Tue", 900}, {"Wed", 1500}};

    for (const string& k : sales.keys()) cout << k << " ";    // Mon Tue Wed
    cout << endl;

    const auto& v = sales.values();
    cout << accumulate(v.begin(), v.end(), 0) << endl;        // 3600

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  insert() | insert_or_assign() | try_emplace() | erase()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_map>
#include <string>
using namespace std;

int main() {

    flat_map<int, string> m;

    m.insert({2, "Two"});
    m.insert({2, "Do"});                      // exists → ignored
    m.insert_or_assign(1, "One");
    m.try_emplace(3, "Three");
    for (const auto& [k, v] : m) cout << k << v << " ";   // 1One 2Two 3Three
    cout << endl;

    m.erase(2);
    cout << m.size() << " " << m.contains(2) << endl;     // 2 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  find() | lower_bound()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_map>
#include <string>
using namespace std;

int main() {

    // shipping cost by weight (key = weight limit in kg)
    flat_map<int, int> cost {{1, 40}, {5, 90}, {10, 150}, {20, 250}};

    auto it = cost.find(5);
    cout << it->second << endl;               // 90

    int parcel = 7;
    auto slab = cost.lower_bound(parcel);     // first limit >= 7
    cout << "Rs " << slab->second << endl;    // Rs 150

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  extract() | replace()
│  ✔ extract() → get both vectors out (no copy)
│  ✔ replace() → put sorted keys + matching values in directly
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <flat_map>
#include <vector>
#include <string>
using namespace std;

int main() {

    flat_map<string, int> m {{"b", 2}, {"a", 1}};

    auto inner = move(m).extract();           // .keys and .values
    cout << inner.keys[0] << inner.values[0] << endl;     // a1

    flat_map<string, int> fresh;
    fresh.replace(vector<string>{"x", "y"}, vector<int>{10, 20});
    cout << fresh["y"] << endl;               // 20

    return 0;
}

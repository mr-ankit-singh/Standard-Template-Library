/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             std::unordered_map  (Hash Map — Key → Value, Fast)            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is unordered_map?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ KEY → VALUE pairs with UNIQUE keys (like map)
 *  ✔ NOT sorted — keys are placed with a HASH function
 *  ✔ Find / insert / erase by key: O(1) on average  (map is O(log n))
 *  ✔ The most used "dictionary" in C++ (like Python dict / Java HashMap)
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <unordered_map>
 *        unordered_map<key_type, value_type> name;
 *
 *  map  vs  unordered_map
 *  ────────────────────────────────────────────────────────────────────────────
 *   POINT              map                unordered_map
 *   ─────────────────  ─────────────────  ──────────────────────
 *   Order of keys      sorted             no order
 *   find / insert      O(log n)           O(1) avg, O(n) worst
 *   lower_bound        YES                NO
 *   Key needs          operator<          hash + operator==
 *
 *  ✔ Need keys in order → map.   Only fast lookup → unordered_map
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Cache (URL → page), word count, user id → profile
 *  ✔ Counting frequencies, grouping, "have I seen this before?"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ELEMENT ACCESS
 *   ──────────────
 *   m[key]                ─► Access value by key. Missing key is INSERTED
 *                            with a default value.
 *   at(key)               ─► Access value with bounds checking (throws
 *                            out_of_range if missing).
 *
 *   MODIFIERS
 *   ─────────
 *   insert({key, value})  ─► Inserts a key-value pair (ignored if key
 *                            exists).
 *   insert_or_assign(k,v) ─► Inserts, or updates if key exists (C++17).
 *   emplace(key, value)   ─► Constructs a key-value pair in place.
 *   try_emplace(k, args)  ─► Inserts only if key is missing (C++17).
 *   erase(key)            ─► Removes the pair with this key.
 *   clear()               ─► Removes all elements.
 *   swap(other)           ─► Exchanges the contents.
 *   extract / merge       ─► Take out a node / move pairs from another.
 *
 *   LOOKUP
 *   ──────
 *   find(key)             ─► Returns an iterator to the pair if found,
 *                            otherwise returns end().
 *   contains(key)         ─► Returns true if the key exists (C++20).
 *   count(key)            ─► Returns 0 or 1.
 *
 *   CAPACITY
 *   ────────
 *   empty() / size()      ─► Is it empty? / number of pairs.
 *
 *   HASH / BUCKETS
 *   ──────────────
 *   bucket_count()        ─► Number of buckets.
 *   load_factor()         ─► Average pairs per bucket.
 *   reserve(n)            ─► Makes room for n pairs without rehashing.
 *   rehash(n)             ─► Sets at least n buckets.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, insert, traverse
│  ✔ Traversal order is NOT sorted (and may differ between compilers)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int main() {

    unordered_map<string, int> age {{"Ravi", 25}, {"Neha", 30}};
    age["Amit"] = 28;
    age.insert({"Sara", 22});

    cout << age.size() << endl;               // 4
    for (const auto& [name, a] : age)
        cout << name << " ";                  // e.g. Sara Amit Neha Ravi  (any order)
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  operator [ ]  and  at()
│  ✔ [ ]  → add / update, but READING a missing key ADDS it
│  ✔ at() → safe read, throws if missing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <string>
#include <stdexcept>
using namespace std;

int main() {

    unordered_map<string, int> stock;
    stock["pen"] = 50;
    stock["pen"] += 10;
    cout << stock["pen"] << endl;             // 60

    cout << stock["ink"] << endl;             // 0   (added by mistake!)
    cout << stock.size() << endl;             // 2

    try {
        stock.at("bag");
    } catch (const out_of_range&) {
        cout << "no such item" << endl;       // no such item
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  insert() | insert_or_assign() | emplace() | try_emplace()
│  ✔ Same rules as map (see table in 13_Map.cpp)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int main() {

    unordered_map<int, string> m;

    m.insert({1, "One"});
    m.insert({1, "Uno"});                     // key exists → ignored
    cout << m[1] << endl;                     // One

    m.insert_or_assign(1, "Ek");              // update
    cout << m[1] << endl;                     // Ek

    m.emplace(2, "Two");
    m.try_emplace(2, "Do");                   // exists → skipped
    cout << m[2] << endl;                     // Two

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  find() | contains() | count() | erase()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int main() {

    unordered_map<string, string> capital {{"India", "Delhi"}, {"Japan", "Tokyo"}};

    auto it = capital.find("Japan");
    if (it != capital.end()) cout << it->second << endl;  // Tokyo

    cout << boolalpha << capital.contains("India") << endl;   // true
    cout << capital.count("France") << endl;  // 0

    capital.erase("Japan");
    cout << capital.size() << endl;           // 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  reserve() | bucket_count() | load_factor()
│  ✔ reserve(n) before inserting n items → no slow rehashing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
using namespace std;

int main() {

    unordered_map<int, int> m;
    m.reserve(10000);
    cout << (m.bucket_count() >= 10000) << endl;  // 1

    for (int i = 0; i < 10000; i++) m[i] = i * i;
    cout << m[99] << endl;                    // 9801
    cout << (m.load_factor() <= 1.0) << endl; // 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — word frequency (most common word)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
#include <string>
#include <sstream>
using namespace std;

int main() {

    string review = "good food good service good price bad parking";
    unordered_map<string, int> freq;

    stringstream ss(review);
    string w;
    while (ss >> w) freq[w]++;

    string best;
    int most = 0;
    for (const auto& [word, c] : freq)
        if (c > most) { most = c; best = word; }

    cout << best << " x" << most << endl;     // good x3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — cache (memoization) for slow results
│  ✔ Save answers you already computed → instant next time
│  ✔ Fibonacci 50 with a cache: fast. Without: takes forever
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_map>
using namespace std;

unordered_map<int, long long> cache;

long long fib(int n) {
    if (n <= 1) return n;
    if (cache.contains(n)) return cache[n];   // already known
    return cache[n] = fib(n - 1) + fib(n - 2);
}

int main() {

    cout << fib(50) << endl;                  // 12586269025
    cout << cache.size() << endl;             // 49

    return 0;
}

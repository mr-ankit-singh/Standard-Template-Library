/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║          std::unordered_multiset  (Hash Set — Duplicates Allowed)         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is unordered_multiset?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Like unordered_set, but the same value can appear MANY times
 *  ✔ NOT sorted (hash table), operations O(1) on average
 *  ✔ Equal values are kept next to each other (same bucket)
 *  ✔ Same header:  #include <unordered_set>
 *
 *   CONTAINER             SORTED   DUPLICATES   FIND
 *   ────────────────────  ───────  ───────────  ─────────
 *   set                   yes      no           O(log n)
 *   multiset              yes      yes          O(log n)
 *   unordered_set         no       no           O(1) avg
 *   unordered_multiset    no       yes          O(1) avg
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <unordered_set>
 *        unordered_multiset<type> name;
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A "bag" of items: count how many of each, order does not matter
 *  ✔ Inventory, votes, tags on posts
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ✔ Same as unordered_set (see 19_UnorderedSet.cpp). Differences:
 *
 *   insert(value)         ─► always inserts (duplicates allowed).
 *   count(value)          ─► how many times the value appears.
 *   erase(value)          ─► removes ALL copies of value.
 *   erase(iterator)       ─► removes only ONE copy.
 *   equal_range(value)    ─► range of all copies of value.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, insert(), count()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
#include <string>
using namespace std;

int main() {

    // fruits in a basket
    unordered_multiset<string> basket {"apple", "mango", "apple", "kiwi"};
    basket.insert("apple");

    cout << basket.size() << endl;            // 5
    cout << basket.count("apple") << endl;    // 3
    cout << basket.count("mango") << endl;    // 1
    cout << basket.count("grape") << endl;    // 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  erase(value) vs erase(iterator)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
using namespace std;

int main() {

    unordered_multiset<int> a {7, 7, 7, 1};
    a.erase(7);                               // all 7s
    cout << a.size() << endl;                 // 1

    unordered_multiset<int> b {7, 7, 7, 1};
    b.erase(b.find(7));                       // one 7
    cout << b.count(7) << endl;               // 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  equal_range()
│  ✔ All copies of a value come together in one range
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
#include <iterator>
using namespace std;

int main() {

    unordered_multiset<int> votes {2, 1, 2, 3, 2};

    auto [first, last] = votes.equal_range(2);
    cout << distance(first, last) << endl;    // 3
    for (auto it = first; it != last; ++it) cout << *it << " ";   // 2 2 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — are two words anagrams?
│  ✔ Same letters with same counts → anagrams (order doesn't matter)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
#include <string>
using namespace std;

int main() {

    string a = "listen", b = "silent";

    unordered_multiset<char> ma(a.begin(), a.end());
    unordered_multiset<char> mb(b.begin(), b.end());

    cout << boolalpha << (ma == mb) << endl;  // true

    return 0;
}

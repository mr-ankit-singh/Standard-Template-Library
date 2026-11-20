/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      STL (STANDARD TEMPLATE LIBRARY)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is STL?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ STL = a box of READY-MADE tools in C++
 *  ✔ You don't write your own list, stack, sort ... STL already has them
 *  ✔ Works with ANY type: vector<int>, vector<string>, vector<Student>
 *  ✔ It has 3 main parts:
 *        a. Container  → stores data          (vector, map, set ...)
 *        b. Iterator   → points to an element (like a pointer)
 *        c. Algorithm  → does work on data    (sort, find, count ...)
 *  ✔ Bonus: Functors → objects that act like functions
 *
 *        ┌─────────────┐     ┌─────────────┐     ┌─────────────┐
 *        │  CONTAINER  │ ◄── │  ITERATOR   │ ──► │  ALGORITHM  │
 *        │ (store data)│     │  (bridge)   │     │ (do work)   │
 *        └─────────────┘     └─────────────┘     └─────────────┘
 *
 *  ⚠ Algorithms only talk to ITERATORS, not to containers.
 *    So one sort() works on vector, array, deque ... all of them.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  CONTAINERS                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Container = an object that STORES many values
 *  ✔ There are 4 types:
 *
 *  (A) SEQUENCE CONTAINERS → values stay in the order you put them
 *  ────────────────────────────────────────────────────────────────────────────
 *   array                ─► fixed size array
 *   vector               ─► array that can GROW and SHRINK
 *   inplace_vector       ─► can grow, but only up to a fixed limit   (C++26)
 *   hive                 ─► reuses the space of deleted elements     (C++26)
 *   forward_list         ─► singly-linked list (only forward links)
 *   list                 ─► doubly-linked list (forward + back links)
 *   deque                ─► add/remove at BOTH ends (front and back)
 *
 *  (B) CONTAINER ADAPTORS → a special "view" on top of another container
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ stack / queue / priority_queue do NOT have iterators
 *
 *   ADAPTOR          IN SIMPLE WORDS                  BUILT ON
 *   ───────────────  ───────────────────────────────  ──────────────────
 *   stack            last in, first out (plates)      deque
 *   queue            first in, first out (line)       deque
 *   priority_queue   biggest value always on top      vector
 *   flat_set         sorted unique keys    (C++23)    vector
 *   flat_map         sorted key-value      (C++23)    vector
 *   flat_multiset    sorted keys, dup OK   (C++23)    vector
 *   flat_multimap    sorted key-value dup  (C++23)    vector
 *
 *  (C) ASSOCIATIVE CONTAINERS → always SORTED, search is fast O(log n)
 *  ────────────────────────────────────────────────────────────────────────────
 *   set                  ─► sorted values, NO duplicates
 *   multiset             ─► sorted values, duplicates allowed
 *   map                  ─► key → value pairs, sorted by key, keys unique
 *   multimap             ─► key → value pairs, sorted, same key many times
 *
 *  (D) UNORDERED CONTAINERS → NOT sorted, uses hashing, search O(1) avg
 *  ────────────────────────────────────────────────────────────────────────────
 *   unordered_set        ─► unique values, any order
 *   unordered_multiset   ─► values (dup allowed), any order
 *   unordered_map        ─► key → value, unique keys, any order
 *   unordered_multimap   ─► key → value, same key many times, any order
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  HEADER FILES                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   HEADER              CONTAINER(S)
 *   ──────────────────  ──────────────────────────────────────────────────
 *   <array>             array
 *   <vector>            vector
 *   <list>              list
 *   <forward_list>      forward_list
 *   <deque>             deque
 *   <stack>             stack
 *   <queue>             queue, priority_queue
 *   <set>               set, multiset
 *   <map>               map, multimap
 *   <unordered_set>     unordered_set, unordered_multiset
 *   <unordered_map>     unordered_map, unordered_multimap
 *   <utility>           pair
 *
 *  ⚠ <bits/stdc++.h> = includes everything (g++ only). OK for
 *    competitive coding; in real projects include only what you need.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  TIME COMPLEXITY  (QUICK TABLE)                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CONTAINER        ACCESS [i]   SEARCH      INSERT / ERASE
 *   ───────────────  ───────────  ──────────  ──────────────────────────
 *   array            O(1)         O(n)        —  (size is fixed)
 *   vector           O(1)         O(n)        O(1) at back, O(n) middle
 *   deque            O(1)         O(n)        O(1) at front/back
 *   list             NO           O(n)        O(1) (if you have iterator)
 *   set / map        NO           O(log n)    O(log n)
 *   unordered_*      NO           O(1) avg    O(1) avg
 *   stack / queue    top/front    —           O(1)
 *   priority_queue   top only     —           O(log n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  ITERATORS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Iterator = a "finger" pointing to one element
 *        *it  → value at that place
 *        it++ → move to the next element
 *
 *        vector<int> v = {10, 20, 30, 40, 50};
 *
 *                ┌────┬────┬────┬────┬────┐
 *                │ 10 │ 20 │ 30 │ 40 │ 50 │   (empty)
 *                └────┴────┴────┴────┴────┘
 *                  ▲                          ▲
 *              v.begin()                   v.end()
 *
 *  ⚠ end() is one place AFTER the last element — never do *v.end()
 *
 *   begin()     c.begin()         ─► first element
 *   end()       c.end()           ─► after the last element
 *   advance()   advance(it, n)    ─► move SAME iterator n steps
 *   next()      next(it, n)       ─► give NEW iterator n ahead
 *   prev()      prev(it, n)       ─► give NEW iterator n back
 *   inserter()  inserter(c, it)   ─► insert (not overwrite) at it
 *
 *  ✔ advance() vs next():
 *        advance(it, 2);          // it ITSELF moves
 *        auto it2 = next(it, 2);  // it stays, it2 is new
 *
 *  (Full detail → Iterators/Iterators.cpp)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  FILES IN THIS FOLDER                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   02_Array.cpp              ─► std::array
 *   03_Vector.cpp             ─► std::vector
 *   04_String.cpp             ─► C-style strings, <cstring>
 *   05_StdString.cpp          ─► std::string
 *   06_ForwardList.cpp        ─► std::forward_list
 *   07_List.cpp               ─► std::list
 *   08_Stack.cpp              ─► std::stack
 *   09_Queue.cpp              ─► std::queue
 *   10_Deque.cpp              ─► std::deque
 *   11_PriorityQueue.cpp      ─► std::priority_queue
 *   12_Set.cpp                ─► std::set
 *   13_Map.cpp                ─► std::map
 *   14_Pair.cpp               ─► std::pair
 *   15_InplaceVector.cpp      ─► std::inplace_vector  (C++26)
 *   16_Hive.cpp               ─► std::hive  (C++26)
 *   17_Multiset.cpp           ─► std::multiset
 *   18_Multimap.cpp           ─► std::multimap
 *   19_UnorderedSet.cpp       ─► std::unordered_set
 *   20_UnorderedMultiset.cpp  ─► std::unordered_multiset
 *   21_UnorderedMap.cpp       ─► std::unordered_map
 *   22_UnorderedMultimap.cpp  ─► std::unordered_multimap
 *   23_FlatSet.cpp            ─► std::flat_set  (C++23)
 *   24_FlatMultiset.cpp       ─► std::flat_multiset  (C++23)
 *   25_FlatMap.cpp            ─► std::flat_map  (C++23)
 *   26_FlatMultimap.cpp       ─► std::flat_multimap  (C++23)
 *
 *  ✔ Compile:  g++ -std=c++26 file.cpp   (needed for C++23/26 files)
 *  ✔ Select ONE block (#include … main) → Ctrl + Alt + N  (Code Runner)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  First STL program (container + iterator + algorithm)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {50, 10, 40, 20, 30};     // CONTAINER

    sort(v.begin(), v.end());                 // ALGORITHM (uses iterators)

    for (auto it = v.begin(); it != v.end(); ++it)    // ITERATOR
        cout << *it << " ";                   // 10 20 30 40 50

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterator — begin(), end(), *it, it++
│  ✔ begin() → first element,  end() → after the last element
│  ✔ *it gives the value,  it++ moves forward
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v {10, 20, 30, 40, 50};

    // point to first element
    vector<int>::iterator it = v.begin();
    cout << *it << endl;                      // 10

    // walk till end
    while (it != v.end()) {
        cout << *it << " ";                   // 10 20 30 40 50
        it++;
    }
    cout << endl;

    cout << boolalpha << (it == v.end()) << endl;     // true

    // change values using iterator (auto = short form)
    for (auto p = v.begin(); p != v.end(); ++p)
        *p = *p + 1;
    for (int x : v) cout << x << " ";         // 11 21 31 41 51

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  advance() ->  advance(it, n);
│  ✔ Moves the SAME iterator n steps (negative n = go back)
│  ✔ Returns nothing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};
    auto it = v.begin();

    advance(it, 3);
    cout << *it << endl;                      // 40

    advance(it, -2);                          // go back
    cout << *it << endl;                      // 20

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  next() and prev() ->
│      next(it, n);    // NEW iterator n steps ahead (default 1)
│      prev(it, n);    // NEW iterator n steps back  (default 1)
│  ✔ Original iterator does NOT move
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};
    auto start = v.begin();

    cout << *next(start, 2) << endl;          // 30
    cout << *next(start) << endl;             // 20   (default 1)
    cout << *prev(v.end()) << endl;           // 50   (last element)
    cout << *start << endl;                   // 10   (did not move)

    // print middle part (skip first and last)
    for (auto it = next(v.begin()); it != prev(v.end()); ++it)
        cout << *it << " ";                   // 20 30 40

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  inserter() ->  inserter(container, position);
│  ✔ When copy() writes into it, values are INSERTED at position
│    (old values are not overwritten)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v1 = {1, 2, 3, 4, 5};
    vector<int> v2 = {100, 200};

    auto pos = next(v1.begin(), 2);           // index 2
    copy(v2.begin(), v2.end(), inserter(v1, pos));

    for (int x : v1) cout << x << " ";        // 1 2 100 200 3 4 5

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  One small demo for each category
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <stack>
#include <set>
#include <unordered_map>
#include <string>
using namespace std;

int main() {

    // (A) Sequence → keeps your order
    vector<int> v = {3, 1, 2};
    for (int x : v) cout << x << " ";         // 3 1 2
    cout << endl;

    // (B) Adaptor → only top is visible (last in, first out)
    stack<int> st;
    st.push(1); st.push(2); st.push(3);
    cout << st.top() << endl;                 // 3

    // (C) Associative → auto SORTED + NO duplicates
    set<int> s = {5, 1, 3, 1, 5};
    for (int x : s) cout << x << " ";         // 1 3 5
    cout << endl;

    // (D) Unordered → find value by key, very fast
    unordered_map<string, int> age;
    age["Ram"] = 25;
    age["Shyam"] = 30;
    cout << age["Ram"] << endl;               // 25

    return 0;
}

/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            std::hive  (C++26)                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::hive?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A collection that REUSES the memory of erased elements
 *  ✔ Stores elements in BLOCKS (like cells of a bee-hive)
 *  ✔ Insert and erase are fast — O(1)
 *  ✔ Pointers / iterators to OTHER elements NEVER break when you
 *    insert or erase (vector can't promise this)
 *  ✔ Elements have NO fixed order and NO index (no h[i], no push_back)
 *    → insert() puts the element in any free slot
 *
 *        block 1                     block 2
 *        ┌────┬────┬────┬────┐       ┌────┬────┬────┬────┐
 *        │ A  │ ░░ │ C  │ D  │  ──►  │ E  │ ░░ │ ░░ │    │
 *        └────┴────┴────┴────┘       └────┴────┴────┴────┘
 *               ▲ erased slot           ▲ erased slots
 *               └── next insert() can reuse these
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <hive>
 *        hive<type> name;
 *        compile:  g++ -std=c++26 file.cpp
 *
 *  ⚠ Compiler support: <hive> is NEW. g++ 16 / clang / MSVC do not ship it
 *    yet (late 2026). The programs below use  __has_include(<hive>)  so
 *    they still compile: today they print a message; on a compiler with
 *    <hive> they run for real and give the outputs shown.
 *    (The plf::hive library is the original version — same interface.)
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Games: bullets, enemies, particles — created and destroyed all the
 *    time, other objects keep pointers to them
 *  ✔ Simulations, entity systems, object pools, open network connections
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CAPACITY
 *   ────────
 *   empty()               ─► checks whether the container is empty.
 *   size()                ─► returns the number of elements.
 *   max_size()            ─► returns the maximum possible number of elements.
 *   capacity()            ─► returns the number of slots already allocated.
 *   reserve(n)            ─► reserves slots for n elements.
 *   shrink_to_fit()       ─► frees unused memory blocks.
 *   trim_capacity()       ─► frees empty blocks only.
 *
 *   MODIFIERS
 *   ─────────
 *   insert(x)             ─► inserts an element (reuses an erased slot if
 *                            available). Returns an iterator to it.
 *   emplace(args)         ─► constructs an element in place.
 *   insert_range(r)       ─► inserts a range of elements.
 *   erase(it)             ─► removes the element at iterator it.
 *   clear()               ─► removes all elements.
 *   swap(other)           ─► swaps the contents.
 *
 *   OPERATIONS
 *   ──────────
 *   splice(other)         ─► moves all blocks from another hive (no copy).
 *   unique()              ─► removes consecutive duplicate elements.
 *   sort()                ─► sorts the elements.
 *   get_iterator(ptr)     ─► gets an iterator from a pointer to an element.
 *
 *   ITERATORS
 *   ─────────
 *   begin() / end()       ─► iterators (bidirectional — no it + 5).
 *   advance / next / prev ─► move an iterator n steps (fast in hive).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  hive  vs  vector  vs  list                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT                    hive            vector          list
 *   ───────────────────────  ──────────────  ──────────────  ──────────────
 *   Insert                   O(1) any slot   O(1) at back    O(1)
 *   Erase                    O(1)            O(n) shifting   O(1)
 *   Pointers stay valid      YES             NO              YES
 *   Fast to loop over        YES (blocks)    YES             NO (scattered)
 *   Keeps your order         NO              YES             YES
 *   Index  h[i]              NO              YES             NO
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Declare, insert(), size() ->  hive<int> h;     h.insert(x);
│  ✔ insert() returns an iterator to the new element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#if __has_include(<hive>)
#include <hive>
#endif
using namespace std;

int main() {
#if __has_include(<hive>)
    hive<int> h = {10, 20, 30};
    auto it = h.insert(40);
    cout << *it << endl;                      // 40
    cout << h.size() << endl;                 // 4

    int sum = 0;
    for (int x : h) sum += x;
    cout << sum << endl;                      // 100
#else
    cout << "<hive> not available in this compiler yet" << endl;
#endif
    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  erase() — other iterators stay valid ->  it = h.erase(it);
│  ✔ Only the erased element's iterator becomes invalid
│  ✔ Its slot is remembered and reused by the next insert()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#if __has_include(<hive>)
#include <hive>
#endif
using namespace std;

int main() {
#if __has_include(<hive>)
    hive<int> h;
    auto a = h.insert(1);
    auto b = h.insert(2);
    auto c = h.insert(3);

    h.erase(b);                               // remove 2
    cout << *a << " " << *c << endl;          // 1 3   (still valid)
    cout << h.size() << endl;                 // 2

    h.insert(9);                              // reuses 2's slot
    cout << h.size() << endl;                 // 3
#else
    cout << "<hive> not available in this compiler yet" << endl;
#endif
    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Erase while looping (remove_if style)
│  ✔ Use the iterator returned by erase() — like list
│  ✔ C++26 also has  erase_if(h, condition)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#if __has_include(<hive>)
#include <hive>
#endif
using namespace std;

int main() {
#if __has_include(<hive>)
    hive<int> h = {1, 2, 3, 4, 5, 6};

    for (auto it = h.begin(); it != h.end(); ) {
        if (*it % 2 == 0) it = h.erase(it);
        else ++it;
    }
    cout << h.size() << endl;                 // 3   (1, 3, 5 left)

    erase_if(h, [](int x) { return x > 3; });
    cout << h.size() << endl;                 // 2   (1, 3 left)
#else
    cout << "<hive> not available in this compiler yet" << endl;
#endif
    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  reserve() | capacity() | shrink_to_fit()
│  ✔ reserve(n) → get slots ready in advance
│  ✔ capacity() → total slots (used + free)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#if __has_include(<hive>)
#include <hive>
#endif
using namespace std;

int main() {
#if __has_include(<hive>)
    hive<int> h;
    h.reserve(100);
    cout << (h.capacity() >= 100) << endl;    // 1
    cout << h.size() << endl;                 // 0

    for (int i = 0; i < 10; i++) h.insert(i);
    h.shrink_to_fit();
    cout << h.size() << endl;                 // 10
#else
    cout << "<hive> not available in this compiler yet" << endl;
#endif
    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  splice() | sort() | clear()
│  ✔ splice moves blocks from another hive (other becomes empty)
│  ✔ sort orders the elements (hive normally has no order)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#if __has_include(<hive>)
#include <hive>
#endif
using namespace std;

int main() {
#if __has_include(<hive>)
    hive<int> a = {30, 10};
    hive<int> b = {20};

    a.splice(b);
    cout << a.size() << " " << b.size() << endl;  // 3 0

    a.sort();
    for (int x : a) cout << x << " ";         // 10 20 30
    cout << endl;

    a.clear();
    cout << a.empty() << endl;                // 1
#else
    cout << "<hive> not available in this compiler yet" << endl;
#endif
    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — game bullets
│  ✔ Bullets are fired (insert) and destroyed (erase) every frame
│  ✔ Erase is O(1) and the freed memory is reused — no shifting
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#if __has_include(<hive>)
#include <hive>
#endif
using namespace std;

struct Bullet {
    int x, y;
    bool alive = true;
};

int main() {
#if __has_include(<hive>)
    hive<Bullet> bullets;
    for (int i = 0; i < 5; i++) bullets.insert({i * 10, 0});

    // frame update: move bullets, destroy those off-screen (x >= 30)
    for (auto it = bullets.begin(); it != bullets.end(); ) {
        it->y += 5;
        if (it->x >= 30) it = bullets.erase(it);
        else ++it;
    }
    cout << "Bullets alive: " << bullets.size() << endl;  // Bullets alive: 3

    bullets.insert({99, 0});                  // new shot reuses a slot
    cout << "Bullets alive: " << bullets.size() << endl;  // Bullets alive: 4
#else
    cout << "<hive> not available in this compiler yet" << endl;
#endif
    return 0;
}

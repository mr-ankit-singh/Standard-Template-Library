/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     std::inplace_vector  (C++26)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is inplace_vector?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A vector with a FIXED MAXIMUM capacity N, decided at compile time
 *  ✔ Size can grow and shrink (0 … N) like a vector
 *  ✔ Memory is INSIDE the object (stack) — NO heap allocation ever
 *  ✔ Middle ground between std::array and std::vector:
 *
 *   POINT               array<T,N>     inplace_vector<T,N>   vector<T>
 *   ──────────────────  ─────────────  ────────────────────  ─────────────
 *   Size                always N       0 … N (changes)       any (changes)
 *   Max capacity        N              N  (fixed)            unlimited
 *   Memory              stack          stack (in object)     heap
 *   push_back           NO             YES (until full)      YES
 *   Heap allocation     never          never                 yes
 *
 *        inplace_vector<int, 5> v = {10, 20, 30};
 *
 *               ┌─────┬─────┬─────┬─────┬─────┐
 *               │ 10  │ 20  │ 30  │     │     │   (space for 5, inside)
 *               └─────┴─────┴─────┴─────┴─────┘
 *               ◄─── size = 3 ───►
 *               ◄────────── capacity = 5 (fixed) ─────►
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <inplace_vector>
 *        inplace_vector<type, N> name;
 *        compile:  g++ -std=c++26 file.cpp     (g++ 16 or newer)
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Embedded / game / real-time code where heap allocation is not allowed
 *  ✔ Small lists with a known limit: max 4 players, max 8 sensors,
 *    last 10 log lines, up to 16 items in an inventory
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ELEMENT ACCESS
 *   ──────────────
 *   at(i)                 ─► access specified element with bounds checking.
 *   [i]                   ─► access specified element.
 *   front() / back()      ─► access the first / last element.
 *   data()                ─► gives access to the underlying array.
 *
 *   CAPACITY
 *   ────────
 *   empty()               ─► checks whether the container is empty.
 *   size()                ─► returns the number of elements.
 *   capacity()            ─► returns N, the fixed maximum (static).
 *   max_size()            ─► also returns N.
 *   resize(n)             ─► changes the number of elements (n <= N).
 *   reserve(n)            ─► does nothing if n <= N, throws bad_alloc if
 *                            n > N.
 *   shrink_to_fit()       ─► does nothing (memory is fixed).
 *
 *   MODIFIERS
 *   ─────────
 *   push_back(x)          ─► adds at the end. Throws bad_alloc if full.
 *   emplace_back(args)    ─► constructs at the end. Throws if full.
 *   try_push_back(x)      ─► adds at the end if there is space. If full,
 *                            does nothing and returns an empty result.
 *   try_emplace_back(a)   ─► like try_push_back, but constructs in place.
 *   unchecked_push_back   ─► adds WITHOUT checking — full = undefined
 *                            behaviour (fastest, use with care).
 *   pop_back()            ─► removes the last element.
 *   insert(pos, x)        ─► inserts before pos (throws if full).
 *   erase(pos)            ─► removes element at pos or a range.
 *   clear()               ─► removes all elements.
 *   swap(other)           ─► swaps the contents.
 *
 *   ITERATORS
 *   ─────────
 *   begin() / end()       ─► returns an iterator to the beginning / end.
 *   rbegin() / rend()     ─► returns a reverse iterator.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & initialize
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <inplace_vector>
using namespace std;

int main() {

    inplace_vector<int, 5> v1;                // empty, room for 5
    inplace_vector<int, 5> v2 = {10, 20, 30}; // 3 used, 2 free
    inplace_vector<int, 5> v3(4, 7);          // 7 7 7 7

    cout << v1.size() << endl;                // 0
    for (int x : v2) cout << x << " ";        // 10 20 30
    cout << endl;
    for (int x : v3) cout << x << " ";        // 7 7 7 7
    cout << endl;

    cout << sizeof(v2) << endl;               // 24   (5 ints + size, no heap)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  at() | [ ] | front() | back() | data()
│  ✔ Exactly like vector
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <inplace_vector>
using namespace std;

int main() {

    inplace_vector<int, 4> v = {5, 10, 15};

    cout << v.at(1) << endl;                  // 10
    cout << v[2] << endl;                     // 15
    cout << v.front() << " " << v.back() << endl;     // 5 15
    cout << *v.data() << endl;                // 5

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  size() | capacity() | empty()
│  ✔ capacity() is ALWAYS N (it never grows)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <inplace_vector>
using namespace std;

int main() {

    inplace_vector<int, 8> v = {1, 2, 3};

    cout << v.size() << endl;                 // 3
    cout << v.capacity() << endl;             // 8
    cout << v.empty() << endl;                // 0

    v.clear();
    cout << v.size() << " " << v.capacity() << endl;  // 0 8

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_back() | emplace_back() ->
│      v.push_back(x);      v.emplace_back(args...);
│  ✔ Adds at the end — works until the vector is full
│  ⚠ When full → throws std::bad_alloc
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <inplace_vector>
#include <new>
using namespace std;

int main() {

    inplace_vector<int, 3> v;
    v.push_back(1);
    v.push_back(2);
    v.emplace_back(3);
    for (int x : v) cout << x << " ";         // 1 2 3
    cout << endl;

    try {
        v.push_back(4);                       // no space
    } catch (const bad_alloc&) {
        cout << "full!" << endl;              // full!
    }

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  try_push_back() | try_emplace_back() ->
│      if (v.try_push_back(x)) { ...added... }
│  ✔ No exception — if full it simply does nothing
│  ✔ Result is "truthy" when the element was added
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <inplace_vector>
#include <string>
using namespace std;

int main() {

    // multiplayer game lobby: max 4 players
    inplace_vector<string, 4> lobby;

    for (string p : {"Arjun", "Bela", "Chris", "Dev", "Esha"}) {
        if (lobby.try_emplace_back(p))
            cout << p << " joined" << endl;
        else
            cout << p << ": lobby full" << endl;
    }
    // Arjun joined
    // Bela joined
    // Chris joined
    // Dev joined
    // Esha: lobby full

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  unchecked_push_back() ->  v.unchecked_push_back(x);
│  ✔ Fastest — does NOT check for space
│  ⚠ Use only when you are SURE there is room (full = undefined behaviour)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <inplace_vector>
using namespace std;

int main() {

    inplace_vector<int, 5> v;
    for (int i = 1; i <= 5; i++)              // we know: exactly 5
        v.unchecked_push_back(i * i);

    for (int x : v) cout << x << " ";         // 1 4 9 16 25

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  pop_back() | insert() | erase() | clear()
│  ✔ Same as vector (insert throws if full)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <inplace_vector>
using namespace std;

int main() {

    inplace_vector<int, 6> v = {10, 20, 30, 40};

    v.pop_back();
    for (int x : v) cout << x << " ";         // 10 20 30
    cout << endl;

    v.insert(v.begin() + 1, 15);
    for (int x : v) cout << x << " ";         // 10 15 20 30
    cout << endl;

    v.erase(v.begin());
    for (int x : v) cout << x << " ";         // 15 20 30
    cout << endl;

    v.clear();
    cout << v.size() << endl;                 // 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  resize() | reserve()
│  ✔ resize(n) works for n <= N
│  ✔ reserve(n) can't add space — n > N throws bad_alloc
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <inplace_vector>
#include <new>
using namespace std;

int main() {

    inplace_vector<int, 4> v = {1, 2};

    v.resize(4, 9);
    for (int x : v) cout << x << " ";         // 1 2 9 9
    cout << endl;

    try {
        v.reserve(10);
    } catch (const bad_alloc&) {
        cout << "can't go beyond 4" << endl;  // can't go beyond 4
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — sensor readings (keep last N, no heap)
│  ✔ Embedded device: store up to 5 latest temperature readings
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <inplace_vector>
#include <algorithm>
using namespace std;

int main() {

    inplace_vector<int, 5> last;

    for (int reading : {21, 22, 24, 23, 25, 27, 26}) {
        if (last.size() == last.capacity())
            last.erase(last.begin());         // drop oldest
        last.push_back(reading);
    }

    for (int r : last) cout << r << " ";      // 24 23 25 27 26
    cout << endl;
    cout << *max_element(last.begin(), last.end()) << endl;   // 27

    return 0;
}

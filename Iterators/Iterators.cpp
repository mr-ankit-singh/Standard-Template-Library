/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            ITERATORS IN C++ STL                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is an iterator?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ An object that POINTS to an element of a container (like a pointer)
 *        *it  → value at that place
 *        ++it → move to the next element
 *  ✔ Instead of an index, we walk through containers with iterators
 *  ✔ Works with ALL STL containers — vector, list, map, set ...
 *  ✔ Algorithms (sort, find, reverse) work ONLY through iterators
 *
 *        vector<int> v = {10, 20, 30, 40, 50};
 *
 *                ┌────┬────┬────┬────┬────┐
 *                │ 10 │ 20 │ 30 │ 40 │ 50 │   (empty)
 *                └────┴────┴────┴────┴────┘
 *                  ▲                          ▲
 *              begin()                      end()
 *              (first)                 (after the last)
 *
 *  Header:  #include <iterator>   (mostly included automatically)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  5 TYPES OF ITERATORS                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TYPE              CONTAINERS                 CAN DO
 *   ────────────────  ─────────────────────────  ─────────────────────────
 *   Input             istream                    read only, forward
 *   Output            ostream                    write only, forward
 *   Forward           forward_list, unordered_*  read + write, forward
 *   Bidirectional     list, map, set             forward + backward (--)
 *   Random Access     vector, deque, array,      everything + jump
 *                     string                     (it + 5, it - 3, it[2])
 *
 *  ✔ Each type can do everything the one above it can (and more)
 *  ✔ Random Access is the most powerful → std::sort needs it
 *    (that is why list has its own .sort())
 *  ✔ C++20 adds "Contiguous" (vector, array, string) — elements are
 *    side by side in memory
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   BASIC
 *   ─────
 *   begin()               ─► Pehle element ka iterator
 *   end()                 ─► Last element ke BAAD ka iterator
 *
 *   REVERSE
 *   ───────
 *   rbegin()              ─► Last element ka reverse iterator
 *   rend()                ─► Pehle element se PEHLE (reverse sentinel)
 *
 *   CONSTANT
 *   ────────
 *   cbegin() / cend()     ─► Read-only forward
 *   crbegin() / crend()   ─► Read-only reverse
 *
 *   OPERATIONS
 *   ──────────
 *   advance(it, n)        ─► Iterator ko N steps aage/peeche move karo
 *   next(it, n)           ─► N steps aage wala naya iterator lo
 *   prev(it, n)           ─► N steps peeche wala naya iterator lo
 *   distance(a, b)        ─► Do iterators ke beech distance nikalo
 *
 *   ITERATOR ADAPTORS
 *   ─────────────────
 *   back_inserter(c)      ─► iterator that calls push_back on writing
 *   front_inserter(c)     ─► iterator that calls push_front on writing
 *   inserter(c, pos)      ─► iterator that calls insert at pos
 *   istream_iterator<T>   ─► reads values from an input stream
 *   ostream_iterator<T>   ─► writes values to an output stream
 *   make_move_iterator()  ─► moves elements instead of copying
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  RULES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Always loop with  it != c.end()
 *  ✔ list / map / set → use advance() / next(), "it + 3" does not work
 *  ✔ Use cbegin() when you only want to read
 *  ✔ map iterator: it->first (key), it->second (value)
 *  ⚠ Never do *end() — undefined behaviour
 *  ⚠ After a vector re-allocates (push_back, insert), OLD iterators are
 *    INVALID — get fresh ones
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterator types — random access vs bidirectional
│  ✔ vector → random access: jump (it + 2) and index (it[3]) allowed
│  ✔ list   → bidirectional: only ++ and --
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <list>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};
    auto it1 = v.begin();
    cout << *(it1 + 2) << endl;               // 30   (jump allowed)
    cout << it1[3] << endl;                   // 40   (index allowed)

    list<int> l = {10, 20, 30};
    auto it2 = l.begin();
    ++it2;                                    // forward
    --it2;                                    // backward
    cout << *it2 << endl;                     // 10
    // it2 + 2;   ❌ error: list can't jump

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  begin() ->  container.begin();
│              std::begin(container);   // global, works on C-arrays too
│  ✔ Iterator to the FIRST element
│  ✔ *it reads/changes the value, ++it moves forward
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};

    auto it = v.begin();
    cout << *it << endl;                      // 10

    *it = 99;                                 // change through iterator
    cout << v[0] << endl;                     // 99

    ++it;
    cout << *it << endl;                      // 20

    int arr[] = {7, 8, 9};
    cout << *begin(arr) << endl;              // 7   (std::begin on C-array)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  end() ->  container.end();
│  ✔ Points ONE PLACE AFTER the last element ("past-the-end")
│  ✔ Used as the stop condition:  it != v.end()
│  ⚠ *v.end() → undefined behaviour
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};

    auto it = v.end();
    --it;                                     // step back to the last
    cout << *it << endl;                      // 50

    for (auto i = v.begin(); i != v.end(); ++i)
        cout << *i << " ";                    // 10 20 30 40 50
    cout << endl;

    // cout << *v.end();   ❌ undefined behaviour

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  rbegin() ->  container.rbegin();
│  ✔ Reverse iterator to the LAST element
│  ✔ ++ moves BACKWARD (opposite of a normal iterator)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};

    auto rit = v.rbegin();
    cout << *rit << endl;                     // 50

    ++rit;
    cout << *rit << endl;                     // 40

    for (auto i = v.rbegin(); i != v.rend(); ++i)
        cout << *i << " ";                    // 50 40 30 20 10

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  rend() ->  container.rend();
│  ✔ Points one place BEFORE the first element (reverse "end")
│  ⚠ *rend() → undefined behaviour
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};

    auto rit = v.rend();
    --rit;                                    // step back → first element
    cout << *rit << endl;                     // 10

    // reverse iterator → normal iterator with .base()
    auto r = v.rbegin() + 1;                  // points to 40
    cout << *(r.base() - 1) << endl;          // 40

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  cbegin() | cend() ->  container.cbegin();     container.cend();
│  ✔ 'c' = constant → you can READ, not CHANGE
│  ✔ Protects from accidental changes
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};

    auto cit = v.cbegin();
    cout << *cit << endl;                     // 10
    // *cit = 99;   ❌ error: read-only

    for (auto i = v.cbegin(); i != v.cend(); ++i)
        cout << *i << " ";                    // 10 20 30 40 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  crbegin() | crend() ->  container.crbegin();    container.crend();
│  ✔ rbegin() + cbegin() together → reverse AND read-only
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};

    for (auto i = v.crbegin(); i != v.crend(); ++i)
        cout << *i << " ";                    // 50 40 30 20 10

    // *v.crbegin() = 99;   ❌ error: const

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  advance() ->  advance(it, n);      // n steps forward
│                advance(it, -n);     // n steps back (bidirectional / random)
│  ✔ Moves the SAME iterator (changes it), returns nothing
│  ✔ Works on every container (on list it walks step by step)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <list>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};
    auto it = v.begin();

    advance(it, 2);
    cout << *it << endl;                      // 30

    advance(it, -1);
    cout << *it << endl;                      // 20

    list<int> l = {10, 20, 30, 40};
    auto lit = l.begin();
    advance(lit, 3);                          // list: it + 3 not allowed
    cout << *lit << endl;                     // 40

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  next() ->  next(it);        // 1 step forward
│             next(it, n);     // n steps forward
│  ✔ Returns a NEW iterator — the original does NOT move
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};
    auto it = v.begin();

    auto it2 = next(it);
    cout << *it << endl;                      // 10   (unchanged)
    cout << *it2 << endl;                     // 20

    cout << *next(it, 3) << endl;             // 40

    // skip the first element
    for (auto p = next(v.begin()); p != v.end(); ++p)
        cout << *p << " ";                    // 20 30 40 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  prev() ->  prev(it);        // 1 step back
│             prev(it, n);     // n steps back
│  ✔ Returns a NEW iterator — original does not move
│  ✔ prev(c.end()) = cleanest way to reach the last element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};

    cout << *prev(v.end()) << endl;           // 50
    cout << *prev(v.end(), 2) << endl;        // 40

    // latest entry of a sorted log (map has no back())
    map<string, string> log {{"09:00", "login"}, {"09:30", "upload"}};
    cout << prev(log.end())->second << endl;  // upload

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  distance() ->  distance(first, last);
│  ✔ How many steps from first to last
│  ✔ O(1) for random access (just subtraction), O(n) for list etc.
│  ✔ Index of a found element:  distance(v.begin(), it)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};
    cout << distance(v.begin(), v.end()) << endl;     // 5

    auto it = find(v.begin(), v.end(), 40);
    cout << distance(v.begin(), it) << endl;  // 3   (index of 40)

    list<int> l = {1, 2, 3};
    cout << distance(l.begin(), l.end()) << endl;     // 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterator arithmetic (random access only)
│  ✔ it + n,  it - n,  it1 - it2,  it[n],  it1 < it2
│  ✔ Only for vector, deque, array, string
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};
    auto a = v.begin(), b = v.end();

    cout << *(a + 3) << endl;                 // 40
    cout << *(b - 2) << endl;                 // 40
    cout << b - a << endl;                    // 5
    cout << a[1] << endl;                     // 20
    cout << boolalpha << (a < b) << endl;     // true

    // middle element (binary search style)
    auto mid = a + (b - a) / 2;
    cout << *mid << endl;                     // 30

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterators + algorithms
│  ✔ Every algorithm takes a RANGE [first, last)
│  ✔ Use part of a container by passing different iterators
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {50, 20, 40, 10, 30};

    sort(v.begin(), v.begin() + 3);           // only first 3
    for (int x : v) cout << x << " ";         // 20 40 50 10 30
    cout << endl;

    sort(v.begin(), v.end());
    for (int x : v) cout << x << " ";         // 10 20 30 40 50
    cout << endl;

    reverse(v.begin(), v.end());
    for (int x : v) cout << x << " ";         // 50 40 30 20 10
    cout << endl;

    auto it = find(v.begin(), v.end(), 30);
    if (it != v.end()) cout << "found " << *it << endl;   // found 30

    cout << count(v.begin(), v.end(), 20) << endl;        // 1

    fill(v.begin(), v.begin() + 2, 0);
    for (int x : v) cout << x << " ";         // 0 0 30 20 10

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  back_inserter() | front_inserter() | inserter() ->
│      back_inserter(c);        // writes → c.push_back(x)
│      front_inserter(c);       // writes → c.push_front(x)
│      inserter(c, pos);        // writes → c.insert(pos, x)
│  ✔ Lets algorithms ADD elements instead of overwriting
│  ⚠ copy(a.begin(), a.end(), b.begin()) on an EMPTY b is a bug —
│    use back_inserter(b)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
#include <set>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<int> src = {1, 2, 3};

    vector<int> v;                            // empty
    copy(src.begin(), src.end(), back_inserter(v));
    for (int x : v) cout << x << " ";         // 1 2 3
    cout << endl;

    deque<int> d;
    copy(src.begin(), src.end(), front_inserter(d));
    for (int x : d) cout << x << " ";         // 3 2 1
    cout << endl;

    set<int> s;
    copy(src.begin(), src.end(), inserter(s, s.end()));
    cout << s.size() << endl;                 // 3

    // keep only paid orders (amount > 0) into a new list
    vector<int> orders = {250, 0, 120, 0, 90};
    vector<int> paid;
    copy_if(orders.begin(), orders.end(), back_inserter(paid),
            [](int a) { return a > 0; });
    for (int x : paid) cout << x << " ";      // 250 120 90

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  ostream_iterator | istream_iterator ->
│      ostream_iterator<T>(cout, " ");     // write with separator
│      istream_iterator<T>(stream);        // read values
│      istream_iterator<T>()               // end of stream
│  ✔ Treat input / output like a container → use algorithms on it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30};

    // print a whole vector in one line
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, ", "));
    cout << endl;                             // 10, 20, 30,

    // read numbers from text (like reading a line of input)
    istringstream input("5 8 13 21");
    vector<int> nums(istream_iterator<int>(input), {});
    cout << nums.size() << " " << nums.back() << endl;    // 4 21

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  make_move_iterator() ->  make_move_iterator(it);
│  ✔ Reading from it MOVES the element (no copy) — fast for big objects
│  ⚠ The source elements are left empty after moving
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <iterator>
using namespace std;

int main() {

    vector<string> src = {"big file 1", "big file 2"};

    vector<string> dst(make_move_iterator(src.begin()),
                       make_move_iterator(src.end()));

    cout << dst[0] << endl;                   // big file 1
    cout << "[" << src[0] << "]" << endl;     // []   (moved out)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterators per container — list, map, set
│  ✔ list → bidirectional (++, --)
│  ✔ map  → it->first (key), it->second (value, can change)
│  ✔ set  → values are read-only (would break the sorting)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <map>
#include <set>
#include <string>
using namespace std;

int main() {

    list<int> l = {10, 20, 30};
    auto lit = l.end();
    --lit;
    cout << *lit << endl;                     // 30

    map<string, int> stock = {{"pen", 10}, {"book", 5}};
    for (auto it = stock.begin(); it != stock.end(); ++it) {
        it->second += 1;                      // value can change
        cout << it->first << ":" << it->second << " ";    // book:6 pen:11
    }
    cout << endl;

    set<int> s = {30, 10, 20};
    for (auto it = s.rbegin(); it != s.rend(); ++it)
        cout << *it << " ";                   // 30 20 10
    // *s.begin() = 99;   ❌ error: set values are read-only

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterator invalidation — the classic bug
│  ✔ vector: push_back / insert may move ALL elements → old iterators die
│  ✔ erase(it) kills it → use the iterator that erase() RETURNS
│  ✔ list / map / set: only the erased element's iterator dies
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5, 6};

    // ❌ wrong:  for (it...) if (even) v.erase(it);  ++it  → crash
    // ✔ right:
    for (auto it = v.begin(); it != v.end(); ) {
        if (*it % 2 == 0) it = v.erase(it);   // erase gives next valid it
        else ++it;
    }
    for (int x : v) cout << x << " ";         // 1 3 5
    cout << endl;

    // after push_back, re-take iterators
    v.reserve(v.size());                      // capacity == size now
    auto first = v.begin();
    v.push_back(7);                           // may re-allocate
    first = v.begin();                        // get a fresh one
    cout << *first << endl;                   // 1

    return 0;
}

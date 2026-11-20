/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  std::deque  (Double-Ended Queue)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::deque?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ deque (say "deck") = Double-Ended QUEue
 *  ✔ Fast add / remove at BOTH ends — front and back — O(1)
 *  ✔ Also has index access d[i] / d.at(i) — O(1)
 *  ✔ Like a mix of vector (index access) and list (fast front insert)
 *  ✔ Inside: many small fixed-size blocks + a map of pointers to them
 *    (so memory is NOT one single contiguous block like vector)
 *  ✔ Default container behind stack and queue
 *
 *              push_front()                       push_back()
 *                  ▼                                  ▼
 *               ┌─────┬─────┬─────┬─────┬─────┐
 *   pop_front ◄─│  5  │ 10  │ 20  │ 30  │ 40  │─► pop_back
 *               └─────┴─────┴─────┴─────┴─────┘
 *               front()   d[1]  d[2]  d[3]  back()
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <deque>
 *        deque<type> name;
 *        deque<type> name(size, value);
 *        deque<type> name(first, last);      // from a range
 *        deque<type> name(other);            // copy
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ELEMENT ACCESS
 *   ──────────────
 *   at()                  ─► Returns a reference to the element at a specific
 *                            index.
 *   [i]                   ─► Returns the element at index i (no bounds check).
 *   front()               ─► Returns a reference to the first element in the
 *                            deque.
 *   back()                ─► Returns a reference to the last element in the
 *                            deque.
 *
 *   CAPACITY
 *   ────────
 *   empty()               ─► Returns true if the deque is empty, false
 *                            otherwise.
 *   size()                ─► Returns the number of elements in the deque.
 *   resize()              ─► Changes the number of elements stored.
 *   shrink_to_fit()       ─► Reduces memory usage by freeing unused memory.
 *
 *   MODIFIERS
 *   ─────────
 *   push_front()          ─► Adds an element to the front of the deque.
 *   push_back()           ─► Adds an element to the back of the deque.
 *   pop_front()           ─► Removes the front element from the deque.
 *   pop_back()            ─► Removes the back element from the deque.
 *   emplace_front()       ─► Constructs an element in place at the front of
 *                            the deque.
 *   emplace_back()        ─► Constructs an element in place at the back of the
 *                            deque.
 *   insert()              ─► Inserts an element at a specific position in the
 *                            deque.
 *   erase()               ─► Removes elements from a specific position in the
 *                            deque.
 *   clear()               ─► Removes all elements from the deque.
 *   swap()                ─► Exchanges the contents of the deque with another
 *                            deque of the same type.
 *
 *   ITERATORS
 *   ─────────
 *   begin() / end()       ─► returns an iterator to the beginning / end.
 *   rbegin() / rend()     ─► returns a reverse iterator to the beginning /
 *                            end.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  deque  vs  vector                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT               deque              vector
 *   ──────────────────  ─────────────────  ─────────────────
 *   push_front          O(1)  ✔            O(n)  (shift all)
 *   push_back           O(1)               O(1)
 *   d[i]                O(1)               O(1)  (a bit faster)
 *   Memory              blocks             one contiguous block
 *   data() pointer      NO                 YES
 *   capacity/reserve    NO                 YES
 *
 *  ✔ Need fast insert/remove at the FRONT too → deque
 *  ✔ Only at the back → vector
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & initialize
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
#include <vector>
using namespace std;

int main() {

    deque<int> d1;                            // empty
    deque<int> d2(3, 7);                      // 7 7 7
    deque<int> d3 {1, 2, 3, 4};               // values
    vector<int> v {9, 8, 7};
    deque<int> d4(v.begin(), v.end());        // from a vector
    deque<int> d5(d3);                        // copy

    cout << d1.size() << endl;                // 0
    for (int x : d2) cout << x << " ";        // 7 7 7
    cout << endl;
    for (int x : d4) cout << x << " ";        // 9 8 7
    cout << endl;
    for (int x : d5) cout << x << " ";        // 1 2 3 4

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_front() | push_back() ->  d.push_front(value);     d.push_back(value);
│  ✔ Add at the front / back — both O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> d;
    d.push_back(20);
    d.push_back(30);
    d.push_front(10);
    d.push_front(5);

    for (int x : d) cout << x << " ";         // 5 10 20 30
    cout << endl;

    // VIP customer goes to the front of the line
    deque<int> line {101, 102, 103};
    line.push_front(999);                     // VIP
    line.push_back(104);                      // normal
    for (int x : line) cout << x << " ";      // 999 101 102 103 104

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop_front() | pop_back() ->  d.pop_front();     d.pop_back();
│  ✔ Remove the first / last element (return nothing)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> d {10, 20, 30, 40};

    d.pop_front();
    for (int x : d) cout << x << " ";         // 20 30 40
    cout << endl;

    d.pop_back();
    for (int x : d) cout << x << " ";         // 20 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  front() | back() ->  d.front();     d.back();
│  ✔ First / last element — read or change
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> d {10, 20, 30};

    cout << d.front() << endl;                // 10
    cout << d.back() << endl;                 // 30

    d.front() = 1;
    d.back()  = 3;
    for (int x : d) cout << x << " ";         // 1 20 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  at()  and  [ ] ->  d.at(i);    // safe, throws out_of_range
│                     d[i];       // fast, no check
│  ✔ Index access works (unlike list / queue)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
#include <stdexcept>
using namespace std;

int main() {

    deque<int> d {10, 20, 30, 40};

    cout << d.at(0) << endl;                  // 10
    cout << d[2] << endl;                     // 30

    d[1] = 25;
    for (size_t i = 0; i < d.size(); i++) cout << d[i] << " ";   // 10 25 30 40
    cout << endl;

    try {
        d.at(10);
    } catch (const out_of_range&) {
        cout << "bad index" << endl;          // bad index
    }

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() | size() ->  d.empty();    d.size();
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> d;
    cout << d.empty() << endl;                // 1
    cout << d.size() << endl;                 // 0

    d.push_front(10);
    d.push_back(20);
    cout << d.empty() << endl;                // 0
    cout << d.size() << endl;                 // 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  resize() | shrink_to_fit() ->
│      d.resize(n);    d.resize(n, value);    d.shrink_to_fit();
│  ✔ resize → bigger adds at end, smaller cuts from end
│  ✔ shrink_to_fit → asks to free unused memory
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> d {1, 2, 3};

    d.resize(5, 9);
    for (int x : d) cout << x << " ";         // 1 2 3 9 9
    cout << endl;

    d.resize(2);
    for (int x : d) cout << x << " ";         // 1 2
    cout << endl;

    d.shrink_to_fit();
    cout << d.size() << endl;                 // 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace_front() | emplace_back() ->
│      d.emplace_front(args...);    d.emplace_back(args...);
│  ✔ Build a new element directly at the front / back
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
#include <string>
using namespace std;

int main() {

    deque<string> d;
    d.emplace_front("Hello");
    d.emplace_back("World");
    cout << d.front() << " " << d.back() << endl;     // Hello World

    deque<string> stars;
    stars.emplace_back(3, '*');               // string(3, '*')
    stars.emplace_front(1, '#');              // string(1, '#')
    for (const string& s : stars) cout << s << " ";   // # ***

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert() ->  d.insert(pos, value);
│               d.insert(pos, n, value);
│               d.insert(pos, {a, b});
│  ✔ Adds BEFORE pos
│  ⚠ In the middle it is O(n) — fast only near the ends
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> d {10, 20};

    d.insert(d.begin() + 1, 15);
    for (int x : d) cout << x << " ";         // 10 15 20
    cout << endl;

    d.insert(d.end(), 2, 99);
    for (int x : d) cout << x << " ";         // 10 15 20 99 99
    cout << endl;

    d.insert(d.begin(), {1, 2});
    for (int x : d) cout << x << " ";         // 1 2 10 15 20 99 99

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  erase() ->  d.erase(pos);           d.erase(first, last);
│  ✔ Removes one element or a range
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> d {10, 20, 30, 40, 50};

    d.erase(d.begin() + 1);                   // remove 20
    for (int x : d) cout << x << " ";         // 10 30 40 50
    cout << endl;

    d.erase(d.begin(), d.begin() + 2);        // remove first two
    for (int x : d) cout << x << " ";         // 40 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  clear() | swap() ->  d.clear();      d1.swap(d2);
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> d1 {1, 2, 3};
    deque<int> d2 {10, 20};

    d1.swap(d2);
    for (int x : d1) cout << x << " ";        // 10 20
    cout << endl;
    for (int x : d2) cout << x << " ";        // 1 2 3
    cout << endl;

    d1.clear();
    cout << d1.size() << endl;                // 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterators + algorithms
│  ✔ deque iterators are RANDOM ACCESS → std::sort works
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
#include <algorithm>
using namespace std;

int main() {

    deque<int> d {40, 10, 30, 20};

    sort(d.begin(), d.end());
    for (int x : d) cout << x << " ";         // 10 20 30 40
    cout << endl;

    for (auto it = d.rbegin(); it != d.rend(); ++it)
        cout << *it << " ";                   // 40 30 20 10

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  deque as a stack and as a queue
│  ✔ Stack : push_front + pop_front  (or push_back + pop_back)
│  ✔ Queue : push_back  + pop_front
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> st;                            // as STACK
    st.push_front(10);
    st.push_front(20);
    cout << st.front() << endl;               // 20
    st.pop_front();
    cout << st.front() << endl;               // 10

    deque<int> q;                             // as QUEUE
    q.push_back(10);
    q.push_back(20);
    cout << q.front() << endl;                // 10
    q.pop_front();
    cout << q.front() << endl;                // 20

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — recent history (keep only last N)
│  ✔ New item at front, oldest removed from back when too many
│  ✔ Used for "recently viewed products", recent searches, chat history
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
#include <string>
using namespace std;

int main() {

    deque<string> recent;
    const size_t LIMIT = 3;

    for (string item : {"Phone", "Laptop", "Shoes", "Watch"}) {
        recent.push_front(item);
        if (recent.size() > LIMIT) recent.pop_back();
    }

    for (const string& s : recent) cout << s << " ";  // Watch Shoes Laptop

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — sliding window maximum
│  ✔ Max temperature for every 3-day window, in O(n)
│  ✔ deque keeps indexes of useful values (big ones) — front = max
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
#include <vector>
using namespace std;

int main() {

    vector<int> temp {30, 32, 28, 35, 31, 29, 36};
    int k = 3;
    deque<int> dq;                            // indexes

    for (int i = 0; i < (int)temp.size(); i++) {
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();   // too old
        while (!dq.empty() && temp[dq.back()] <= temp[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) cout << temp[dq.front()] << " ";  // 32 35 35 35 36
    }

    return 0;
}

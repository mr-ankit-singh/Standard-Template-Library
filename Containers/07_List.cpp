/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     std::list  (Doubly Linked List)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::list?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A DOUBLY linked list — each node knows its NEXT and PREVIOUS node
 *  ✔ Can move FORWARD and BACKWARD
 *  ✔ Nodes are spread in memory (NOT contiguous)
 *  ✔ Insert / delete anywhere is O(1) once you have an iterator
 *  ✔ No index: lst[2] does NOT work → slow random access O(n)
 *  ✔ Iterators stay VALID after insert/erase of OTHER elements
 *    (vector can't promise this)
 *
 *        NULL ◄──┬──────┬────┬──────┐  ┌──────┬────┬──────┐
 *                │ prev │ 10 │ next ├─►│ prev │ 20 │ next ├─► NULL
 *                └──────┴────┴──────┘◄─┤      │    │      │
 *                                      └──────┴────┴──────┘
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <list>
 *        list<type> name;
 *
 *  When to use list?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Lots of insert/delete in the MIDDLE (e.g. playlist, undo history)
 *  ✔ Need to MOVE elements between lists fast (splice)
 *  ✔ Need iterators that don't break
 *  ⚠ Otherwise prefer vector — it is usually faster (cache friendly)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARE  &  INITIALIZE                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   METHOD                     RESULT
 *   ─────────────────────────  ─────────────────────
 *   list<int> l;               empty
 *   list<int> l(7);            7 zeros
 *   list<int> l(5, 10);        5 times 10
 *   list<int> l {1, 2, 3};     1 2 3
 *   list<int> l2(l);           copy of l
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ELEMENT ACCESS
 *   ──────────────
 *   front()               ─► Returns first element
 *   back()                ─► Returns last element
 *
 *   CAPACITY
 *   ────────
 *   empty()               ─► Check whether list is empty
 *   size()                ─► Number of elements in list
 *   max_size()            ─► Maximum possible elements
 *
 *   MODIFIERS
 *   ─────────
 *   assign()              ─► Assign new content
 *   push_back()           ─► Insert at end
 *   push_front()          ─► Insert at beginning
 *   pop_back()            ─► Delete last element
 *   pop_front()           ─► Delete first element
 *   insert()              ─► Insert before iterator position
 *   emplace()             ─► Construct and insert at position
 *   emplace_back()        ─► Construct and insert at end
 *   emplace_front()       ─► Construct and insert at beginning
 *   erase()               ─► Remove element at iterator position or range
 *   swap()                ─► Swap two lists
 *   resize()              ─► Change size of list
 *   clear()               ─► Remove all elements
 *
 *   OPERATIONS
 *   ──────────
 *   splice()              ─► Insert another list into this list
 *   remove()              ─► Remove elements with specific value
 *   remove_if()           ─► Remove elements fulfilling condition
 *   unique()              ─► Remove duplicate values
 *   merge()               ─► Merge two sorted lists
 *   sort()                ─► Sort elements in list
 *   reverse()             ─► Reverse the order of elements
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & initialize
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l;                              // empty
    list<int> l1(7);                          // 7 zeros
    list<int> l2(5, 10);                      // 5 times 10
    list<int> l3 {1, 2, 3};                   // values
    list<int> l4(l3);                         // copy

    cout << l.size() << endl;                 // 0
    for (int v : l1) cout << v << " ";        // 0 0 0 0 0 0 0
    cout << endl;
    for (int v : l2) cout << v << " ";        // 10 10 10 10 10
    cout << endl;
    for (int v : l4) cout << v << " ";        // 1 2 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Traverse — forward and backward
│  ✔ begin()/end()   → forward
│  ✔ rbegin()/rend() → backward (list CAN go back, forward_list can't)
│  ✔ --it also works (bidirectional iterator)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> lst {10, 20, 30, 40, 50};

    for (int v : lst) cout << v << " ";       // 10 20 30 40 50
    cout << endl;

    for (auto it = lst.begin(); it != lst.end(); ++it)
        cout << *it << " ";                   // 10 20 30 40 50
    cout << endl;

    for (auto it = lst.rbegin(); it != lst.rend(); ++it)
        cout << *it << " ";                   // 50 40 30 20 10
    cout << endl;

    auto it = lst.end();
    --it;                                     // step back to last
    cout << *it << endl;                      // 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  front() | back() ->  lst.front();    lst.back();
│  ✔ First / last element — read or change
│  ⚠ Not on an empty list
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <string>
using namespace std;

int main() {

    list<int> lst {10, 20, 30, 40, 50};
    cout << lst.front() << endl;              // 10
    cout << lst.back() << endl;               // 50

    lst.front() = 99;
    lst.back()  = 11;
    for (int v : lst) cout << v << " ";       // 99 20 30 40 11
    cout << endl;

    // train route: start and end station
    list<string> route {"Delhi", "Agra", "Jhansi", "Bhopal"};
    cout << route.front() << " → " << route.back() << endl;   // Delhi → Bhopal

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() ->  lst.empty();
│  ✔ 1 if no elements, else 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l1 {10, 20, 30};
    list<int> l2;

    cout << l1.empty() << endl;               // 0
    cout << l2.empty() << endl;               // 1

    l1.clear();
    cout << l1.empty() << endl;               // 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  size() ->  lst.size();
│  ✔ Number of elements — O(1) since C++11
│  ✔ list HAS size(), forward_list does NOT
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l1 {10, 20, 30, 40, 50};
    list<int> l2;

    cout << l1.size() << endl;                // 5
    cout << l2.size() << endl;                // 0

    l2.push_back(1);
    l2.push_back(2);
    cout << l2.size() << endl;                // 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  max_size() ->  lst.max_size();
│  ✔ Biggest number of elements possible (very large)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> li;
    cout << li.max_size() << endl;            // 768614336404564650  (g++)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  assign() ->  lst.assign({1, 2, 3});
│               lst.assign(n, value);
│               lst.assign(other.begin(), other.end());
│  ✔ Old values removed, new ones put in
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l1, l2, l3;

    l1.assign({1, 2, 3, 4, 5});
    for (int v : l1) cout << v << " ";        // 1 2 3 4 5
    cout << endl;

    l2.assign(4, 7);
    for (int v : l2) cout << v << " ";        // 7 7 7 7
    cout << endl;

    l3.assign(l1.begin(), l1.end());
    for (int v : l3) cout << v << " ";        // 1 2 3 4 5

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_back() ->  lst.push_back(value);
│  ✔ Adds at the END,  O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <string>
using namespace std;

int main() {

    list<int> l;
    l.push_back(10);
    l.push_back(20);
    l.push_back(30);
    for (int v : l) cout << v << " ";         // 10 20 30
    cout << endl;

    // playlist: add songs one by one
    list<string> playlist;
    playlist.push_back("Kesariya");
    playlist.push_back("Tum Hi Ho");
    playlist.push_back("Believer");
    for (const string& s : playlist) cout << s << " | ";  // Kesariya | Tum Hi Ho | Believer |

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_front() ->  lst.push_front(value);
│  ✔ Adds at the FRONT,  O(1)  (vector can't do this fast)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l {30, 40, 50};

    l.push_front(20);
    for (int v : l) cout << v << " ";         // 20 30 40 50
    cout << endl;

    l.push_front(10);
    l.push_front(5);
    for (int v : l) cout << v << " ";         // 5 10 20 30 40 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop_back() ->  lst.pop_back();
│  ✔ Removes the LAST element (returns nothing)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l {10, 20, 30, 40, 50};

    l.pop_back();
    for (int v : l) cout << v << " ";         // 10 20 30 40
    cout << endl;

    l.pop_back();
    l.pop_back();
    for (int v : l) cout << v << " ";         // 10 20

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop_front() ->  lst.pop_front();
│  ✔ Removes the FIRST element,  O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <string>
using namespace std;

int main() {

    list<int> l {10, 20, 30, 40, 50};
    l.pop_front();
    for (int v : l) cout << v << " ";         // 20 30 40 50
    cout << endl;

    // ticket counter: serve people from the front
    list<string> line {"Asha", "Bunty", "Chetan"};
    cout << "Serving " << line.front() << endl;   // Serving Asha
    line.pop_front();
    cout << "Next: " << line.front() << endl;     // Next: Bunty

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert() ->  lst.insert(pos, value);
│               lst.insert(pos, n, value);
│               lst.insert(pos, {1, 2, 3});
│  ✔ Adds BEFORE pos,  O(1)  (no shifting like vector)
│  ✔ Returns iterator to the new element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <iterator>
using namespace std;

int main() {

    list<int> l1 {10, 20, 30, 40};
    l1.insert(l1.begin(), 5);
    for (int v : l1) cout << v << " ";        // 5 10 20 30 40
    cout << endl;

    list<int> l2 {10, 20, 30};
    l2.insert(l2.end(), 99);
    for (int v : l2) cout << v << " ";        // 10 20 30 99
    cout << endl;

    list<int> l3 {10, 20, 30};
    l3.insert(l3.begin(), 3, 7);
    for (int v : l3) cout << v << " ";        // 7 7 7 10 20 30
    cout << endl;

    list<int> l4 {10, 20, 30};
    l4.insert(next(l4.begin(), 2), {1, 2});   // before index 2
    for (int v : l4) cout << v << " ";        // 10 20 1 2 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace() ->  lst.emplace(pos, args...);
│  ✔ Like insert(), but builds the element in place
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l {10, 20, 30, 40};

    l.emplace(l.begin(), 5);
    for (int v : l) cout << v << " ";         // 5 10 20 30 40
    cout << endl;

    l.emplace(l.end(), 99);
    for (int v : l) cout << v << " ";         // 5 10 20 30 40 99

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace_back() ->  lst.emplace_back(args...);
│  ✔ Builds a new element at the END (pass constructor arguments)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <string>
using namespace std;

struct Order {
    int id;
    string item;
    Order(int i, string s) : id(i), item(s) {}
};

int main() {

    list<int> l {10, 20, 30};
    l.emplace_back(40);
    for (int v : l) cout << v << " ";         // 10 20 30 40
    cout << endl;

    // food delivery: incoming orders
    list<Order> orders;
    orders.emplace_back(101, "Pizza");
    orders.emplace_back(102, "Burger");
    for (const Order& o : orders)
        cout << "#" << o.id << " " << o.item << "  ";     // #101 Pizza  #102 Burger

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace_front() ->  lst.emplace_front(args...);
│  ✔ Builds a new element at the FRONT
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l {10, 20, 30};

    l.emplace_front(5);
    for (int v : l) cout << v << " ";         // 5 10 20 30
    cout << endl;

    l.emplace_front(2);
    l.emplace_front(1);
    for (int v : l) cout << v << " ";         // 1 2 5 10 20 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  erase() ->  lst.erase(pos);             // remove one
│              lst.erase(first, last);     // remove range [first, last)
│  ✔ O(1) for one element
│  ✔ Returns iterator to the element AFTER the removed one
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <iterator>
using namespace std;

int main() {

    list<int> l {10, 20, 30, 40, 50};

    l.erase(l.begin());                       // remove first
    for (int v : l) cout << v << " ";         // 20 30 40 50
    cout << endl;

    l.erase(next(l.begin()), prev(l.end()));  // keep first + last
    for (int v : l) cout << v << " ";         // 20 50
    cout << endl;

    // remove out-of-stock items while looping
    list<int> stock {5, 0, 12, 0, 7};
    for (auto it = stock.begin(); it != stock.end(); ) {
        if (*it == 0) it = stock.erase(it);
        else ++it;
    }
    for (int v : stock) cout << v << " ";     // 5 12 7

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() ->  l1.swap(l2);
│  ✔ Exchanges all elements, sizes can differ,  O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l1 {1, 2, 3};
    list<int> l2 {10, 20, 30, 40};

    l1.swap(l2);
    for (int v : l1) cout << v << " ";        // 10 20 30 40
    cout << endl;
    for (int v : l2) cout << v << " ";        // 1 2 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  resize() ->  lst.resize(n);          lst.resize(n, value);
│  ✔ Bigger → adds at end,  smaller → cuts from end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l1 {10, 20, 30};
    l1.resize(5);
    for (int v : l1) cout << v << " ";        // 10 20 30 0 0
    cout << endl;

    list<int> l2 {10, 20, 30};
    l2.resize(5, 99);
    for (int v : l2) cout << v << " ";        // 10 20 30 99 99
    cout << endl;

    list<int> l3 {10, 20, 30, 40, 50};
    l3.resize(2);
    for (int v : l3) cout << v << " ";        // 10 20

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  clear() ->  lst.clear();
│  ✔ Removes ALL elements → size 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l {10, 20, 30, 40, 50};

    cout << l.size() << endl;                 // 5
    l.clear();
    cout << l.size() << endl;                 // 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  splice() ->  l1.splice(pos, l2);                 // whole l2
│               l1.splice(pos, l2, it);             // one element
│               l1.splice(pos, l2, first, last);    // a range
│  ✔ MOVES nodes from l2 into l1 BEFORE pos — no copying
│  ✔ Moved elements disappear from l2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <iterator>
using namespace std;

int main() {

    list<int> l1 {1, 2, 3};
    list<int> l2 {10, 20, 30};
    l1.splice(next(l1.begin()), l2);          // before 2
    for (int v : l1) cout << v << " ";        // 1 10 20 30 2 3
    cout << endl;
    cout << l2.size() << endl;                // 0

    list<int> a {1, 2, 3};
    list<int> b {10, 20, 30};
    a.splice(a.end(), b, b.begin());          // move only 10
    for (int v : a) cout << v << " ";         // 1 2 3 10
    cout << endl;
    for (int v : b) cout << v << " ";         // 20 30
    cout << endl;

    // move a song to the top of the playlist (same list!)
    list<int> songs {1, 2, 3, 4, 5};
    auto it = next(songs.begin(), 3);         // song 4
    songs.splice(songs.begin(), songs, it);
    for (int v : songs) cout << v << " ";     // 4 1 2 3 5

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  remove() ->  lst.remove(value);
│  ✔ Removes EVERY element equal to value
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l {10, 40, 20, 40, 30, 40, 50};

    l.remove(40);
    for (int v : l) cout << v << " ";         // 10 20 30 50
    cout << endl;

    l.remove(99);                             // not there → no change
    for (int v : l) cout << v << " ";         // 10 20 30 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  remove_if() ->  lst.remove_if([](T x) { return condition; });
│  ✔ Removes every element where the condition is true
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <string>
using namespace std;

struct Task {
    string name;
    bool done;
};

int main() {

    list<int> l {1, 2, 3, 4, 5, 6, 7, 8};
    l.remove_if([](int x) { return x % 2 == 0; });
    for (int v : l) cout << v << " ";         // 1 3 5 7
    cout << endl;

    // to-do app: clear completed tasks
    list<Task> todo {{"Study", true}, {"Gym", false}, {"Shop", true}};
    todo.remove_if([](const Task& t) { return t.done; });
    for (const Task& t : todo) cout << t.name << " ";     // Gym

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  unique() ->  lst.unique();
│  ✔ Removes duplicates that are NEXT TO each other
│  ⚠ For all duplicates: sort() first, then unique()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l1 {10, 10, 20, 20, 20, 30, 10};
    l1.unique();
    for (int v : l1) cout << v << " ";        // 10 20 30 10
    cout << endl;

    list<int> l2 {30, 10, 20, 10, 30, 20};
    l2.sort();
    l2.unique();
    for (int v : l2) cout << v << " ";        // 10 20 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  merge() ->  l1.merge(l2);
│  ✔ Joins two SORTED lists into one sorted list, l2 becomes empty
│  ⚠ Both must already be sorted
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l1 {10, 20, 30, 40};
    list<int> l2 {15, 25, 35, 55};

    l1.merge(l2);
    for (int v : l1) cout << v << " ";        // 10 15 20 25 30 35 40 55
    cout << endl;
    cout << l2.empty() << endl;               // 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  sort() ->  lst.sort();                    // ascending
│             lst.sort(greater<int>());      // descending
│             lst.sort(compareFunction);     // custom
│  ✔ std::sort() does NOT work on list → use lst.sort()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <string>
#include <functional>
using namespace std;

struct Player {
    string name;
    int score;
};

int main() {

    list<int> l {10, 90, 20, 80, 30};
    l.sort();
    for (int v : l) cout << v << " ";         // 10 20 30 80 90
    cout << endl;

    l.sort(greater<int>());
    for (int v : l) cout << v << " ";         // 90 80 30 20 10
    cout << endl;

    // game leaderboard
    list<Player> board {{"Zed", 300}, {"Ana", 900}, {"Max", 650}};
    board.sort([](const Player& a, const Player& b) {
        return a.score > b.score;
    });
    for (const Player& p : board) cout << p.name << " ";  // Ana Max Zed

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reverse() ->  lst.reverse();
│  ✔ Flips the order of the list
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l {10, 20, 30, 40, 50};

    l.reverse();
    for (int v : l) cout << v << " ";         // 50 40 30 20 10

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — LRU cache (list + unordered_map)
│  ✔ LRU = "Least Recently Used". Cache keeps only N items.
│    When full, the item not used for the longest time is removed.
│  ✔ list keeps the order (front = most recent)
│  ✔ splice() moves a used item to the front in O(1)
│  ✔ unordered_map finds the item's list position in O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <unordered_map>
#include <string>
using namespace std;

class LRUCache {
    size_t cap;
    list<string> order;                                    // recent → old
    unordered_map<string, list<string>::iterator> pos;
public:
    LRUCache(size_t c) : cap(c) {}

    void open(const string& page) {
        if (pos.count(page)) {                             // already there
            order.splice(order.begin(), order, pos[page]); // move to front
            return;
        }
        if (order.size() == cap) {                         // full → drop old
            pos.erase(order.back());
            order.pop_back();
        }
        order.push_front(page);
        pos[page] = order.begin();
    }

    void show() {
        for (const string& p : order) cout << p << " ";
        cout << endl;
    }
};

int main() {

    LRUCache browser(3);
    browser.open("home");
    browser.open("news");
    browser.open("mail");
    browser.show();                           // mail news home

    browser.open("home");                     // used again → front
    browser.show();                           // home mail news

    browser.open("shop");                     // full → "news" removed
    browser.show();                           // shop home mail

    return 0;
}

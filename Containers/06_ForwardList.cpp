/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  std::forward_list  (Singly Linked List)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is forward_list?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A SINGLY linked list — each node knows only its NEXT node
 *  ✔ You can only move FORWARD (no going back)
 *  ✔ No index: fl[2] does NOT work → walk with a loop
 *  ✔ Insert / delete anywhere is O(1) once you have the position
 *  ✔ Uses less memory than list (1 pointer per node, not 2)
 *  ✔ Has NO size() function (to stay tiny) → use distance()
 *
 *        forward_list:
 *        ┌────┬───┐   ┌────┬───┐   ┌────┬───┐
 *        │ 10 │ ●─┼──►│ 20 │ ●─┼──►│ 30 │ ●─┼──► NULL
 *        └────┴───┘   └────┴───┘   └────┴───┘
 *          data next
 *
 *        list (for comparison):   NULL ◄─ 10 ⇄ 20 ⇄ 30 ─► NULL
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <forward_list>
 *        forward_list<type> name;
 *
 *  Why "_after" functions?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ To insert/erase a node you must change the PREVIOUS node's "next".
 *    A node can't see its previous one, so you give the node BEFORE
 *    the position → insert_after(), erase_after(), emplace_after()
 *  ✔ before_begin() = a fake position BEFORE the first element.
 *    Use it to insert/erase at the very front.
 *
 *        before_begin()   begin()
 *              ▼            ▼
 *            [ ? ] ──►   [ 10 ] ──► [ 20 ] ──► [ 30 ] ──► end()
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ELEMENT ACCESS
 *   ──────────────
 *   front()               ─► Access first element
 *
 *   CAPACITY
 *   ────────
 *   empty()               ─► Test whether list is empty
 *   max_size()            ─► Return maximum size
 *   distance(b, e)        ─► Count elements (forward_list has no size())
 *
 *   MODIFIERS
 *   ─────────
 *   assign()              ─► Assign content
 *   push_front()          ─► Insert element at beginning
 *   pop_front()           ─► Delete first element
 *   emplace_front()       ─► Construct and insert element at beginning
 *   emplace_after()       ─► Construct and insert element in-place after an
 *                            element
 *   insert_after()        ─► Insert elements after an element
 *   erase_after()         ─► Erase elements after an element
 *   swap()                ─► Swap content
 *   resize()              ─► Changes the number of elements stored
 *   clear()               ─► Clear content
 *
 *   OPERATIONS
 *   ──────────
 *   splice_after()        ─► Transfer elements from another forward_list
 *   remove()              ─► Remove elements with specific value
 *   remove_if()           ─► Remove elements fulfilling condition
 *   unique()              ─► Remove duplicate values
 *   merge()               ─► Merge sorted lists
 *   sort()                ─► Sort elements in container
 *   reverse()             ─► Reverse the order of elements
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  forward_list  vs  list  vs  vector                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT               forward_list    list            vector
 *   ──────────────────  ──────────────  ──────────────  ──────────────
 *   Links               next only       prev + next     contiguous
 *   Go backward         NO              YES             YES
 *   [i] access          NO              NO              YES  O(1)
 *   Insert in middle    O(1)*           O(1)*           O(n)
 *   size()              NO              YES             YES
 *   Memory per element  data + 1 ptr    data + 2 ptr    data only
 *   std::sort works     NO (.sort())    NO (.sort())    YES
 *
 *   * once you have an iterator to that place
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Traverse (print) a forward_list
│  ✔ No index, so use a loop — all 3 ways give the same output
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl {10, 20, 30, 40, 50};

    // way 1: range-based for (easiest)
    for (int val : fl) cout << val << " ";    // 10 20 30 40 50
    cout << endl;

    // way 2: while loop with iterator
    auto it = fl.begin();
    while (it != fl.end()) {
        cout << *it << " ";                   // 10 20 30 40 50
        ++it;
    }
    cout << endl;

    // way 3: for loop with iterator
    for (auto p = fl.begin(); p != fl.end(); ++p)
        cout << *p << " ";                    // 10 20 30 40 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  front() ->  fl.front();
│  ✔ First element — can read and change it
│  ✔ forward_list has NO back() (it would need to walk to the end)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl {10, 20, 30, 40};

    cout << fl.front() << endl;               // 10

    fl.front() = 99;
    for (int val : fl) cout << val << " ";    // 99 20 30 40

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() ->  fl.empty();
│  ✔ 1 if no elements, else 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {10, 20, 30};
    forward_list<int> fl2;

    cout << fl1.empty() << endl;              // 0
    cout << fl2.empty() << endl;              // 1

    fl1.clear();
    cout << fl1.empty() << endl;              // 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  max_size() ->  fl.max_size();
│  ✔ Max elements possible (depends on system and node size)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int>    fi;
    forward_list<double> fd;

    cout << fi.max_size() << endl;            // 1152921504606846975  (g++)
    cout << fd.max_size() << endl;            // 1152921504606846975  (g++)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Counting elements — distance() ->  distance(fl.begin(), fl.end());
│  ✔ forward_list has NO size() → count by walking: O(n)
│  ✔ Needs #include <iterator>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
#include <iterator>
using namespace std;

int main() {

    forward_list<int> fl {5, 10, 15, 20};

    cout << distance(fl.begin(), fl.end()) << endl;   // 4

    // fl.size();   ❌ error: no member named 'size'

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  assign() ->  fl.assign({1, 2, 3});              // from a list
│               fl.assign(n, value);               // n copies
│               fl.assign(other.begin(), other.end());
│  ✔ Old values are removed and replaced
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1, fl2, fl3;

    fl1.assign({1, 2, 3, 4});
    for (int a : fl1) cout << a << " ";       // 1 2 3 4
    cout << endl;

    fl2.assign(5, 10);
    for (int b : fl2) cout << b << " ";       // 10 10 10 10 10
    cout << endl;

    fl3.assign(fl1.begin(), fl1.end());
    for (int c : fl3) cout << c << " ";       // 1 2 3 4

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_front() ->  fl.push_front(value);
│  ✔ Adds at the very FRONT — newest item comes first,  O(1)
│  ✔ forward_list has NO push_back()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
#include <string>
using namespace std;

int main() {

    forward_list<int> fl {10, 20, 30};
    fl.push_front(5);
    for (int v : fl) cout << v << " ";        // 5 10 20 30
    cout << endl;

    // notification feed: newest on top
    forward_list<string> feed;
    feed.push_front("Ravi liked your photo");
    feed.push_front("New message from Neha");
    feed.push_front("Your order is shipped");
    for (const string& n : feed) cout << n << endl;
    // Your order is shipped
    // New message from Neha
    // Ravi liked your photo

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop_front() ->  fl.pop_front();
│  ✔ Removes the FIRST element (returns nothing),  O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl {10, 20, 30, 40, 50};

    fl.pop_front();
    for (int v : fl) cout << v << " ";        // 20 30 40 50
    cout << endl;

    fl.pop_front();
    fl.pop_front();
    for (int v : fl) cout << v << " ";        // 40 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace_front() ->  fl.emplace_front(args...);
│  ✔ Like push_front(), but builds the object directly in the list
│  ✔ Helpful for objects with constructors (pass arguments)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
#include <string>
using namespace std;

struct Song {
    string title;
    int seconds;
    Song(string t, int s) : title(t), seconds(s) {}
};

int main() {

    forward_list<int> fl {10, 20, 30};
    fl.emplace_front(5);
    for (int v : fl) cout << v << " ";        // 5 10 20 30
    cout << endl;

    // "play next" in a music app
    forward_list<Song> queue;
    queue.emplace_front("Song B", 200);
    queue.emplace_front("Song A", 180);       // goes before Song B
    for (const Song& s : queue)
        cout << s.title << " (" << s.seconds << "s) ";    // Song A (180s) Song B (200s)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert_after() ->  fl.insert_after(pos, value);
│                     fl.insert_after(pos, n, value);
│                     fl.insert_after(pos, {1, 2, 3});
│  ✔ Adds AFTER the element at pos
│  ✔ pos = before_begin() → adds at the very front
│  ✔ Returns iterator to the last inserted element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {10, 20, 30, 40};
    fl1.insert_after(fl1.begin(), 99);
    for (int v : fl1) cout << v << " ";       // 10 99 20 30 40
    cout << endl;

    forward_list<int> fl2 {10, 20, 30};
    fl2.insert_after(fl2.before_begin(), 99);
    for (int v : fl2) cout << v << " ";       // 99 10 20 30
    cout << endl;

    forward_list<int> fl3 {10, 20, 30};
    fl3.insert_after(fl3.before_begin(), {1, 2, 3});
    for (int v : fl3) cout << v << " ";       // 1 2 3 10 20 30
    cout << endl;

    forward_list<int> fl4 {10, 20, 30};
    fl4.insert_after(fl4.before_begin(), 2, 11);
    for (int v : fl4) cout << v << " ";       // 11 11 10 20 30
    cout << endl;

    // insert 25 after the value 20
    forward_list<int> fl5 {10, 20, 30};
    for (auto it = fl5.begin(); it != fl5.end(); ++it)
        if (*it == 20) { fl5.insert_after(it, 25); break; }
    for (int v : fl5) cout << v << " ";       // 10 20 25 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace_after() ->  fl.emplace_after(pos, args...);
│  ✔ Like insert_after(), but builds the element in place
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl {10, 20, 30, 40};

    fl.emplace_after(fl.begin(), 99);
    for (int v : fl) cout << v << " ";        // 10 99 20 30 40
    cout << endl;

    fl.emplace_after(fl.before_begin(), 55);
    for (int v : fl) cout << v << " ";        // 55 10 99 20 30 40

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  erase_after() ->  fl.erase_after(pos);            // remove the one after pos
│                    fl.erase_after(first, last);    // remove (first, last)
│  ✔ Always removes the element AFTER pos (never pos itself)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {10, 20, 30, 40, 50};
    fl1.erase_after(fl1.begin());             // removes 20
    for (int v : fl1) cout << v << " ";       // 10 30 40 50
    cout << endl;

    forward_list<int> fl2 {10, 20, 30, 40, 50};
    fl2.erase_after(fl2.before_begin());      // removes 10 (first)
    for (int v : fl2) cout << v << " ";       // 20 30 40 50
    cout << endl;

    forward_list<int> fl3 {10, 20, 30, 40, 50};
    fl3.erase_after(fl3.begin(), fl3.end());  // keep only first
    for (int v : fl3) cout << v << " ";       // 10
    cout << endl;

    // erase the value 30 → need the node BEFORE it
    forward_list<int> fl4 {10, 20, 30, 40};
    auto prev = fl4.before_begin();
    for (auto cur = fl4.begin(); cur != fl4.end(); prev = cur, ++cur)
        if (*cur == 30) { fl4.erase_after(prev); break; }
    for (int v : fl4) cout << v << " ";       // 10 20 40

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() ->  fl1.swap(fl2);
│  ✔ Exchanges all elements — sizes can be different,  O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {1, 2, 3};
    forward_list<int> fl2 {10, 20, 30, 40, 50};

    fl1.swap(fl2);
    for (int v : fl1) cout << v << " ";       // 10 20 30 40 50
    cout << endl;
    for (int v : fl2) cout << v << " ";       // 1 2 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  resize() ->  fl.resize(n);          // new ones = 0
│               fl.resize(n, value);   // new ones = value
│  ✔ Bigger → adds at the end,  smaller → cuts from the end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {10, 20, 30};
    fl1.resize(6);
    for (int v : fl1) cout << v << " ";       // 10 20 30 0 0 0
    cout << endl;

    forward_list<int> fl2 {10, 20, 30};
    fl2.resize(6, 99);
    for (int v : fl2) cout << v << " ";       // 10 20 30 99 99 99
    cout << endl;

    forward_list<int> fl3 {10, 20, 30, 40, 50};
    fl3.resize(3);
    for (int v : fl3) cout << v << " ";       // 10 20 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  clear() ->  fl.clear();
│  ✔ Removes ALL elements
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl {10, 20, 30, 40, 50};

    cout << fl.empty() << endl;               // 0
    fl.clear();
    cout << fl.empty() << endl;               // 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  splice_after() ->
│      fl1.splice_after(pos, fl2);                 // whole fl2
│      fl1.splice_after(pos, fl2, it);             // one after it
│      fl1.splice_after(pos, fl2, first, last);    // range
│  ✔ MOVES nodes from fl2 into fl1 after pos (no copy, O(1) per link)
│  ✔ Moved elements are gone from fl2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {1, 2, 3};
    forward_list<int> fl2 {10, 20, 30};
    fl1.splice_after(fl1.begin(), fl2);
    for (int v : fl1) cout << v << " ";       // 1 10 20 30 2 3
    cout << endl;
    cout << fl2.empty() << endl;              // 1   (fl2 is empty now)

    forward_list<int> fl3 {1, 2, 3};
    forward_list<int> fl4 {10, 20, 30};
    fl3.splice_after(fl3.before_begin(), fl4);
    for (int v : fl3) cout << v << " ";       // 10 20 30 1 2 3
    cout << endl;

    // move only ONE element (the one after fl6.begin() → 20)
    forward_list<int> fl5 {1, 2};
    forward_list<int> fl6 {10, 20, 30};
    fl5.splice_after(fl5.before_begin(), fl6, fl6.begin());
    for (int v : fl5) cout << v << " ";       // 20 1 2
    cout << endl;
    for (int v : fl6) cout << v << " ";       // 10 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  remove() ->  fl.remove(value);
│  ✔ Removes EVERY element equal to value
│  ✔ Value not there → nothing happens
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
#include <string>
using namespace std;

int main() {

    forward_list<int> fl {10, 40, 20, 40, 30, 40, 50};
    fl.remove(40);
    for (int v : fl) cout << v << " ";        // 10 20 30 50
    cout << endl;

    fl.remove(99);                            // not there
    for (int v : fl) cout << v << " ";        // 10 20 30 50
    cout << endl;

    // remove a blocked user from a contact list
    forward_list<string> contacts {"Amit", "Spammer", "Neha", "Spammer"};
    contacts.remove("Spammer");
    for (const string& c : contacts) cout << c << " ";    // Amit Neha

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  remove_if() ->  fl.remove_if([](int x) { return condition; });
│  ✔ Removes every element where the condition is true
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {10, 20, 30, 25, 40, 15, 50};
    fl1.remove_if([](int x) { return x > 20; });
    for (int v : fl1) cout << v << " ";       // 10 20 15
    cout << endl;

    forward_list<int> fl2 {1, 2, 3, 4, 5, 6, 7, 8};
    fl2.remove_if([](int x) { return x % 2 == 0; });
    for (int v : fl2) cout << v << " ";       // 1 3 5 7
    cout << endl;

    // remove failed transactions (negative = failed)
    forward_list<int> txn {-5, 100, -3, 250, -1, 30};
    txn.remove_if([](int x) { return x < 0; });
    for (int v : txn) cout << v << " ";       // 100 250 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  unique() ->  fl.unique();
│  ✔ Removes duplicates that are NEXT TO each other
│  ⚠ For all duplicates: sort() first, then unique()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {10, 10, 20, 20, 20, 30, 40};
    fl1.unique();
    for (int v : fl1) cout << v << " ";       // 10 20 30 40
    cout << endl;

    forward_list<int> fl2 {30, 10, 20, 10, 30, 20};
    fl2.unique();                             // nothing side by side
    for (int v : fl2) cout << v << " ";       // 30 10 20 10 30 20
    cout << endl;

    fl2.sort();
    fl2.unique();
    for (int v : fl2) cout << v << " ";       // 10 20 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  merge() ->  fl1.merge(fl2);
│  ✔ Joins two SORTED lists into one sorted list
│  ✔ fl2 becomes empty
│  ⚠ Both lists MUST already be sorted
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {10, 20, 30, 40};
    forward_list<int> fl2 {15, 25, 35, 55};
    fl1.merge(fl2);
    for (int v : fl1) cout << v << " ";       // 10 15 20 25 30 35 40 55
    cout << endl;
    cout << fl2.empty() << endl;              // 1

    // order times from two shops → one sorted timeline
    forward_list<int> a {50, 10, 30};
    forward_list<int> b {40, 20, 60};
    a.sort();
    b.sort();
    a.merge(b);
    for (int v : a) cout << v << " ";         // 10 20 30 40 50 60

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  sort() ->  fl.sort();                   // ascending
│             fl.sort(greater<int>());     // descending
│  ✔ std::sort() does NOT work here (needs random access) →
│    use the member function fl.sort()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
#include <functional>
using namespace std;

int main() {

    forward_list<int> fl1 {10, 90, 20, 80, 30, 70, 50};
    fl1.sort();
    for (int v : fl1) cout << v << " ";       // 10 20 30 50 70 80 90
    cout << endl;

    forward_list<int> fl2 {10, 90, 20, 80, 30, 70, 50};
    fl2.sort(greater<int>());
    for (int v : fl2) cout << v << " ";       // 90 80 70 50 30 20 10

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reverse() ->  fl.reverse();
│  ✔ Flips the order (member function — std::reverse can't go back)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> fl1 {10, 20, 30, 40, 50};
    fl1.reverse();
    for (int v : fl1) cout << v << " ";       // 50 40 30 20 10
    cout << endl;

    forward_list<int> fl2 {30, 10, 50, 20, 40};
    fl2.sort();
    fl2.reverse();                            // descending effect
    for (int v : fl2) cout << v << " ";       // 50 40 30 20 10

    return 0;
}

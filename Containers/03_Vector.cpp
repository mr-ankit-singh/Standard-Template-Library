/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               std::vector                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::vector?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A DYNAMIC array — it can GROW and SHRINK while the program runs
 *  ✔ Also called "Dynamic Array" or "Array List"
 *  ✔ No need to give the size at compile time
 *  ✔ Elements are stored side by side (contiguous) → [i] is O(1)
 *  ✔ Memory is on the HEAP, vector handles it for you (no new/delete)
 *  ✔ The most used container in C++ — when in doubt, use vector
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <vector>
 *        vector<type> name;
 *
 *  size vs capacity:
 *  ────────────────────────────────────────────────────────────────────────────
 *        vector<int> v = {10, 20, 30};   (after some push_back)
 *
 *                ┌─────┬─────┬─────┬─────┐
 *                │ 10  │ 20  │ 30  │     │
 *                └─────┴─────┴─────┴─────┘
 *                ◄──── size = 3 ───►
 *                ◄────── capacity = 4 ─────►
 *
 *  ✔ size     = how many elements are IN the vector
 *  ✔ capacity = how many it can hold BEFORE it needs new memory
 *  ✔ When full, vector gets a BIGGER block (usually 2x), copies
 *    everything there, and frees the old block → "reallocation"
 *  ⚠ After reallocation, old iterators / pointers / references become
 *    INVALID (they point to freed memory)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARE  &  INITIALIZE                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   METHOD                          RESULT                 MEANING
 *   ──────────────────────────────  ─────────────────────  ───────────────
 *   vector<int> v;                  {}                     empty
 *   vector<int> v(5);               {0,0,0,0,0}            5 zeros
 *   vector<int> v(5, 10);           {10,10,10,10,10}       5 times 10
 *   vector<int> v = {1,2,3};        {1,2,3}                init list
 *   vector<int> v {1,2,3};          {1,2,3}                uniform init
 *   vector<int> v2(v);              copy of v              copy
 *   vector<int> v2(v.begin(),       part of v              from range
 *                  v.begin()+2);
 *
 *  ⚠ vector<int> v(5);   → 5 zeros     (round brackets = size)
 *    vector<int> v{5};   → just {5}    (curly brackets = values)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ACCESS
 *   ──────
 *   at(i)                 ─► access specified element with bounds checking.
 *   [i]                   ─► access specified element.
 *   front()               ─► access the first element.
 *   back()                ─► access the last element.
 *   data()                ─► gives access to the underlying array.
 *
 *   CAPACITY
 *   ────────
 *   empty()               ─► checks whether the container is empty.
 *   size()                ─► returns the number of elements in the vector.
 *   max_size()            ─► returns the maximum possible number of elements.
 *   reserve(n)            ─► reserve storage.
 *   capacity()            ─► returns the storage space allocated for the
 *                            vector.
 *   resize(n)             ─► resizes the container.
 *   shrink_to_fit()       ─► reduces memory usage by freeing unused memory.
 *
 *   MODIFIERS
 *   ─────────
 *   assign()              ─► assigns new contents to the vector and replaces
 *                            its current contents.
 *   push_back(x)          ─► push the elements into a vector from the back.
 *   pop_back()            ─► remove elements from a vector from the back.
 *   insert(pos, x)        ─► inserts new elements before the element at the
 *                            specified position.
 *   erase(pos)            ─► remove elements from a container from the
 *                            specified position or range.
 *   std::erase(v, x)      ─► removes all elements equal to x (C++20).
 *   swap(v2)              ─► swap the contents of one vector with another
 *                            vector of same type. Sizes may differ.
 *   clear()               ─► remove all the elements of the vector container.
 *   emplace(pos, args)    ─► extends the container by inserting new element at
 *                            position.
 *   emplace_back(args)    ─► insert a new element into the vector container,
 *                            the new element is added to the end of the
 *                            vector.
 *
 *   ITERATORS
 *   ─────────
 *   begin() / cbegin()    ─► returns an iterator to the beginning.
 *   end() / cend()        ─► returns an iterator to the end.
 *   rbegin() / crbegin()  ─► returns a reverse iterator to the beginning.
 *   rend() / crend()      ─► returns a reverse iterator to the end.
 *
 *   ALGORITHMS (<algorithm>)
 *   ────────────────────────
 *   sort()                ─► sorts the elements in ascending order by default.
 *   reverse()             ─► reverses the order of elements.
 *   find() / count()      ─► finds a value / counts how many times it appears.
 *   max/min_element()     ─► returns the largest / smallest element.
 *   accumulate()          ─► returns the sum of all elements (<numeric>).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  TIME COMPLEXITY                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   OPERATION                  TIME
 *   ─────────────────────────  ──────────────────────────────────────
 *   v[i], at(i), front, back   O(1)
 *   push_back, emplace_back    O(1) on average (sometimes realloc)
 *   pop_back                   O(1)
 *   insert / erase (middle)    O(n)  (elements after it must shift)
 *   find (search)              O(n)
 *   sort                       O(n log n)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & initialize (all ways)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v1;                           // empty
    vector<int> v2(5);                        // 5 zeros
    vector<int> v3(5, 10);                    // 5 times 10
    vector<int> v4 = {1, 2, 3, 4, 5};         // init list
    vector<int> v5 {1, 2, 3, 4, 5};           // uniform init
    vector<int> v6(v4);                       // copy of v4
    vector<int> v7(v4.begin(), v4.begin() + 3);   // first 3 of v4

    cout << v1.size() << endl;                // 0
    for (int x : v2) cout << x << " ";        // 0 0 0 0 0
    cout << endl;
    for (int x : v3) cout << x << " ";        // 10 10 10 10 10
    cout << endl;
    for (int x : v5) cout << x << " ";        // 1 2 3 4 5
    cout << endl;
    for (int x : v6) cout << x << " ";        // 1 2 3 4 5
    cout << endl;
    for (int x : v7) cout << x << " ";        // 1 2 3
    cout << endl;

    // round vs curly brackets
    vector<int> a(5);
    vector<int> b{5};
    cout << a.size() << " " << b.size() << endl;      // 5 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  size() ->  v.size();
│  ✔ Returns how many elements are in the vector right now
│  ✔ Changes when you add or remove elements
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> marks1(10);
    vector<int> marks2 = {50, 45, 47, 65, 80};
    vector<int> marks3(5, 99);

    cout << marks1.size() << endl;            // 10
    cout << marks2.size() << endl;            // 5
    cout << marks3.size() << endl;            // 5

    marks2 = {50, 47, 60};                    // new values
    cout << marks2.size() << endl;            // 3

    marks2.push_back(70);
    cout << marks2.size() << endl;            // 4

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  at()  and  operator [ ] ->
│      v.at(i);     // SAFE  → wrong index throws out_of_range
│      v[i];        // FAST  → wrong index = undefined behaviour
│  ✔ Both can read and write
│  ⚠ [] does NOT add new elements — v[10] on a size-5 vector is a bug
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

int main() {

    vector<int> marks = {50, 45, 47, 65, 80};

    marks.at(2) = 74;                         // write with at()
    marks[3] = 90;                            // write with []

    for (size_t i = 0; i < marks.size(); i++)
        cout << marks.at(i) << " ";           // 50 45 74 90 80
    cout << endl;

    // safe access with at()
    try {
        marks.at(10) = 1;
    } catch (const out_of_range&) {
        cout << "index 10 does not exist" << endl;   // index 10 does not exist
    }

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  front() | back() ->  v.front();    // first element
│                       v.back();     // last element
│  ⚠ On an EMPTY vector → undefined behaviour. Check empty() first.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<int> marks = {50, 45, 47, 65, 80};
    cout << marks.front() << endl;            // 50
    cout << marks.back() << endl;             // 80

    // chat app: first and latest message
    vector<string> chat = {"Hi", "How are you?", "See you soon"};
    cout << "first  : " << chat.front() << endl;     // first  : Hi
    cout << "latest : " << chat.back() << endl;      // latest : See you soon

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  data() ->  T* p = v.data();
│  ✔ Gives a pointer to the inner array (first element)
│  ✔ Use it like a normal array, or pass to C-style functions
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v1 = {10, 20, 30, 40, 50};
    int* ptr = v1.data();

    cout << *ptr << endl;                     // 10
    cout << *(ptr + 2) << endl;               // 30

    ptr[1] = 99;                              // change through pointer
    cout << v1[1] << endl;                    // 99

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() ->  v.empty();
│  ✔ Returns 1 (true) if there are no elements, else 0 (false)
│  ✔ Better than writing v.size() == 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<int> v1 = {5, 6};
    vector<int> v2;
    cout << v1.empty() << endl;               // 0
    cout << v2.empty() << endl;               // 1

    // shopping cart check
    vector<string> cart;
    if (cart.empty())
        cout << "Your cart is empty" << endl; // Your cart is empty

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  max_size() ->  v.max_size();
│  ✔ The biggest size the vector could EVER reach (system limit)
│  ✔ A very big number — you will rarely need it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v1 = {1, 2, 3, 4, 5};

    cout << v1.size() << endl;                // 5
    cout << v1.max_size() << endl;            // 2305843009213693951 (64-bit)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  capacity() ->  v.capacity();
│  ✔ How many elements fit WITHOUT getting new memory
│  ✔ capacity >= size, always
│  ✔ Growth is compiler-specific (g++ doubles: 1, 2, 4, 8, 16 ...)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v;
    for (int i = 0; i < 50; i++) v.push_back(1);

    cout << v.size() << endl;                 // 50
    cout << v.capacity() << endl;             // 64   (g++)

    // watch the capacity grow
    vector<int> g;
    for (int i = 0; i < 9; i++) {
        g.push_back(i);
        cout << g.capacity() << " ";          // 1 2 4 4 8 8 8 8 16
    }

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reserve() ->  v.reserve(n);
│  ✔ Books memory for n elements IN ADVANCE
│  ✔ Size does NOT change (still 0 elements)
│  ✔ Use it when you know roughly how many items will come →
│    no repeated reallocation → faster
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v;
    cout << v.capacity() << endl;             // 0

    v.reserve(10);
    cout << v.capacity() << endl;             // 10
    cout << v.size() << endl;                 // 0   (size unchanged)

    // loading 1000 records from a file: reserve once
    vector<int> records;
    records.reserve(1000);
    for (int i = 0; i < 1000; i++) records.push_back(i);
    cout << records.capacity() << endl;       // 1000  (no realloc)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  resize() ->  v.resize(n);          // new elements = 0
│               v.resize(n, value);   // new elements = value
│  ✔ Bigger n → adds elements at the end
│  ✔ Smaller n → removes elements from the end
│  ✔ reserve() changes capacity, resize() changes SIZE
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {5, 6};

    v.resize(5);
    for (int x : v) cout << x << " ";         // 5 6 0 0 0
    cout << endl;

    v.resize(7, 9);
    for (int x : v) cout << x << " ";         // 5 6 0 0 0 9 9
    cout << endl;

    v.resize(2);
    for (int x : v) cout << x << " ";         // 5 6
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  shrink_to_fit() ->  v.shrink_to_fit();
│  ✔ Frees extra (unused) memory → capacity becomes = size
│  ✔ It is a REQUEST — compiler may ignore it (g++ follows it)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v;
    v.reserve(100);
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    cout << v.capacity() << endl;             // 100
    v.shrink_to_fit();
    cout << v.capacity() << endl;             // 3
    cout << v.size() << endl;                 // 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  assign() ->  v.assign(n, value);          // n copies of value
│               v.assign({1, 2, 3});         // from a list
│               v.assign(first, last);       // from another range
│  ✔ Old contents are REMOVED and replaced
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3};

    v.assign(7, 40);
    cout << v.size() << endl;                 // 7
    for (int x : v) cout << x << " ";         // 40 40 40 40 40 40 40
    cout << endl;

    v.assign({5, 10, 15});
    for (int x : v) cout << x << " ";         // 5 10 15
    cout << endl;

    int arr[] = {7, 8, 9, 10};
    v.assign(arr, arr + 2);                   // first 2 of arr
    for (int x : v) cout << x << " ";         // 7 8

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_back() ->  v.push_back(value);
│  ✔ Adds a new element at the END
│  ✔ Size increases by 1
│  ✔ Takes an already-made object, then copies/moves it in (2 steps)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<int> v = {4, 5, 6, 7, 8};
    v.push_back(47);
    for (int x : v) cout << x << " ";         // 4 5 6 7 8 47
    cout << endl;

    // to-do list app
    vector<string> todo;
    todo.push_back("Buy milk");
    todo.push_back("Pay bills");
    todo.push_back("Call mom");
    for (size_t i = 0; i < todo.size(); i++)
        cout << i + 1 << ". " << todo[i] << endl;
    // 1. Buy milk
    // 2. Pay bills
    // 3. Call mom

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop_back() ->  v.pop_back();
│  ✔ Removes the LAST element (returns nothing)
│  ⚠ On an empty vector → undefined behaviour
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<int> v = {4, 5, 6, 7, 8};
    v.pop_back();
    for (int x : v) cout << x << " ";         // 4 5 6 7
    cout << endl;

    // text editor "undo": remove last typed word
    vector<string> words = {"Hello", "world", "oops"};
    words.pop_back();
    for (const string& w : words) cout << w << " ";   // Hello world

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert() ->  v.insert(pos, value);          // one value
│               v.insert(pos, n, value);       // n copies
│               v.insert(pos, {a, b, c});      // a list
│               v.insert(pos, first, last);    // from another range
│  ✔ Adds BEFORE position pos (pos is an iterator)
│  ⚠ O(n) — all elements after pos shift right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5};

    v.insert(v.begin() + 2, 99);              // at index 2
    for (int x : v) cout << x << " ";         // 1 2 99 3 4 5
    cout << endl;

    v.insert(v.begin(), 2, 0);                // two 0s at front
    for (int x : v) cout << x << " ";         // 0 0 1 2 99 3 4 5
    cout << endl;

    v.insert(v.end(), {7, 8});                // list at end
    for (int x : v) cout << x << " ";         // 0 0 1 2 99 3 4 5 7 8
    cout << endl;

    // merge two playlists
    vector<int> a = {1, 2}, b = {3, 4};
    a.insert(a.end(), b.begin(), b.end());
    for (int x : a) cout << x << " ";         // 1 2 3 4

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace() ->  v.emplace(pos, args...);
│  ✔ Like insert(), but BUILDS the element right inside the vector
│    using the given constructor arguments (no temporary object)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Task {
    string name;
    int priority;
    Task(string n, int p) : name(n), priority(p) {}
};

int main() {

    vector<int> v = {1, 2, 3, 4, 5};
    v.emplace(v.begin() + 2, 99);
    for (int x : v) cout << x << " ";         // 1 2 99 3 4 5
    cout << endl;

    // urgent task goes to the front
    vector<Task> tasks;
    tasks.emplace_back("Email", 2);
    tasks.emplace(tasks.begin(), "Server down!", 1);  // args, not Task(...)
    for (const Task& t : tasks)
        cout << t.priority << ":" << t.name << "  ";  // 1:Server down!  2:Email

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace_back() ->  v.emplace_back(args...);
│  ✔ Adds at the END, building the object directly inside (1 step)
│  ✔ Pass constructor arguments, not an object
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Product {
    string name;
    double price;
    Product(string n, double p) : name(n), price(p) {}
};

int main() {

    vector<int> v = {1, 2, 3, 4, 5};
    v.emplace_back(99);
    for (int x : v) cout << x << " ";         // 1 2 3 4 5 99
    cout << endl;

    // online store: add products
    vector<Product> store;
    store.emplace_back("Pen", 10.5);
    store.emplace_back("Notebook", 45);
    for (const Product& p : store)
        cout << p.name << " = Rs " << p.price << endl;
    // Pen = Rs 10.5
    // Notebook = Rs 45

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  push_back() vs emplace_back()
│  ✔ push_back(Point(1,2)) → object is made OUTSIDE, then moved in
│  ✔ emplace_back(3, 4)    → object is made directly INSIDE
│  ✔ The real difference shows with big / complex objects
│
│   push_back                         emplace_back
│   ────────────────────────────────  ────────────────────────────────
│   needs a ready object              needs constructor arguments
│   2 steps (create + move/copy)      1 step (create in place)
│   v.push_back(Point(1, 2));         v.emplace_back(1, 2);
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

struct Point {
    int x, y;
    Point(int x, int y) : x(x), y(y) { cout << "Constructor" << endl; }
    Point(const Point& p) : x(p.x), y(p.y) { cout << "Copy" << endl; }
    Point(Point&& p) noexcept : x(p.x), y(p.y) { cout << "Move" << endl; }
};

int main() {

    vector<Point> v;
    v.reserve(2);                             // stop realloc noise

    cout << "--- push_back ---" << endl;
    v.push_back(Point(1, 2));
    // Constructor     ← made outside
    // Move            ← then moved in

    cout << "--- emplace_back ---" << endl;
    v.emplace_back(3, 4);
    // Constructor     ← made directly inside

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  erase() ->  v.erase(pos);            // remove one element
│              v.erase(first, last);    // remove range [first, last)
│  ✔ Returns an iterator to the element AFTER the removed one
│  ⚠ O(n) — elements after it shift left
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5, 6, 7};

    v.erase(v.begin() + 2);                   // remove index 2 (value 3)
    for (int x : v) cout << x << " ";         // 1 2 4 5 6 7
    cout << endl;

    v.erase(v.begin(), v.begin() + 2);        // remove first two
    for (int x : v) cout << x << " ";         // 4 5 6 7
    cout << endl;

    // remove all even numbers while looping (use returned iterator)
    vector<int> n = {1, 2, 3, 4, 5, 6};
    for (auto it = n.begin(); it != n.end(); ) {
        if (*it % 2 == 0) it = n.erase(it);
        else ++it;
    }
    for (int x : n) cout << x << " ";         // 1 3 5

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  std::erase() / std::erase_if()  (C++20) ->
│      erase(v, value);          // remove ALL elements == value
│      erase_if(v, condition);   // remove all that match
│  ✔ One line, no loop. Returns how many were removed.
│  ✔ Old way (before C++20): erase-remove idiom
│        v.erase(remove(v.begin(), v.end(), value), v.end());
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 0, 2, 0, 3, 0};
    auto removed = erase(v, 0);
    cout << removed << endl;                  // 3
    for (int x : v) cout << x << " ";         // 1 2 3
    cout << endl;

    // remove failed students (marks < 40)
    vector<int> marks = {35, 80, 20, 67, 39, 90};
    erase_if(marks, [](int m) { return m < 40; });
    for (int m : marks) cout << m << " ";     // 80 67 90
    cout << endl;

    // old way: erase-remove idiom
    vector<string> tags = {"cpp", "spam", "stl", "spam"};
    tags.erase(remove(tags.begin(), tags.end(), "spam"), tags.end());
    for (const string& t : tags) cout << t << " ";    // cpp stl

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  clear() ->  v.clear();
│  ✔ Removes ALL elements → size becomes 0
│  ⚠ Capacity stays the same (memory is kept for reuse)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {4, 5, 6, 7, 8};

    v.clear();
    cout << v.size() << endl;                 // 0
    cout << v.empty() << endl;                // 1
    cout << v.capacity() << endl;             // 5   (memory kept)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() ->  v1.swap(v2);     or     swap(v1, v2);
│  ✔ Exchanges the contents of two vectors of the same type
│  ✔ Sizes CAN be different (unlike std::array)
│  ✔ Very fast O(1) — only internal pointers are swapped
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v1 = {1, 2, 3};
    vector<int> v2 = {4, 5, 6, 7, 8};

    v1.swap(v2);
    for (int x : v1) cout << x << " ";        // 4 5 6 7 8
    cout << endl;
    for (int x : v2) cout << x << " ";        // 1 2 3
    cout << endl;

    // trick: really free memory (older than shrink_to_fit)
    vector<int> big(1000);
    big.clear();
    vector<int>().swap(big);
    cout << big.capacity() << endl;           // 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Iterators — begin/end, rbegin/rend, cbegin/cend ->
│      v.begin();   v.end();      // normal
│      v.rbegin();  v.rend();     // reverse
│      v.cbegin();  v.cend();     // read-only
│  ✔ Same rules as std::array (see 02_Array.cpp)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40};

    for (auto it = v.begin(); it != v.end(); ++it)
        cout << *it << " ";                   // 10 20 30 40
    cout << endl;

    for (auto it = v.rbegin(); it != v.rend(); ++it)
        cout << *it << " ";                   // 40 30 20 10
    cout << endl;

    for (auto it = v.cbegin(); it != v.cend(); ++it)
        cout << *it << " ";                   // 10 20 30 40  (read-only)
    cout << endl;

    // index from iterator
    auto it = v.begin() + 2;
    cout << it - v.begin() << endl;           // 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  sort() ->  sort(v.begin(), v.end());                   // ascending
│             sort(v.begin(), v.end(), greater<int>());   // descending
│             sort(v.begin(), v.end(), compareFunction);  // custom
│  ✔ Needs #include <algorithm>,  O(n log n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Student {
    string name;
    int marks;
};

int main() {

    vector<int> v = {47, 23, 90, 1, 56};

    sort(v.begin(), v.end());
    for (int x : v) cout << x << " ";         // 1 23 47 56 90
    cout << endl;

    sort(v.begin(), v.end(), greater<int>());
    for (int x : v) cout << x << " ";         // 90 56 47 23 1
    cout << endl;

    // rank list: sort students by marks (high → low)
    vector<Student> cls = {{"Amit", 72}, {"Riya", 95}, {"Karan", 88}};
    sort(cls.begin(), cls.end(), [](const Student& a, const Student& b) {
        return a.marks > b.marks;
    });
    for (const Student& s : cls)
        cout << s.name << "(" << s.marks << ") ";     // Riya(95) Karan(88) Amit(72)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reverse() ->  reverse(v.begin(), v.end());
│  ✔ Flips the order in place,  needs #include <algorithm>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {47, 23, 90, 1, 56};
    reverse(v.begin(), v.end());
    for (int x : v) cout << x << " ";         // 56 1 90 23 47
    cout << endl;

    // show recent orders first (newest at top)
    vector<string> orders = {"#101", "#102", "#103"};
    reverse(orders.begin(), orders.end());
    for (const string& o : orders) cout << o << " ";  // #103 #102 #101

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find(), count(), max/min_element(), accumulate() ->
│      find(v.begin(), v.end(), x);       // iterator (or end())
│      count(v.begin(), v.end(), x);      // how many times
│      max_element(v.begin(), v.end());   // iterator to max
│      min_element(v.begin(), v.end());   // iterator to min
│      accumulate(v.begin(), v.end(), 0); // sum  (<numeric>)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

int main() {

    // daily sales of a shop (in Rs)
    vector<int> sales = {1200, 800, 1500, 800, 950};

    auto it = find(sales.begin(), sales.end(), 1500);
    if (it != sales.end())
        cout << "found at day " << it - sales.begin() + 1 << endl;  // found at day 3

    cout << count(sales.begin(), sales.end(), 800) << endl;   // 2
    cout << *max_element(sales.begin(), sales.end()) << endl; // 1500
    cout << *min_element(sales.begin(), sales.end()) << endl; // 800
    cout << accumulate(sales.begin(), sales.end(), 0) << endl;// 5250

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  2D vector (vector of vectors) ->
│      vector<vector<int>> grid(rows, vector<int>(cols, 0));
│  ✔ Each row is its own vector → rows can have DIFFERENT lengths
│  ✔ Access: grid[row][col]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    // cinema seats: 3 rows × 4 seats, 0 = free, 1 = booked
    vector<vector<int>> seats(3, vector<int>(4, 0));
    seats[0][1] = 1;
    seats[2][3] = 1;

    for (const auto& row : seats) {
        for (int s : row) cout << s << " ";   // 0 1 0 0 / 0 0 0 0 / 0 0 0 1
        cout << endl;
    }

    // jagged: rows of different size (Pascal triangle)
    vector<vector<int>> pascal;
    for (int i = 0; i < 4; i++) {
        vector<int> row(i + 1, 1);
        for (int j = 1; j < i; j++)
            row[j] = pascal[i - 1][j - 1] + pascal[i - 1][j];
        pascal.push_back(row);
    }
    for (int x : pascal[3]) cout << x << " "; // 1 3 3 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Comparison and passing to functions
│  ✔ ==, !=, <, > work like std::array (element by element)
│  ✔ Pass by const reference to avoid copying a big vector:
│        void show(const vector<int>& v);
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

double average(const vector<int>& v) {        // no copy, read-only
    if (v.empty()) return 0;
    long long sum = 0;
    for (int x : v) sum += x;
    return (double)sum / v.size();
}

void addBonus(vector<int>& v, int bonus) {    // changes the original
    for (int& x : v) x += bonus;
}

int main() {

    vector<int> a = {1, 2, 3}, b = {1, 2, 3}, c = {1, 2};
    cout << boolalpha;
    cout << (a == b) << endl;                 // true
    cout << (c < a) << endl;                  // true  (shorter, same start)

    vector<int> marks = {70, 80, 90};
    cout << average(marks) << endl;           // 80
    addBonus(marks, 5);
    cout << average(marks) << endl;           // 85

    return 0;
}

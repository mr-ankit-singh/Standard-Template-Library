/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           std::array  (C++11)                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::array?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A normal array, but SMARTER
 *  ✔ Size is FIXED — you decide it once, it never changes
 *  ✔ Same speed as a C-array, plus extra tools:
 *        .size(), .at(), .fill(), .swap(), iterators, copy with =
 *  ✔ b = a; makes a FULL COPY (changing b does not change a)
 *  ✔ Size 0 is allowed, but then don't use front()/back()/[]
 *  ✔ Lives on the STACK (no heap memory)
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <array>
 *        array<type, size> name;
 *
 *        array<int, 5> a = {10, 20, 30, 40, 50};
 *
 *        index →   [0]   [1]   [2]   [3]   [4]
 *                ┌─────┬─────┬─────┬─────┬─────┐
 *                │ 10  │ 20  │ 30  │ 40  │ 50  │
 *                └─────┴─────┴─────┴─────┴─────┘
 *                front()                   back()
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARE  &  INITIALIZE                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   METHOD                            RESULT              STYLE
 *   ────────────────────────────────  ──────────────────  ──────────────
 *   array<int,5> a;                   garbage values      declare only
 *   array<int,5> a = {1,2,3,4,5};     1 2 3 4 5           init list
 *   array<int,5> a {1,2,3,4,5};       1 2 3 4 5           uniform (modern)
 *   array<int,5> a; a = {1,2,3,4,5};  1 2 3 4 5           assign later
 *   array<int,5> a = {1,2};           1 2 0 0 0           partial
 *   array<int,5> a {};                0 0 0 0 0           all zero
 *   array a = {1,2,3};    (C++17)     type + size auto    CTAD
 *
 *  ⚠ Local array without {} → GARBAGE (random) values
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
 *   size()                ─► returns the number of elements.
 *   max_size()            ─► returns the maximum possible number of elements.
 *
 *   OPERATIONS
 *   ──────────
 *   fill(v)               ─► fill the container with specified value.
 *   swap(b)               ─► swaps the contents.
 *
 *   ITERATORS
 *   ─────────
 *   begin() / cbegin()    ─► returns an iterator to the beginning.
 *   end() / cend()        ─► returns an iterator to the end.
 *   rbegin() / crbegin()  ─► returns a reverse iterator to the beginning.
 *   rend() / crend()      ─► returns a reverse iterator to the end.
 *
 *   NON-MEMBER
 *   ──────────
 *   sort()                ─► sort values in ascending order (<algorithm>).
 *   reverse()             ─► reverses the order of elements (<algorithm>).
 *   ==  !=  <  >          ─► compares the values of two arrays.
 *   get<i>(a)             ─► access element i, index checked at compile time.
 *   to_array()            ─► creates a std::array from a built-in array
 *                            (C++20).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  C-ARRAY  vs  std::array  vs  std::vector                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT              C-array       std::array     std::vector
 *   ─────────────────  ────────────  ─────────────  ─────────────
 *   Size               fixed         fixed          can change
 *   .size()            NO            YES            YES
 *   Safe access        NO            .at()          .at()
 *   Copy with =        NO            YES            YES
 *   Becomes pointer    YES           NO             NO
 *   Memory             stack         stack          heap
 *   push_back()        NO            NO             YES
 *
 *  ✔ Size known and fixed     → std::array
 *  ✔ Size changes at runtime  → std::vector
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & initialize (all ways)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 5> a1;                         // declare (garbage)
    a1 = {1, 2, 3, 4, 5};                     // assign later
    array<int, 5> a2 = {1, 2, 3, 4, 5};       // init list
    array<int, 5> a3 {1, 2, 3, 4, 5};         // uniform init
    array<int, 5> a4 = {1, 2};                // rest become 0
    array<int, 5> a5 {};                      // all 0
    array a6 = {7, 8, 9};                     // C++17 → array<int, 3>

    for (int x : a1) cout << x << " ";        // 1 2 3 4 5
    cout << endl;
    for (int x : a2) cout << x << " ";        // 1 2 3 4 5
    cout << endl;
    for (int x : a3) cout << x << " ";        // 1 2 3 4 5
    cout << endl;
    for (int x : a4) cout << x << " ";        // 1 2 0 0 0
    cout << endl;
    for (int x : a5) cout << x << " ";        // 0 0 0 0 0
    cout << endl;
    for (int x : a6) cout << x << " ";        // 7 8 9

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  at() ->  arr.at(index);
│  ✔ Gets the element at index (index starts from 0)
│  ✔ SAFE: wrong index → throws out_of_range error (program does not
│    silently read garbage)
│  ✔ Can read and write:  arr.at(1) = 99;
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
#include <stdexcept>
using namespace std;

int main() {

    array<int, 5> arr = {10, 20, 30, 40, 50};

    // read
    cout << arr.at(0) << endl;                // 10
    cout << arr.at(4) << endl;                // 50

    // write
    arr.at(1) = 99;
    cout << arr.at(1) << endl;                // 99

    // fill marks in a loop and find total
    array<int, 3> marks;
    for (size_t i = 0; i < marks.size(); i++)
        marks.at(i) = (i + 1) * 10;           // 10, 20, 30
    int total = 0;
    for (size_t i = 0; i < marks.size(); i++) total += marks.at(i);
    cout << total << endl;                    // 60

    // wrong index → error is caught
    try {
        cout << arr.at(10) << endl;
    } catch (const out_of_range& e) {
        cout << "out_of_range" << endl;       // out_of_range
    }

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  operator [ ] ->  arr[index];
│  ✔ Same as at(), but does NOT check the index → a bit faster
│  ⚠ Wrong index → undefined behaviour (garbage or crash, no error)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<char, 5> ch = {'a', 'b', 'c', 'd', 'e'};

    // read and write
    cout << ch[0] << endl;                    // a
    ch[2] = 'Z';
    cout << ch[2] << endl;                    // Z

    // count vowels
    array<char, 6> word = {'o', 'r', 'a', 'n', 'g', 'e'};
    int vowels = 0;
    for (size_t i = 0; i < word.size(); i++)
        if (word[i] == 'a' || word[i] == 'e' || word[i] == 'i' ||
            word[i] == 'o' || word[i] == 'u')
            vowels++;
    cout << vowels << endl;                   // 3

    // ch[10];   ⚠ undefined behaviour — never do this

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  front() | back() ->  arr.front(); // first element  (same as arr[0])
│                       arr.back();  // last element   (same as arr[size-1])
│  ✔ No index needed
│  ✔ You can also change the value:  arr.front() = 5;
│  ⚠ Don't call them on an empty array
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<double, 4> price = {5.6, 4.5, 4.7, 4.5};
    cout << price.front() << endl;            // 5.6
    cout << price.back() << endl;             // 4.5

    // change first and last
    array<char, 6> ch = {'a', 'b', 'c', 'd', 'e', 'f'};
    ch.front() = 'A';
    ch.back()  = 'F';
    for (char c : ch) cout << c;              // AbcdeF
    cout << endl;

    // sorted array → front = smallest, back = largest
    array<int, 5> n = {1, 2, 3, 4, 5};
    cout << n.back() - n.front() << endl;     // 4   (range)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  data() ->  int* p = arr.data();
│  ✔ Gives a POINTER to the first element
│  ✔ Useful when an old C-style function wants  (int* ptr, size)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

// Old C-style function
int sumC(const int* p, size_t n) {
    int s = 0;
    for (size_t i = 0; i < n; i++) s += p[i];
    return s;
}

int main() {

    array<int, 4> arr = {11, 22, 33, 44};

    int* p = arr.data();
    cout << *p << endl;                       // 11
    cout << *(p + 2) << endl;                 // 33

    // pass to a C-style function
    cout << sumC(arr.data(), arr.size()) << endl;     // 110

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() ->  arr.empty();
│  ✔ Returns 1 (true) if size is 0, else 0 (false)
│  ✔ For std::array the answer never changes (size is fixed).
│    It is more useful with vector — same syntax there.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 2> a1 = {1, 2};
    array<int, 0> a2;

    cout << a1.empty() << endl;               // 0   (not empty)
    cout << a2.empty() << endl;               // 1   (empty)

    if (!a1.empty())
        cout << "first = " << a1.front() << endl;     // first = 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  size() ->  arr.size();
│  ✔ Returns how many elements the array has
│  ✔ No need for sizeof(a)/sizeof(a[0]) like in C
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 6> arr = {1, 2, 3};            // size is still 6
    cout << arr.size() << endl;               // 6

    // average using size()
    array<int, 4> marks = {80, 90, 70, 60};
    int sum = 0;
    for (size_t i = 0; i < marks.size(); i++) sum += marks[i];
    cout << sum / marks.size() << endl;       // 75

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  max_size() ->  arr.max_size();
│  ✔ The most elements it can hold
│  ✔ For std::array → ALWAYS equal to size()
│    (vector gives a very big number here)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 8> arr;

    cout << arr.size() << endl;               // 8
    cout << arr.max_size() << endl;           // 8

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  fill() ->  arr.fill(value);
│  ✔ Sets EVERY element to the same value
│  ✔ Common use: fill(0) or fill(-1) to reset
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 4> arr = {1, 2, 3, 4};
    arr.fill(2);
    for (int x : arr) cout << x << " ";       // 2 2 2 2
    cout << endl;

    // reset a "visited" array, then mark some
    array<bool, 5> visited;
    visited.fill(false);
    visited[1] = visited[3] = true;
    for (bool v : visited) cout << v << " ";  // 0 1 0 1 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() ->  a1.swap(a2);     // member way
│             swap(a1, a2);    // normal function way
│  ✔ Exchanges all values of the two arrays
│  ⚠ Both must have the SAME type and SAME size
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 4> a1 = {1, 2, 3, 4};
    array<int, 4> a2 = {5, 6, 7, 8};

    swap(a1, a2);
    for (int x : a1) cout << x << " ";        // 5 6 7 8
    cout << endl;
    for (int x : a2) cout << x << " ";        // 1 2 3 4
    cout << endl;

    a1.swap(a2);                              // swap back
    for (int x : a1) cout << x << " ";        // 1 2 3 4
    cout << endl;

    // array<int, 3> a3;  a1.swap(a3);   ❌ error: size is different

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  begin() | end() ->  arr.begin();    // iterator to first element
│                      arr.end();      // iterator AFTER the last element
│  ✔ Used in loops and algorithms (sort, find ...)
│  ✔ You can change values through it:  *it = 5;
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 5> arr = {1, 2, 3, 4, 5};

    cout << *arr.begin() << endl;             // 1
    cout << *(arr.end() - 1) << endl;         // 5

    // multiply every element by 10
    for (auto it = arr.begin(); it != arr.end(); ++it)
        *it = *it * 10;
    for (auto it = arr.begin(); it != arr.end(); ++it)
        cout << *it << " ";                   // 10 20 30 40 50

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  cbegin() | cend() ->  arr.cbegin();   arr.cend();
│  ✔ "c" = const → READ-ONLY iterator
│  ✔ Use it when you only want to read (protects from mistakes)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 4> arr = {7, 14, 21, 28};

    for (auto it = arr.cbegin(); it != arr.cend(); ++it)
        cout << *it << " ";                   // 7 14 21 28

    // auto it = arr.cbegin();
    // *it = 100;     ❌ error: read-only

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  rbegin() | rend() | crbegin() | crend() ->
│      arr.rbegin();   arr.rend();      // reverse
│      arr.crbegin();  arr.crend();     // reverse + read-only
│  ✔ rbegin() = LAST element, rend() = before the first
│  ✔ ++it moves BACKWARD
│
│          rend()   [10] [20] [30] [40]   ◄── rbegin() is on 40
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
#include <algorithm>      // equal()
using namespace std;

int main() {

    array<int, 4> arr = {10, 20, 30, 40};

    // print in reverse
    for (auto it = arr.rbegin(); it != arr.rend(); ++it)
        cout << *it << " ";                   // 40 30 20 10
    cout << endl;

    // read-only reverse
    for (auto it = arr.crbegin(); it != arr.crend(); ++it)
        cout << *it << " ";                   // 40 30 20 10
    cout << endl;

    // check palindrome (same from both sides)
    array<int, 5> p = {1, 2, 3, 2, 1};
    bool same = equal(p.begin(), p.end(), p.rbegin());
    cout << boolalpha << same << endl;        // true

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  sort() ->  sort(arr.begin(), arr.end());                   // small → big
│             sort(arr.begin(), arr.end(), greater<int>());   // big → small
│  ✔ Needs #include <algorithm>
│  ✔ Time: O(n log n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    array<int, 5> a = {47, 23, 90, 1, 15};

    // ascending
    sort(a.begin(), a.end());
    for (int x : a) cout << x << " ";         // 1 15 23 47 90
    cout << endl;

    // descending
    sort(a.begin(), a.end(), greater<int>());
    for (int x : a) cout << x << " ";         // 90 47 23 15 1
    cout << endl;

    // top 3 scores
    array<int, 6> score = {55, 89, 72, 95, 60, 81};
    sort(score.begin(), score.end(), greater<int>());
    for (int i = 0; i < 3; i++) cout << score[i] << " ";  // 95 89 81

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reverse() ->  reverse(arr.begin(), arr.end());
│  ✔ Flips the order in the SAME array (no new array)
│  ✔ Needs #include <algorithm>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
#include <algorithm>
using namespace std;

int main() {

    array<int, 4> a = {47, 23, 90, 1};
    reverse(a.begin(), a.end());
    for (int x : a) cout << x << " ";         // 1 90 23 47
    cout << endl;

    // reverse a word
    array<char, 5> w = {'h', 'e', 'l', 'l', 'o'};
    reverse(w.begin(), w.end());
    for (char c : w) cout << c;               // olleh

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Comparison ( ==  !=  < ) and copy ->  a == b;   a != b;   a < b;
│                                        array<int, 3> b = a;      // full COPY
│  ✔ == checks every element
│  ✔ <  works like a dictionary: the first different element decides
│  ✔ C-array can NOT be copied with =, std::array CAN
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 3> a = {1, 2, 3};

    // copy is separate
    array<int, 3> b = a;
    b[0] = 100;
    cout << a[0] << endl;                     // 1   (a not changed)

    // compare
    b = a;
    array<int, 3> c = {1, 5, 0};
    cout << boolalpha;
    cout << (a == b) << endl;                 // true
    cout << (a != c) << endl;                 // true
    cout << (a < c) << endl;                  // true  (2 < 5)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  get<i>() and structured binding ->
│      get<index>(arr);          // index must be a fixed number
│      auto [x, y, z] = arr;     // C++17: unpack into variables
│  ✔ get<i>() checks the index at COMPILE time → wrong index = error
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<int, 3> arr = {5, 10, 15};

    cout << get<0>(arr) << endl;              // 5
    cout << get<2>(arr) << endl;              // 15
    // get<5>(arr);   ❌ compile error

    // unpack a point (x, y, z)
    auto [x, y, z] = arr;
    cout << x + y + z << endl;                // 30

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  to_array()  (C++20) ->  auto arr = to_array(c_array);
│  ✔ Turns a C-array (or a list) into std::array
│  ✔ Type and size are found automatically
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    int c[] = {3, 6, 9, 12};

    auto a1 = to_array(c);                    // array<int, 4>
    auto a2 = to_array({'x', 'y'});           // array<char, 2>

    cout << a1.size() << endl;                // 4
    for (int v : a1) cout << v << " ";        // 3 6 9 12
    cout << endl;
    cout << a2.size() << endl;                // 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Passing std::array to a function ->
│      void f(array<int, 3>  a);        // COPY (original safe)
│      void f(array<int, 3>& a);        // original can change
│      void f(const array<int, 3>& a);  // read only, no copy
│  ✔ size() still works inside the function (C-array loses size)
│  ⚠ Size is part of the type → array<int,3> is NOT array<int,4>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

void byValue(array<int, 3> a)  { a[0] = 111; }
void byRef(array<int, 3>& a)   { a[0] = 999; }
int  total(const array<int, 3>& a) {
    int s = 0;
    for (int x : a) s += x;
    return s;
}

int main() {

    array<int, 3> arr = {1, 2, 3};

    byValue(arr);
    cout << arr[0] << endl;                   // 1     (not changed)

    byRef(arr);
    cout << arr[0] << endl;                   // 999   (changed)

    cout << total(arr) << endl;               // 1004

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  2D array (array inside array) ->  array<array<int, COLS>, ROWS> a;
│  ✔ Outer array = rows, inner array = columns
│  ✔ Access:  a[row][col]
│
│              col0 col1 col2
│        row0 [ 1 ][ 2 ][ 3 ]
│        row1 [ 4 ][ 5 ][ 6 ]
│        row2 [ 7 ][ 8 ][ 9 ]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <array>
using namespace std;

int main() {

    array<array<int, 3>, 3> a = {{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}};

    // one element
    cout << a[1][2] << endl;                  // 6

    // print as grid
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < a[i].size(); j++)
            cout << a[i][j] << " ";           // 1 2 3 / 4 5 6 / 7 8 9
        cout << endl;
    }

    // sum of each row
    for (const auto& row : a) {
        int s = 0;
        for (int x : row) s += x;
        cout << s << " ";                     // 6 15 24
    }

    return 0;
}

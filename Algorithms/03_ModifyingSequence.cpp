/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 3. 🔄 MODIFYING SEQUENCE ALGORITHMS                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What are modifying algorithms?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ They CHANGE data: copy it, move it, fill it, transform it, replace it
 *  ✔ Header:  #include <algorithm>
 *  ✔ "_copy" versions → write the result to ANOTHER range (source safe)
 *  ✔ "_if" versions   → work only on elements that match a condition
 *  ✔ "_n" versions    → work on exactly N elements
 *
 *  ⚠ The DESTINATION must already have enough space,
 *    OR use back_inserter(dest) so elements get push_back-ed
 *
 *        vector<int> dst;                        // empty!
 *        copy(a.begin(), a.end(), dst.begin());       ✘ crash
 *        copy(a.begin(), a.end(), back_inserter(dst)); ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   COPY
 *   ────
 *   copy()                ─► source range → destination
 *   copy_if()             ─► sirf condition wale elements copy
 *   copy_n()              ─► first N elements copy
 *   copy_backward()       ─► end se copy (overlap ke liye safe)
 *
 *   MOVE
 *   ────
 *   move()                ─► elements move karo (copy nahi)
 *   move_backward()       ─► end se move
 *
 *   FILL / GENERATE
 *   ───────────────
 *   fill()                ─► har element = same value
 *   fill_n()              ─► N elements = same value
 *   generate()            ─► har element = function ka result
 *   generate_n()          ─► N elements = function ka result
 *
 *   TRANSFORM
 *   ─────────
 *   transform()           ─► har element par operation, result store
 *
 *   REPLACE
 *   ───────
 *   replace()             ─► old value → new value
 *   replace_if()          ─► condition wale → new value
 *   replace_copy()        ─► copy + replace (source safe)
 *   replace_copy_if()     ─► copy + condition replace
 *
 *   SWAP
 *   ────
 *   swap()                ─► do values exchange
 *   iter_swap()           ─► do iterators ki values exchange
 *   swap_ranges()         ─► do ranges exchange
 *
 *   UNINITIALIZED MEMORY  (<memory>, advanced)
 *   ──────────────────────────────────────────
 *   uninitialized_copy / fill / move / default_construct ...
 *   destroy() / destroy_at() / construct_at()
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  copy() ->  copy(first, last, d_first);
│  ✔ Definition : copy() source range ke elements ko destination range
│                 mein copy karta hai. Source waisa hi rehta hai.
│  ✔ Parameters : first, last → source range
│                 d_first     → where to start writing
│  ✔ Returns    : iterator just after the last copied element in dest
│  ✔ Complexity : O(N)
│  ⚠ Destination mein jagah honi chahiye — ya back_inserter() use karo
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<int> src = {1, 2, 3, 4};

    vector<int> dst(4);                       // space ready
    copy(src.begin(), src.end(), dst.begin());
    for (int x : dst) cout << x << " ";       // 1 2 3 4
    cout << endl;

    vector<int> backup;                       // empty → back_inserter
    copy(src.begin(), src.end(), back_inserter(backup));
    cout << backup.size() << endl;            // 4

    copy(src.begin(), src.end(), ostream_iterator<int>(cout, ","));
    cout << endl;                             // 1,2,3,4,

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  copy_if() ->  copy_if(first, last, d_first, predicate);
│  ✔ Definition : copy_if() sirf un elements ko destination mein copy
│                 karta hai jo given condition satisfy karte hain.
│                 Filter karne ka sabse simple tarika.
│  ✔ Parameters : first, last → source range
│                 d_first     → destination start
│                 predicate   → condition (returns bool)
│  ✔ Returns    : iterator just after the last copied element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

struct Txn {
    string id;
    int amount;
};

int main() {

    vector<int> nums = {1, 2, 3, 4, 5, 6};
    vector<int> even;
    copy_if(nums.begin(), nums.end(), back_inserter(even),
            [](int x) { return x % 2 == 0; });
    for (int x : even) cout << x << " ";      // 2 4 6
    cout << endl;

    // flag big transactions (> 10000) for review
    vector<Txn> all = {{"T1", 500}, {"T2", 25000}, {"T3", 12000}};
    vector<Txn> review;
    copy_if(all.begin(), all.end(), back_inserter(review),
            [](const Txn& t) { return t.amount > 10000; });
    for (const auto& t : review) cout << t.id << " ";     // T2 T3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  copy_n() ->  copy_n(first, count, d_first);
│  ✔ Definition : copy_n() source ke first N elements ko destination mein
│                 copy karta hai. last nahi dena padta, sirf count.
│  ✔ Parameters : first   → source start
│                 count   → how many elements
│                 d_first → destination start
│  ✔ Returns    : iterator just after the last copied element
│  ✔ Complexity : O(N)   (N = count)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    // show only the first 3 search results
    vector<string> results = {"C++ book", "STL guide", "DSA notes",
                              "Java book", "Python book"};
    vector<string> page1;
    copy_n(results.begin(), 3, back_inserter(page1));

    for (const auto& r : page1) cout << r << " | ";
    // C++ book | STL guide | DSA notes |

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  copy_backward() ->  copy_backward(first, last, d_last);
│  ✔ Definition : copy_backward() source range ko destination range ke
│                 END ki taraf copy karta hai — aakhri element pehle.
│                 Same array mein RIGHT shift karte waqt safe hai.
│  ✔ Parameters : first, last → source range
│                 d_last      → END of the destination (one past)
│  ✔ Returns    : iterator to the first copied element in destination
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // make room at index 1 by shifting elements right
    vector<int> v = {10, 20, 30, 40, 0};      // last slot is free
    copy_backward(v.begin() + 1, v.end() - 1, v.end());
    v[1] = 15;                                // insert 15

    for (int x : v) cout << x << " ";         // 10 15 20 30 40

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  move() ->  move(first, last, d_first);
│  ✔ Definition : move() source elements ko destination range mein move
│                 karta hai. Copy nahi hota — data transfer hota hai,
│                 isliye bade objects (string, vector) ke liye fast hai.
│  ✔ Parameters : first, last → source range
│                 d_first     → destination start
│  ✔ Returns    : iterator just after the last moved element
│  ✔ Complexity : O(N)
│  ⚠ Moved-from source elements valid but EMPTY / unspecified
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<string> inbox = {"mail 1", "mail 2", "mail 3"};
    vector<string> archive;

    move(inbox.begin(), inbox.end(), back_inserter(archive));

    cout << archive.size() << " " << archive[0] << endl;  // 3 mail 1
    cout << "[" << inbox[0] << "]" << endl;   // []   (moved out)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  move_backward() ->  move_backward(first, last, d_last);
│  ✔ Definition : move_backward() source range ko destination ke END ki
│                 taraf move karta hai. Overlapping right shift ke liye.
│  ✔ Parameters : first, last → source range
│                 d_last      → END of destination
│  ✔ Returns    : iterator to the first moved element in destination
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<string> q = {"A", "B", "C", ""};   // one free slot at end
    move_backward(q.begin(), q.end() - 1, q.end());
    q[0] = "VIP";

    for (const auto& s : q) cout << s << " "; // VIP A B C

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  fill() ->  fill(first, last, value);
│  ✔ Definition : fill() given range ke har element ko same value se
│                 replace karta hai. Reset karne ke liye best.
│  ✔ Parameters : first, last → range
│                 value       → value to put everywhere
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v(5);
    fill(v.begin(), v.end(), 7);
    for (int x : v) cout << x << " ";         // 7 7 7 7 7
    cout << endl;

    // new day: reset all seat bookings
    vector<bool> booked = {true, false, true, true};
    fill(booked.begin(), booked.end(), false);
    for (bool b : booked) cout << b << " ";   // 0 0 0 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  fill_n() ->  fill_n(first, count, value);
│  ✔ Definition : fill_n() starting position se exactly N elements ko
│                 given value se fill karta hai.
│  ✔ Parameters : first → start
│                 count → how many
│                 value → value to put
│  ✔ Returns    : iterator just after the last filled element
│  ✔ Complexity : O(N)   (N = count)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5};
    fill_n(v.begin(), 3, 0);                  // first 3 → 0
    for (int x : v) cout << x << " ";         // 0 0 0 4 5
    cout << endl;

    vector<char> bar;
    fill_n(back_inserter(bar), 10, '#');      // progress bar
    for (char c : bar) cout << c;             // ##########

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  generate() ->  generate(first, last, generator);
│  ✔ Definition : generate() range ke har element ke liye generator
│                 function call karta hai aur jo value aaye woh rakh
│                 deta hai. Har call alag value de sakti hai.
│  ✔ Parameters : first, last → range
│                 generator   → function with NO arguments, returns value
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N)  — generator is called N times
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> ids(5);
    int next = 1001;
    generate(ids.begin(), ids.end(), [&next]() { return next++; });
    for (int x : ids) cout << x << " ";       // 1001 1002 1003 1004 1005
    cout << endl;

    vector<int> sq(5);
    int i = 0;
    generate(sq.begin(), sq.end(), [&i]() { ++i; return i * i; });
    for (int x : sq) cout << x << " ";        // 1 4 9 16 25

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  generate_n() ->  generate_n(first, count, generator);
│  ✔ Definition : generate_n() starting position se N values generate
│                 karta hai (generator ko N baar call karta hai).
│  ✔ Parameters : first     → start
│                 count     → how many
│                 generator → function with no arguments
│  ✔ Returns    : iterator just after the last generated element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    // first 8 Fibonacci numbers
    vector<long long> fib;
    long long a = 0, b = 1;
    generate_n(back_inserter(fib), 8, [&]() {
        long long r = a;
        a = b;
        b = r + b;
        return r;
    });
    for (auto x : fib) cout << x << " ";      // 0 1 1 2 3 5 8 13

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  transform() ->  transform(first, last, d_first, unary_op);
│                  transform(first1, last1, first2, d_first, binary_op);
│  ✔ Definition : transform() range ke har element par operation apply
│                 karta hai aur result destination mein likhta hai.
│                 2-range version mein do ranges ke elements ko jodta hai.
│  ✔ Parameters : first, last → input range
│                 first2      → second input (binary version)
│                 d_first     → output (same range = in-place)
│                 unary_op    → f(x),   binary_op → f(x, y)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4};
    transform(v.begin(), v.end(), v.begin(), [](int x) { return x * 10; });
    for (int x : v) cout << x << " ";         // 10 20 30 40
    cout << endl;

    string name = "ravi kumar";
    transform(name.begin(), name.end(), name.begin(), ::toupper);
    cout << name << endl;                     // RAVI KUMAR

    // bill = price × quantity for each item
    vector<int> price = {50, 20, 100}, qty = {2, 3, 1}, bill(3);
    transform(price.begin(), price.end(), qty.begin(), bill.begin(),
              [](int p, int q) { return p * q; });
    for (int x : bill) cout << x << " ";      // 100 60 100

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  replace() ->  replace(first, last, old_value, new_value);
│  ✔ Definition : replace() range mein given old value ki SABHI
│                 occurrences ko new value se replace karta hai.
│  ✔ Parameters : first, last → range
│                 old_value   → what to find
│                 new_value   → what to put instead
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 0, 3, 0, 5};
    replace(v.begin(), v.end(), 0, -1);
    for (int x : v) cout << x << " ";         // 1 -1 3 -1 5
    cout << endl;

    string path = "C:\\Users\\Ravi\\notes.txt";
    replace(path.begin(), path.end(), '\\', '/');
    cout << path << endl;                     // C:/Users/Ravi/notes.txt

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  replace_if() ->  replace_if(first, last, predicate, new_value);
│  ✔ Definition : replace_if() un elements ko new value se replace karta
│                 hai jo given condition satisfy karte hain.
│  ✔ Parameters : first, last → range
│                 predicate   → condition
│                 new_value   → value to put
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // sensor glitch: negative readings → 0
    vector<int> temp = {22, -5, 24, -1, 23};
    replace_if(temp.begin(), temp.end(), [](int t) { return t < 0; }, 0);
    for (int t : temp) cout << t << " ";      // 22 0 24 0 23

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  replace_copy() ->  replace_copy(first, last, d_first, old_v, new_v);
│  ✔ Definition : replace_copy() source range ko destination mein copy
│                 karta hai aur copy karte time old value ko new value se
│                 replace karta hai. Source change nahi hota.
│  ✔ Parameters : first, last → source
│                 d_first     → destination
│                 old_v, new_v→ find / replace values
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    // make a URL slug: spaces → '-', original title kept
    string title = "learn stl fast";
    string slug;
    replace_copy(title.begin(), title.end(), back_inserter(slug), ' ', '-');

    cout << slug << endl;                     // learn-stl-fast
    cout << title << endl;                    // learn stl fast

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  replace_copy_if() ->
│      replace_copy_if(first, last, d_first, predicate, new_value);
│  ✔ Definition : replace_copy_if() source ko destination mein copy karta
│                 hai aur condition satisfy karne wale elements ko new
│                 value se replace karta hai.
│  ✔ Parameters : first, last → source
│                 d_first     → destination
│                 predicate   → condition,  new_value → replacement
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
#include <iterator>
#include <cctype>
using namespace std;

int main() {

    // mask digits of a phone number for display
    string phone = "98765-43210";
    string shown;
    replace_copy_if(phone.begin(), phone.end(), back_inserter(shown),
                    [](char c) { return isdigit(c); }, '*');
    cout << shown << endl;                    // *****-*****

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() | iter_swap() ->  swap(a, b);
│                           iter_swap(it1, it2);
│  ✔ Definition : swap() do values ko aapas mein exchange karta hai.
│                 iter_swap() do iterators jis elements ko point karte
│                 hain, unki values exchange karta hai.
│  ✔ Parameters : a, b     → two variables (same type)
│                 it1, it2 → two iterators
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(1)  (for containers: swap is O(1) too)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    int a = 5, b = 9;
    swap(a, b);
    cout << a << " " << b << endl;            // 9 5

    vector<int> v = {1, 2, 3, 4};
    iter_swap(v.begin(), v.end() - 1);        // first ↔ last
    for (int x : v) cout << x << " ";         // 4 2 3 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap_ranges() ->  swap_ranges(first1, last1, first2);
│  ✔ Definition : swap_ranges() pehli range ke har element ko doosri range
│                 ke same position wale element se exchange karta hai.
│  ✔ Parameters : first1, last1 → first range
│                 first2        → start of second range (same length)
│  ✔ Returns    : iterator just after the last swapped element in range 2
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // swap first half and second half of a playlist
    vector<int> songs = {1, 2, 3, 4, 5, 6};
    swap_ranges(songs.begin(), songs.begin() + 3, songs.begin() + 3);
    for (int s : songs) cout << s << " ";     // 4 5 6 1 2 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Uninitialized memory algorithms  (<memory>, advanced)
│  ✔ Work on RAW memory where no object exists yet
│  ✔ uninitialized_copy / uninitialized_fill / uninitialized_move
│    → construct objects in raw memory
│  ✔ destroy(first, last) → call destructors without freeing memory
│  ✔ Used inside containers / memory pools — rarely in normal code
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <memory>
#include <string>
using namespace std;

int main() {

    // raw memory for 3 strings (no strings created yet)
    allocator<string> alloc;
    string* p = alloc.allocate(3);

    uninitialized_fill(p, p + 3, string("hi"));   // construct 3 strings
    cout << p[0] << " " << p[2] << endl;      // hi hi

    destroy(p, p + 3);                        // destroy objects
    alloc.deallocate(p, 3);                   // free memory

    return 0;
}

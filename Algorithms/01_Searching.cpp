/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     1. 🔎 SEARCHING ALGORITHMS                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is searching?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Finding WHERE a value (or pattern, or condition) is in a range
 *  ✔ Two families:
 *        a. Linear search  → works on ANY range, checks one by one, O(N)
 *        b. Binary search  → only on SORTED ranges, halves each step, O(log N)
 *  ✔ Header:  #include <algorithm>
 *  ✔ Most return an ITERATOR. "Not found" → they return last (end)
 *
 *        Linear search for 40:          Binary search for 40 (sorted):
 *        [10][20][30][40][50]           [10][20][30][40][50]
 *          ✗   ✗   ✗   ✔                         ✗   ✔     (mid → right)
 *        (checks each one)              (jumps to the middle each time)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   LINEAR SEARCH  (any range)
 *   ──────────────────────────
 *   find()                ─► Exact value ka first occurrence
 *   find_if()             ─► Condition satisfy karne wala first element
 *   find_if_not()         ─► Condition satisfy NA karne wala first element
 *   find_end()            ─► Pattern ka LAST occurrence
 *   find_first_of()       ─► Doosre set ka koi bhi element — pehla jo mile
 *   search()              ─► Complete pattern/sub-sequence find
 *   search_n()            ─► Same value ki consecutive occurrences find
 *   adjacent_find()       ─► First adjacent equal pair
 *
 *   BINARY SEARCH  (sorted range only) ⭐⭐⭐
 *   ─────────────────────────────────────
 *   binary_search()       ─► Sorted range mein value exists?
 *   lower_bound()         ─► First position/value >= target
 *   upper_bound()         ─► First position/value > target
 *   equal_range()         ─► Value ke saare duplicates ki range
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   lower_bound  vs  upper_bound  vs  equal_range                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        index :   0    1    2    3    4    5
 *        v     : [10] [20] [20] [20] [30] [40]
 *                      ▲              ▲
 *          lower_bound(20)        upper_bound(20)
 *            (first >= 20)          (first > 20)
 *
 *        equal_range(20) → {index 1, index 4}
 *        count of 20     → 4 - 1 = 3
 *
 *        lower_bound(25) → index 4 (30)  → where 25 would be inserted
 *        lower_bound(99) → end()         → nothing is >= 99
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ITERATOR SE INDEX  :  it - nums.begin()                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ find / lower_bound / upper_bound → INDEX nahi, ITERATOR dete hain
 *    Index chahiye? →  int idx = it - nums.begin();
 *
 *  ✔ Minus karne se index kyun milta hai?
 *    Vector ke saare elements memory mein ek ke baad ek, LINE mein
 *    rakhe hote hain. Iterator asal mein ek ADDRESS jaisa hota hai.
 *
 *        index →    0     1     2     3     4
 *                ┌─────┬─────┬─────┬─────┬─────┐
 *        nums    │ 10  │ 20  │ 30  │ 40  │ 50  │
 *                └─────┴─────┴─────┴─────┴─────┘
 *                   ▲                 ▲
 *              nums.begin()           it       → 3 kadam = index 3
 *
 *        nums.begin()       → address 1000
 *        it                 → address 1012    (har int 4 bytes ka)
 *        it - nums.begin()  = (1012 - 1000) / 4 = 3
 *
 *  ✔ C++ ye bytes wali calculation khud kar leta hai → aapko seedha
 *    ELEMENTS ki ginti milti hai, bytes nahi.
 *  ✔ Upar wala "count of 20 → 4 - 1 = 3" bhi yahi minus hai
 *  ✔ Yaad rakho: it - nums.begin() = "shuru se it tak kitne kadam" = index
 *  ⚠ Nahi mila → it == nums.end() → pehle check karo, warna index = size
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find() ->  find(first, last, value);
│  ✔ Definition : Given range mein kisi specific value ka first occurrence
│                 search karta hai.
│  ✔ Parameters : first → range ka starting iterator
│                 last  → range ke end ke next position ka iterator
│                 value → jis value ko search karna hai
│  ✔ Returns    : mil gaya → us element ka iterator
│                 nahi mila → last
│  ✔ Complexity : O(N)  — linear search
│  ✔ Sorted container hona zaroori nahi, first occurrence return karta hai
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> nums = {10, 20, 30, 40, 50};

    auto it = find(nums.begin(), nums.end(), 30);
    if (it != nums.end())
        cout << "Found: " << *it << endl;     // Found: 30

    cout << it - nums.begin() << endl;        // 2   (index)

    if (find(nums.begin(), nums.end(), 99) == nums.end())
        cout << "Not Found" << endl;          // Not Found

    // is this product in the cart?
    vector<string> cart = {"milk", "bread", "eggs"};
    bool has = find(cart.begin(), cart.end(), "eggs") != cart.end();
    cout << boolalpha << has << endl;         // true

    return 0;
}

// NOTE -> boolalpha = bool ko 1/0 ki jagah true/false likh kar dikhao ✅

/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find_if() ->  find_if(first, last, predicate);
│  ✔ Definition : Given range mein first element find karta hai jo given
│                 condition (predicate) ko satisfy karta hai.
│  ✔ Parameters : first, last → search range
│                 predicate   → condition (returns bool)
│  ✔ Returns    : condition satisfy karne wale first element ka iterator
│                 nahi mila → last
│  ✔ Complexity : O(N)
│  ✔ Use when   : value nahi, condition ke basis par search karna ho
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Order {
    int id;
    string status;
};

int main() {

    vector<int> nums = {1, 3, 7, 8, 11, 14};
    auto it = find_if(nums.begin(), nums.end(),
                      [](int x) { return x % 2 == 0; });
    cout << *it << endl;                      // 8   (first even)

    // first order that is still pending
    vector<Order> orders = {{101, "delivered"}, {102, "pending"},
                            {103, "pending"}};
    auto order = find_if(orders.begin(), orders.end(),
                     [](const Order& x) { return x.status == "pending"; });
    cout << "Next to ship: #" << order->id << endl;   // Next to ship: #102

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find_if_not() ->  find_if_not(first, last, predicate);
│  ✔ Definition : First element find karta hai jo given condition ko
│                 satisfy NAHI karta.
│  ✔ Parameters : first, last → search range
│                 predicate   → condition (returns bool)
│  ✔ Returns    : first element jiske liye predicate false ho, else last
│  ✔ Complexity : O(N)
│  ✔ Use when   : "kaun sa element rule TOD raha hai?" — validation
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> nums = {2, 4, 6, 7, 8};
    auto it = find_if_not(nums.begin(), nums.end(),
                          [](int x) { return x % 2 == 0; });
    cout << *it << endl;                      // 7   (first non-even)

    // sensor readings must be in 0..100 — find the first bad one
    vector<int> reading = {45, 67, 12, 130, 88};
    auto bad = find_if_not(reading.begin(), reading.end(),
                           [](int r) { return r >= 0 && r <= 100; });
    cout << "Bad at index " << bad - reading.begin() << endl;  // Bad at index 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find_end() ->  find_end(first1, last1, first2, last2);
│  ✔ Definition : Main range mein pattern ka LAST occurrence dhundhta hai
│                 (search() ka ulta — woh first deta hai).
│  ✔ Parameters : first1, last1 → main range
│                 first2, last2 → pattern range
│                 predicate     → optional comparison
│  ✔ Returns    : last match ke start ka iterator, nahi mila → last1
│  ✔ Complexity : O(N × M)   (M = pattern size)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 9, 1, 2, 3, 7};
    vector<int> pat = {1, 2, 3};

    auto it = find_end(v.begin(), v.end(), pat.begin(), pat.end());
    cout << "Last match at " << it - v.begin() << endl;   // Last match at 4

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find_first_of() ->  find_first_of(first1, last1, first2, last2);
│  ✔ Definition : Main range ka pehla element jo doosri range ke KISI BHI
│                 element ke barabar ho.
│  ✔ Parameters : first1, last1 → main range
│                 first2, last2 → "any of these" values
│                 predicate     → optional comparison
│  ✔ Returns    : pehle matching element ka iterator, nahi mila → last1
│  ✔ Complexity : O(N × M)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    // password must contain a special character
    string pass = "hello@123";
    string special = "!@#$%&*";

    auto it = find_first_of(pass.begin(), pass.end(),
                            special.begin(), special.end());
    if (it != pass.end())
        cout << "Special char '" << *it << "' at " << it - pass.begin() << endl;
    // Special char '@' at 5

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  search() ->  search(first1, last1, first2, last2);
│               search(first1, last1, first2, last2, predicate);
│  ✔ Definition : Ek sequence/pattern ko doosri range ke andar search
│                 karta hai.
│  ✔ Parameters : first1, last1 → main range
│                 first2, last2 → pattern range
│                 predicate     → optional comparison condition
│  ✔ Returns    : pattern ki first matching position ka iterator
│                 nahi mila → last1
│  ✔ Complexity : generally O(N × M)  (N = main size, M = pattern size)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 3, 4, 5, 6};
    vector<int> pattern = {3, 4, 5};
    auto it = search(nums.begin(), nums.end(), pattern.begin(), pattern.end());
    if (it != nums.end())
        cout << it - nums.begin() << endl;    // 2   (pattern starts here)

    // find a word in a text (case-sensitive)
    string text = "learn STL with fun";
    string word = "STL";
    auto w = search(text.begin(), text.end(), word.begin(), word.end());
    cout << w - text.begin() << endl;         // 6

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  search_n() ->  search_n(first, last, count, value);
│                 search_n(first, last, count, value, predicate);
│  ✔ Definition : Consecutive same values ki given count wali sequence
│                 search karta hai.
│  ✔ Parameters : first, last → range
│                 count       → kitni consecutive occurrences chahiye
│                 value       → jis value ko search karna hai
│                 predicate   → optional comparison
│  ✔ Returns    : consecutive sequence ke first element ka iterator
│                 nahi mila → last
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> nums = {1, 5, 5, 2, 5, 5, 5, 3};
    auto it = search_n(nums.begin(), nums.end(), 3, 5);
    cout << it - nums.begin() << endl;        // 4   (three 5s start here)

    // cinema: find 3 empty seats together (0 = empty, 1 = booked)
    vector<int> row = {1, 0, 0, 1, 0, 0, 0, 1};
    auto seat = search_n(row.begin(), row.end(), 3, 0);
    cout << "Seats from " << seat - row.begin() + 1 << endl;  // Seats from 5

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  adjacent_find() ->  adjacent_find(first, last);
│                      adjacent_find(first, last, predicate);
│  ✔ Definition : Consecutive adjacent elements ki first pair find karta
│                 hai jo equal hoti hai.
│  ✔ Parameters : first, last → range
│                 predicate   → optional comparison (e.g. a > b)
│  ✔ Returns    : adjacent pair ke FIRST element ka iterator
│                 pair nahi mila → last
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 3, 3, 4, 5};
    auto it = adjacent_find(nums.begin(), nums.end());
    cout << *it << endl;                      // 3   (first equal pair)

    // stock price: first day when price FELL (a > b)
    vector<int> price = {100, 104, 110, 98, 101};
    auto drop = adjacent_find(price.begin(), price.end(),
                              [](int a, int b) { return a > b; });
    cout << "Fell after day " << drop - price.begin() + 1 << endl;
    // Fell after day 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  binary_search() ->  binary_search(first, last, value);
│                      binary_search(first, last, value, comparator);
│  ✔ Definition : Sorted range mein check karta hai ki given value present
│                 hai ya nahi.
│  ✔ Parameters : first, last → SORTED range
│                 value       → search value
│                 comparator  → optional (must match the sort order)
│  ✔ Returns    : true → value found,  false → not found
│  ✔ Complexity : O(log N) for random-access iterators
│  ⚠ Range sorted honi chahiye. Iterator nahi deta — sirf existence check
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 3, 4, 5, 6};
    cout << binary_search(nums.begin(), nums.end(), 4) << endl;   // 1
    cout << binary_search(nums.begin(), nums.end(), 9) << endl;   // 0

    // sorted in DESCENDING order → pass the same comparator
    vector<int> desc = {9, 7, 5, 3};
    cout << binary_search(desc.begin(), desc.end(), 5,
                          greater<int>()) << endl;            // 1

    // roll numbers of students who paid fees (kept sorted)
    vector<int> paid = {101, 104, 107, 110, 115};
    int roll = 107;
    bool ok = binary_search(paid.begin(), paid.end(), roll);
    cout << (ok ? "Paid" : "Pending") << endl;    // Paid

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  lower_bound() ->  lower_bound(first, last, value);
│                    lower_bound(first, last, value, comparator);
│  ✔ Definition : Sorted range mein first position return karta hai jahan
│                 value insert ki ja sakti hai bina order tode.
│                 Simple meaning: first element >= value
│  ✔ Parameters : first, last → SORTED range
│                 value       → target
│                 comparator  → optional
│  ✔ Returns    : iterator to first element >= value  (or last)
│  ✔ Complexity : O(log N) for random-access iterators
│  ✔ Use when   : insertion position, first >= value, range problems
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 4, 4, 4, 7, 9};

    auto it = lower_bound(nums.begin(), nums.end(), 4);
    cout << it - nums.begin() << endl;        // 2   (first >= 4)

    auto it2 = lower_bound(nums.begin(), nums.end(), 5);
    cout << *it2 << endl;                     // 7   (5 not there → next bigger)

    // insert while keeping the vector sorted
    nums.insert(lower_bound(nums.begin(), nums.end(), 5), 5);
    for (int x : nums) cout << x << " ";      // 1 2 4 4 4 5 7 9
    cout << endl;

    // grade from marks: cut-offs 40,60,75,90 → grades F,D,C,B,A
    vector<int> cut = {40, 60, 75, 90};
    string grade = "FDCBA";
    int marks = 78;
    int idx = upper_bound(cut.begin(), cut.end(), marks) - cut.begin();
    cout << "Grade: " << grade[idx] << endl;  // Grade: B

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  upper_bound() ->  upper_bound(first, last, value);
│                    upper_bound(first, last, value, comparator);
│  ✔ Definition : Sorted range mein first position return karta hai jahan
│                 element strictly greater than value ho.
│                 Simple meaning: first element > value
│  ✔ Parameters : first, last → SORTED range
│                 value       → target
│                 comparator  → optional
│  ✔ Returns    : iterator to first element > value  (or last)
│  ✔ Complexity : O(log N) for random-access iterators
│  ✔ Use when   : first > value, duplicate range, frequency counting
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 4, 4, 4, 7, 9};

    auto it = upper_bound(nums.begin(), nums.end(), 4);
    cout << it - nums.begin() << endl;        // 5   (first > 4)

    // how many 4s?  upper_bound - lower_bound
    auto lo = lower_bound(nums.begin(), nums.end(), 4);
    cout << "Count of 4: " << it - lo << endl;    // Count of 4: 3

    // how many items cost <= 500 ?  (prices sorted)
    vector<int> price = {99, 249, 499, 500, 799, 1299};
    auto cheap = upper_bound(price.begin(), price.end(), 500);
    cout << cheap - price.begin() << endl;    // 4

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  equal_range() ->  equal_range(first, last, value);
│                    equal_range(first, last, value, comparator);
│  ✔ Definition : Sorted range mein given value ke equal elements ki
│                 complete range return karta hai.
│                 = lower_bound() + upper_bound() ek saath
│  ✔ Parameters : first, last → SORTED range
│                 value       → target
│                 comparator  → optional
│  ✔ Returns    : pair  first  → lower_bound position
│                       second → upper_bound position
│  ✔ Complexity : O(log N) for random-access iterators
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 4, 4, 4, 7, 9};

    auto range = equal_range(nums.begin(), nums.end(), 4);
    cout << "[" << range.first - nums.begin() << ", "
         << range.second - nums.begin() << ")" << endl;   // [2, 5)
    cout << "Count: " << range.second - range.first << endl;  // Count: 3

    auto [lo, hi] = equal_range(nums.begin(), nums.end(), 5);
    cout << (lo == hi ? "absent" : "present") << endl;    // absent

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  binary search with objects (custom comparator)
│  ✔ Data must be sorted by the SAME key you search with
│  ✔ lower_bound(first, last, key, [](const T& obj, key) { ... })
│    comparator gets (element, value) → return element < value
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Train {
    int departs;                              // minutes from midnight
    string name;
};

int main() {

    // trains sorted by departure time
    vector<Train> trains = {{360, "Shatabdi"}, {480, "Rajdhani"},
                            {600, "Duronto"}, {900, "Express"}};

    int now = 500;                            // 8:20 am
    auto next = lower_bound(trains.begin(), trains.end(), now,
        [](const Train& t, int time) { return t.departs < time; });

    if (next != trains.end())
        cout << next->name << " at " << next->departs / 60 << ":00"
             << endl;                         // Duronto at 10:00

    return 0;
}

/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               std::tuple                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is tuple?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Like pair, but holds ANY number of values (2, 3, 4 …)
 *  ✔ Values can be of different types
 *  ✔ Access by POSITION with get<0>(t), get<1>(t) … (no .first/.second)
 *  ✔ Header:  #include <tuple>
 *
 *        tuple<string, int, double> t = {"Ravi", 21, 8.7};
 *
 *              get<0>        get<1>       get<2>
 *            ┌──────────┐  ┌──────────┐  ┌──────────┐
 *            │  "Ravi"  │  │    21    │  │   8.7    │
 *            └──────────┘  └──────────┘  └──────────┘
 *
 *  ✔ pair → 2 values,  tuple → many values,  struct → when the values
 *    deserve real NAMES (more readable for big code)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   make_tuple(a, b, c)   ─► make a tuple, types worked out automatically
 *   get<i>(t)             ─► value at position i (fixed number)
 *   get<Type>(t)          ─► value of that type (if the type is unique)
 *   tie(a, b, c) = t      ─► unpack into existing variables
 *   auto [a, b, c] = t    ─► structured binding — unpack (C++17)
 *   tuple_size<T>::value  ─► how many elements (compile time)
 *   tuple_cat(t1, t2)     ─► join tuples into one
 *   swap(t1, t2)          ─► exchange two tuples
 *   == != < >             ─► compare element by element
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Declare | make_tuple() | get<i>() ->  make_tuple(a, b, c);   get<i>(t);
│  ✔ Definition : tuple kai values ko ek saath rakhta hai. get<i>() se
│                 position i ki value read / change karte hain.
│  ✔ Parameters : i → position (must be a fixed number, 0-based)
│  ✔ Returns    : reference to that element
│  ✔ Complexity : O(1)  — decided at compile time
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <tuple>
#include <string>
using namespace std;

int main() {

    tuple<string, int, double> s1 = {"Ravi", 21, 8.7};
    auto s2 = make_tuple(string("Neha"), 22, 9.1);

    cout << get<0>(s1) << " " << get<1>(s1) << " " << get<2>(s1) << endl;
    // Ravi 21 8.7

    get<2>(s2) = 9.4;                         // change
    cout << get<2>(s2) << endl;               // 9.4

    cout << get<int>(s1) << endl;             // 21   (by type)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  tie() | structured binding ->  tie(a, b, c) = t;    auto [a, b, c] = t;
│  ✔ Definition : Tuple ki values ko alag variables mein nikalna.
│                 tie → pehle se bane variables mein,  auto [ ] → naye.
│                 tie(a, ignore, c) se kisi value ko skip kar sakte ho.
│  ✔ Returns    : nothing special — variables get the values
│  ✔ Complexity : O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <tuple>
#include <string>
using namespace std;

int main() {

    auto order = make_tuple(1042, string("Pizza"), 349.0);

    int id;
    double price;
    tie(id, ignore, price) = order;           // skip the name
    cout << id << " " << price << endl;       // 1042 349

    auto [oid, item, cost] = order;           // C++17
    cout << item << endl;                     // Pizza

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Return many values from a function
│  ✔ A function returns ONE thing — make it a tuple
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <tuple>
#include <vector>
using namespace std;

tuple<int, int, double> stats(const vector<int>& v) {
    int mn = v[0], mx = v[0];
    long long sum = 0;
    for (int x : v) {
        mn = min(mn, x);
        mx = max(mx, x);
        sum += x;
    }
    return {mn, mx, (double)sum / v.size()};
}

int main() {

    vector<int> marks = {72, 95, 60, 88};
    auto [low, high, avg] = stats(marks);
    cout << low << " " << high << " " << avg << endl;     // 60 95 78.75

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Comparison | sorting a vector of tuples
│  ✔ Compares element 0 first, then 1, then 2 … (like words)
│  ✔ So sort() on vector<tuple> sorts by first, then second …
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <tuple>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    // (date, time, event) → sorted timeline
    vector<tuple<int, int, string>> events = {
        {20261121, 1500, "Meeting"},
        {20261120, 900,  "Gym"},
        {20261121, 1000, "Dentist"}
    };
    sort(events.begin(), events.end());

    for (const auto& [d, t, e] : events) cout << e << " ";
    // Gym Dentist Meeting
    cout << endl;

    cout << boolalpha << (make_tuple(1, 2) < make_tuple(1, 3)) << endl;
    // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  tuple_size | tuple_cat() | swap() ->
│      tuple_size<decltype(t)>::value;   tuple_cat(t1, t2);   swap(t1, t2);
│  ✔ Definition : tuple_size → kitne elements (compile time pe pata)
│                 tuple_cat  → do ya zyada tuples ko jodkar ek banata hai
│                 swap       → do same-type tuples ki values exchange
│  ✔ Complexity : O(1) / O(number of elements)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <tuple>
#include <string>
using namespace std;

int main() {

    auto person = make_tuple(string("Ravi"), 21);
    auto address = make_tuple(string("Pune"), 411001);

    auto full = tuple_cat(person, address);
    cout << tuple_size<decltype(full)>::value << endl;    // 4
    cout << get<2>(full) << endl;             // Pune

    auto a = make_tuple(1, 'x'), b = make_tuple(2, 'y');
    swap(a, b);
    cout << get<0>(a) << get<1>(a) << endl;   // 2y

    return 0;
}

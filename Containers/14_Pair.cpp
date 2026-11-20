/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                                std::pair                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::pair?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A small box that holds exactly TWO values together
 *  ✔ The two values can be of the same or different types
 *  ✔ Access them with  .first  and  .second
 *  ✔ Used everywhere in STL: map elements are pairs, insert() returns a
 *    pair, functions can return two values with a pair
 *
 *        pair<string, int> p = {"Ravi", 88};
 *
 *              p.first        p.second
 *            ┌──────────┐   ┌──────────┐
 *            │  "Ravi"  │   │    88    │
 *            └──────────┘   └──────────┘
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <utility>
 *        pair<datatype1, datatype2> pairName;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   MEMBERS
 *   ───────
 *   pair.first            ─► Access the first element
 *   pair.second           ─► Access the second element
 *   pair.swap(pair)       ─► Swaps the contents of two pairs
 *
 *   IMPORTANT FUNCTIONS
 *   ───────────────────
 *   std::pair()           ─► default constructor
 *   std::make_pair()      ─► make a pair from two values
 *   std::tie()            ─► unpack a pair into multiple variables
 *   std::get<index>(pair) ─► get the value of the pair at index 0 or 1
 *   std::swap()           ─► swap two pairs
 *   ==  !=  <  >          ─► compare pairs (first, then second)
 *   auto [a, b] = p       ─► structured binding — unpack (C++17)
 *
 *  ⚠ pair has NO size() / empty() — it ALWAYS holds 2 values.
 *    (std::tuple_size<pair<A,B>>::value gives 2 at compile time)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Different ways to initialize pairs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <utility>
#include <string>
using namespace std;

int main() {

    pair<int, char> p;                        // way 1: then assign
    p.first = 0;
    p.second = 'A';

    pair<int, int> p1(1, 10);                 // way 2: constructor
    pair<int, int> p2 = {2, 20};              // way 3: braces
    pair<int, int> p3 = make_pair(3, 30);     // way 4: make_pair
    pair<int, int> p4(p3);                    // way 5: copy
    pair p5 {4, string("forty")};             // way 6: C++17 auto type

    cout << p.first << " " << p.second << endl;       // 0 A
    cout << p1.first << " " << p1.second << endl;     // 1 10
    cout << p2.first << " " << p2.second << endl;     // 2 20
    cout << p4.first << " " << p4.second << endl;     // 3 30
    cout << p5.first << " " << p5.second << endl;     // 4 forty

    // array of pairs
    pair<string, int> cls[3] = {{"Amit", 72}, {"Neha", 95}, {"Ravi", 88}};
    for (const auto& s : cls) cout << s.first << " ";     // Amit Neha Ravi

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  first | second ->  p.first;      p.second;
│  ✔ They are plain public members — read or change directly
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <utility>
#include <string>
using namespace std;

int main() {

    pair<string, double> item {"Coffee", 120.0};

    cout << item.first << endl;               // Coffee
    cout << item.second << endl;              // 120

    item.second = item.second * 0.9;          // 10% discount
    cout << item.first << " now Rs " << item.second << endl;  // Coffee now Rs 108

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  make_pair() ->  auto p = make_pair(a, b);
│  ✔ Makes a pair and works out the types for you
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <utility>
using namespace std;

int main() {

    auto p = make_pair(10, 'x');              // pair<int, char>
    cout << p.first << " " << p.second << endl;   // 10 x

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  get<index>() ->  get<0>(p);     get<1>(p);
│  ✔ Returns a reference to first if index is 0, or second if index is 1
│  ✔ Can also get by TYPE when both types are different: get<int>(p)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <utility>
using namespace std;

int main() {

    pair<int, char> foo(10, 'x');

    get<0>(foo) = 50;
    cout << get<0>(foo) << " and " << get<1>(foo) << endl;    // 50 and x

    cout << get<char>(foo) << endl;           // x   (by type)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() ->  p1.swap(p2);     // member
│             swap(p1, p2);    // non-member
│  ✔ Exchanges the contents of two pairs (same types)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <utility>
using namespace std;

int main() {

    pair<int, char> foo(10, 'a');
    pair<int, char> bar(90, 'z');

    foo.swap(bar);
    cout << foo.first << " and " << foo.second << endl;   // 90 and z

    swap(foo, bar);                           // swap back
    cout << foo.first << " and " << foo.second << endl;   // 10 and a

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  tie()  and  structured binding ->
│      tie(x, y) = p;          // into existing variables
│      auto [x, y] = p;        // C++17: makes new variables
│  ✔ tie(x, ignore) = p;  → skip a value you don't need
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <utility>
#include <tuple>
using namespace std;

int main() {

    pair<int, char> foo(10, 'a');

    int x;
    char y;
    tie(x, y) = foo;
    cout << x << " and " << y << endl;        // 10 and a

    int only;
    tie(only, ignore) = foo;
    cout << only << endl;                     // 10

    auto [num, ch] = foo;
    cout << num << " " << ch << endl;         // 10 a

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Comparison ( ==  <  > )
│  ✔ Compares .first first. Only if they are equal, compares .second
│  ✔ That is why sort() on vector<pair> sorts by first, then second
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <utility>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    pair<int, int> a {1, 5}, b {1, 9}, c {2, 0};

    cout << boolalpha;
    cout << (a < b) << endl;                  // true   (1 == 1, then 5 < 9)
    cout << (b < c) << endl;                  // true   (1 < 2)
    cout << (a == make_pair(1, 5)) << endl;   // true

    vector<pair<int, int>> v {{2, 1}, {1, 9}, {1, 3}};
    sort(v.begin(), v.end());
    for (auto [x, y] : v) cout << "(" << x << "," << y << ") ";   // (1,3) (1,9) (2,1)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — return two values from a function
│  ✔ A function can return only ONE thing — return a pair to send two
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <utility>
#include <vector>
using namespace std;

pair<int, int> minMax(const vector<int>& v) {
    int mn = v[0], mx = v[0];
    for (int x : v) {
        if (x < mn) mn = x;
        if (x > mx) mx = x;
    }
    return {mn, mx};
}

int main() {

    vector<int> temp {31, 27, 35, 29, 33};    // daily temperatures

    auto [low, high] = minMax(temp);
    cout << "Low " << low << ", High " << high << endl;   // Low 27, High 35

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — vector of pairs (leaderboard)
│  ✔ vector<pair<name, score>> — sort by score with a lambda
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <utility>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<pair<string, int>> board {{"Zoya", 540}, {"Arun", 720}, {"Meera", 610}};

    sort(board.begin(), board.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;           // high score first
    });

    int rank = 1;
    for (const auto& [name, score] : board)
        cout << rank++ << "." << name << " ";     // 1.Arun 2.Meera 3.Zoya

    return 0;
}

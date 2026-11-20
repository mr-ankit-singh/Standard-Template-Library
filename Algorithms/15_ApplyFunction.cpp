/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    15. 🔁 APPLY FUNCTION ALGORITHMS                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What do they do?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Call a function on EVERY element of a range (or on the first N)
 *  ✔ Use it for side effects: print, update in place, collect stats
 *  ✔ Header:  #include <algorithm>
 *
 *  for_each  vs  range-for  vs  transform
 *  ────────────────────────────────────────────────────────────────────────────
 *   TOOL            WHEN TO USE
 *   ──────────────  ───────────────────────────────────────────────────────
 *   range-for       simplest loop over everything — most common today
 *   for_each        when you already have a function / functor, or want
 *                   only part of a range, or parallel execution
 *   for_each_n      only the first N elements
 *   transform       when you want a NEW value per element (03 file)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   for_each()            ─► har element par function call karo
 *   for_each_n()          ─► pehle N elements par function call (C++17)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  for_each() ->  for_each(first, last, function);
│  ✔ Definition : for_each() range ke har element ke liye given function
│                 ko ek-ek karke call karta hai. Element ko reference se
│                 lo to usko change bhi kar sakte ho.
│  ✔ Parameters : first, last → range
│                 function    → f(element)  — its return value is ignored
│  ✔ Returns    : the function object (useful for functors with state)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Stats {                                // functor that counts
    int count = 0, total = 0;
    void operator()(int x) { count++; total += x; }
};

int main() {

    vector<int> v = {1, 2, 3, 4};

    for_each(v.begin(), v.end(), [](int x) { cout << x * x << " "; });
    cout << endl;                             // 1 4 9 16

    for_each(v.begin(), v.end(), [](int& x) { x += 10; });    // change
    for (int x : v) cout << x << " ";         // 11 12 13 14
    cout << endl;

    // for_each returns the functor → read its state
    Stats s = for_each(v.begin(), v.end(), Stats());
    cout << s.count << " items, sum " << s.total << endl;  // 4 items, sum 50

    // send a notification to every user
    vector<string> users = {"ravi", "neha"};
    for_each(users.begin(), users.end(), [](const string& u) {
        cout << "Notify " << u << endl;
    });
    // Notify ravi
    // Notify neha

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  for_each_n()  (C++17) ->  for_each_n(first, n, function);
│  ✔ Definition : for_each_n() sirf pehle N elements par function call
│                 karta hai. last dena nahi padta, sirf count.
│  ✔ Parameters : first    → start
│                 n        → how many elements
│                 function → f(element)
│  ✔ Returns    : iterator just after the last processed element
│  ✔ Complexity : O(N)   (N = n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    // give a welcome bonus to the first 3 sign-ups only
    vector<int> wallet = {0, 0, 0, 0, 0};
    for_each_n(wallet.begin(), 3, [](int& w) { w += 100; });
    for (int w : wallet) cout << w << " ";    // 100 100 100 0 0
    cout << endl;

    // preview: print the first 2 headlines
    vector<string> news = {"Rain alert", "Market up", "New phone", "Sports"};
    auto rest = for_each_n(news.begin(), 2,
                           [](const string& h) { cout << h << " | "; });
    cout << endl;                             // Rain alert | Market up |
    cout << news.end() - rest << " more" << endl;     // 2 more

    return 0;
}

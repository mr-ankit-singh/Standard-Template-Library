/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     12. 🔄 PERMUTATION ALGORITHMS                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a permutation?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ One possible ARRANGEMENT of the same elements
 *        {1, 2, 3} → 123  132  213  231  312  321   (3! = 6 arrangements)
 *  ✔ next_permutation → the next arrangement in dictionary order
 *  ✔ prev_permutation → the previous one
 *  ✔ is_permutation   → do two ranges have the same elements (any order)?
 *  ✔ Header:  #include <algorithm>
 *
 *  ✔ To get ALL permutations: SORT first, then loop with next_permutation
 *
 *        sort(v)  →  do { use(v); } while (next_permutation(v));
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   next_permutation()    ─► agla arrangement (dictionary order mein)
 *   prev_permutation()    ─► pichla arrangement
 *   is_permutation()      ─► dono ranges mein same elements hain? (anagram)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  next_permutation() ->  next_permutation(first, last);
│                         next_permutation(first, last, comparator);
│  ✔ Definition : Range ko uske AGLE arrangement mein badal deta hai
│                 (dictionary order mein). Agar range already aakhri
│                 arrangement hai, to use pehle (sorted) arrangement mein
│                 le aata hai aur false return karta hai.
│  ✔ Parameters : first, last → range (bidirectional iterators)
│                 comparator  → optional
│  ✔ Returns    : true  → next arrangement made
│                 false → it wrapped around to the first one
│  ✔ Complexity : O(N) per call,  N! calls for all permutations
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3};
    do {
        for (int x : v) cout << x;
        cout << " ";
    } while (next_permutation(v.begin(), v.end()));
    cout << endl;                             // 123 132 213 231 312 321

    // next bigger number with the same digits
    string num = "1243";
    next_permutation(num.begin(), num.end());
    cout << num << endl;                      // 1324

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  prev_permutation() ->  prev_permutation(first, last);
│                         prev_permutation(first, last, comparator);
│  ✔ Definition : Range ko uske PICHLE arrangement mein badal deta hai.
│                 Pehle arrangement par ho to aakhri (descending) wala
│                 ban jaata hai aur false return karta hai.
│  ✔ Parameters : first, last → range,  comparator → optional
│  ✔ Returns    : true → previous arrangement made,  false → wrapped
│  ✔ Complexity : O(N) per call
│  ✔ All permutations in reverse: sort DESCENDING first
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    string s = "cba";                         // largest arrangement
    do {
        cout << s << " ";
    } while (prev_permutation(s.begin(), s.end()));
    cout << endl;                             // cba cab bca bac acb abc

    // next SMALLER number with the same digits
    string num = "3142";
    prev_permutation(num.begin(), num.end());
    cout << num << endl;                      // 3124

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  is_permutation() ->  is_permutation(first1, last1, first2);
│                       is_permutation(first1, last1, first2, last2);
│  ✔ Definition : Check karta hai ki doosri range pehli range ka hi ek
│                 arrangement hai ya nahi — dono mein same elements,
│                 same count, order kuch bhi. Anagram check ke liye.
│  ✔ Parameters : first1, last1 → first range
│                 first2(,last2)→ second range,  predicate → optional
│  ✔ Returns    : true → same elements,  false → different
│  ✔ Complexity : O(N²) worst, O(N) if already equal
│                 (for big data: sort both + equal is O(N log N))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    string a = "listen", b = "silent", c = "enlist", d = "google";
    cout << boolalpha;
    auto anagram = [](const string& x, const string& y) {
        return is_permutation(x.begin(), x.end(), y.begin(), y.end());
    };
    cout << anagram(a, b) << endl;            // true
    cout << anagram(a, c) << endl;            // true
    cout << anagram(a, d) << endl;            // false

    // shuffled answer sheet has the same answers?
    vector<int> key = {3, 1, 4, 1, 5}, sheet = {1, 5, 3, 4, 1};
    bool same = is_permutation(key.begin(), key.end(), sheet.begin());
    cout << same << endl;                     // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — try every route (travelling salesman, small N)
│  ✔ next_permutation tries all orders of visiting the cities
│  ✔ Only for small N (N! grows very fast: 10! = 3,628,800)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int main() {

    // distance between 4 cities (0 = start/office)
    int d[4][4] = {{0, 10, 15, 20},
                   {10, 0, 35, 25},
                   {15, 35, 0, 30},
                   {20, 25, 30, 0}};

    vector<int> stops = {1, 2, 3};            // must be sorted first
    int best = INT_MAX;
    do {
        int cost = d[0][stops[0]];
        for (size_t i = 0; i + 1 < stops.size(); i++)
            cost += d[stops[i]][stops[i + 1]];
        cost += d[stops.back()][0];           // back to office
        best = min(best, cost);
    } while (next_permutation(stops.begin(), stops.end()));

    cout << "Shortest round trip: " << best << " km" << endl;
    // Shortest round trip: 80 km

    return 0;
}

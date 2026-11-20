/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   7. 📊 MINIMUM / MAXIMUM ALGORITHMS                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Two kinds
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ min / max / minmax       → compare VALUES you pass   (a, b or a list)
 *        returns the VALUE
 *  ✔ min_element / max_element / minmax_element → search a RANGE
 *        returns an ITERATOR  (use * to get the value, - begin() for index)
 *  ✔ clamp                    → keep a value inside [low, high]
 *  ✔ Header:  #include <algorithm>
 *
 *        max(3, 8)                       → 8          (value)
 *        max({4, 9, 2})                  → 9          (value)
 *        max_element(v.begin(), v.end()) → iterator   (*it = 9)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   VALUES
 *   ──────
 *   min()                 ─► do values (ya list) mein chhota
 *   max()                 ─► do values (ya list) mein bada
 *   minmax()              ─► chhota aur bada ek saath (pair)
 *   clamp()               ─► value ko [lo, hi] ke andar rakho (C++17)
 *
 *   RANGE  (return iterators)
 *   ─────────────────────────
 *   min_element()         ─► range ka sabse chhota element
 *   max_element()         ─► range ka sabse bada element
 *   minmax_element()      ─► dono ek saath (pair of iterators)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  min() | max() ->  min(a, b);       max(a, b);
│                    min({a, b, c});  max({a, b, c});
│                    min(a, b, comparator);
│  ✔ Definition : min() do values (ya initializer list) mein se sabse
│                 chhoti value deta hai, max() sabse badi.
│  ✔ Parameters : a, b       → two values of the SAME type
│                 {a, b, c}  → a list of values
│                 comparator → optional custom order
│  ✔ Returns    : the smaller / bigger VALUE
│  ✔ Complexity : O(1) for two values,  O(N) for a list
│  ⚠ min(3, 2.5) → error (int vs double). Use min<double>(3, 2.5)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

int main() {

    cout << min(3, 8) << endl;                // 3
    cout << max(3, 8) << endl;                // 8
    cout << max({4, 9, 2, 7}) << endl;        // 9
    cout << min<double>(3, 2.5) << endl;      // 2.5

    // longest word using a comparator
    string a = "kiwi", b = "banana";
    cout << max(a, b, [](const string& x, const string& y) {
        return x.size() < y.size();
    }) << endl;                               // banana

    // cart total can't go below 0 after a coupon
    int total = 150, coupon = 200;
    cout << max(0, total - coupon) << endl;   // 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  minmax() ->  minmax(a, b);
│               minmax({a, b, c});
│  ✔ Definition : minmax() ek hi call mein sabse chhoti aur sabse badi
│                 value dono deta hai — pair ke roop mein.
│  ✔ Parameters : a, b or a list,  optional comparator
│  ✔ Returns    : pair  → .first = min,  .second = max
│  ✔ Complexity : O(1) for two,  about 1.5 N comparisons for a list
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
using namespace std;

int main() {

    auto p = minmax(9, 4);
    cout << p.first << " " << p.second << endl;   // 4 9

    // today's temperature range
    auto [low, high] = minmax({31, 27, 35, 29});
    cout << "Low " << low << ", High " << high << endl;   // Low 27, High 35

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  clamp()  (C++17) ->  clamp(value, low, high);
│  ✔ Definition : clamp() value ko [low, high] range ke andar rakhta hai.
│                 value low se kam → low,  high se zyada → high,
│                 warna value waisi hi.
│  ✔ Parameters : value     → value to limit
│                 low, high → allowed range (low <= high)
│  ✔ Returns    : the limited value
│  ✔ Complexity : O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
using namespace std;

int main() {

    cout << clamp(15, 0, 10) << endl;         // 10
    cout << clamp(-3, 0, 10) << endl;         // 0
    cout << clamp(7, 0, 10) << endl;          // 7

    // volume slider: 0 to 100 only
    int volume = 90;
    volume = clamp(volume + 25, 0, 100);
    cout << "Volume: " << volume << endl;     // Volume: 100

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  min_element() | max_element() ->
│      min_element(first, last);       max_element(first, last);
│      min_element(first, last, comparator);
│  ✔ Definition : Range mein sabse chhota (min_element) ya sabse bada
│                 (max_element) element dhundhta hai. Same value kai baar
│                 ho to PEHLA wala deta hai.
│  ✔ Parameters : first, last → range
│                 comparator  → optional
│  ✔ Returns    : ITERATOR to that element (range empty → last)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Player {
    string name;
    int score;
};

int main() {

    vector<int> sales = {1200, 800, 1500, 950};

    auto hi = max_element(sales.begin(), sales.end());
    auto lo = min_element(sales.begin(), sales.end());
    cout << *hi << " day " << hi - sales.begin() + 1 << endl;  // 1500 day 3
    cout << *lo << " day " << lo - sales.begin() + 1 << endl;  // 800 day 2

    // top player by score
    vector<Player> team = {{"Ana", 70}, {"Ben", 95}, {"Cia", 88}};
    auto best = max_element(team.begin(), team.end(),
                            [](const Player& a, const Player& b) {
                                return a.score < b.score;
                            });
    cout << "MVP: " << best->name << endl;    // MVP: Ben

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  minmax_element() ->  minmax_element(first, last);
│                       minmax_element(first, last, comparator);
│  ✔ Definition : Range ka sabse chhota aur sabse bada element ek hi pass
│                 mein dhundhta hai. Do alag calls se fast hai.
│  ✔ Parameters : first, last → range,  comparator → optional
│  ✔ Returns    : pair of iterators → .first = min,  .second = max
│  ✔ Complexity : O(N)  (about 1.5 N comparisons)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // stock price: best buy and best sell value of the week
    vector<int> price = {310, 295, 330, 280, 345};

    auto [lo, hi] = minmax_element(price.begin(), price.end());
    cout << "Low " << *lo << ", High " << *hi << endl;    // Low 280, High 345
    cout << "Range: " << *hi - *lo << endl;   // Range: 65

    return 0;
}

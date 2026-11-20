/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     13. ➕ NUMERIC ALGORITHMS ⭐⭐⭐                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What are numeric algorithms?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Maths on ranges: sum, product, running total, differences ...
 *  ✔ Header:  #include <numeric>     ⚠ NOT <algorithm>!
 *
 *        v = [1][2][3][4]
 *
 *        accumulate          → 10                 (total)
 *        partial_sum         → [1][3][6][10]      (running total)
 *        adjacent_difference → [1][1][1][1]       (change from previous)
 *        exclusive_scan      → [0][1][3][6]       (total BEFORE each)
 *        iota(…, 1)          → [1][2][3][4]       (fill 1, 2, 3 …)
 *
 *  ⚠ The INITIAL value decides the result type:
 *        accumulate(v.begin(), v.end(), 0)    → int     (2.5 becomes 2!)
 *        accumulate(v.begin(), v.end(), 0.0)  → double
 *        accumulate(v.begin(), v.end(), 0LL)  → long long (no overflow)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   REDUCE TO ONE VALUE
 *   ───────────────────
 *   accumulate()          ─► saare elements jodo (ya koi operation)
 *   reduce()              ─► accumulate jaisa, parallel-friendly (C++17)
 *   inner_product()       ─► do ranges ka dot product
 *   transform_reduce()    ─► pehle transform, phir reduce (C++17)
 *
 *   RUNNING RESULTS  (prefix sums)
 *   ──────────────────────────────
 *   partial_sum()               ─► running total
 *   inclusive_scan()            ─► partial_sum jaisa (C++17)
 *   exclusive_scan()            ─► running total, current ko chhodkar
 *   transform_inclusive_scan()  ─► transform + inclusive scan
 *   transform_exclusive_scan()  ─► transform + exclusive scan
 *   adjacent_difference()       ─► har element − pichla element
 *
 *   NUMBERS
 *   ───────
 *   iota()                ─► range ko value, value+1, value+2 … se bharo
 *   gcd() / lcm()         ─► greatest common divisor / least common multiple
 *   midpoint()            ─► do numbers ka beech wala, overflow-safe (C++20)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  accumulate() ->  accumulate(first, last, init);
│                   accumulate(first, last, init, binary_op);
│  ✔ Definition : accumulate() init se shuru karke range ke har element
│                 ko jodta jaata hai (default +). Apna operation bhi de
│                 sakte ho — product, max, string join ...
│  ✔ Parameters : first, last → range
│                 init        → starting value (also decides the TYPE)
│                 binary_op   → optional f(total, element)
│  ✔ Returns    : the final total
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <functional>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5};
    cout << accumulate(v.begin(), v.end(), 0) << endl;    // 15
    cout << accumulate(v.begin(), v.end(), 1, multiplies<int>())
         << endl;                             // 120

    vector<double> price = {99.5, 49.5, 1.0};
    cout << accumulate(price.begin(), price.end(), 0.0) << endl;  // 150

    // join tags into one string
    vector<string> tags = {"cpp", "stl", "dsa"};
    string all = accumulate(tags.begin() + 1, tags.end(), tags[0],
        [](string a, const string& b) { return a + "," + b; });
    cout << all << endl;                      // cpp,stl,dsa

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reduce()  (C++17) ->  reduce(first, last);
│                        reduce(first, last, init);
│                        reduce(policy, first, last, init, binary_op);
│  ✔ Definition : reduce() bhi saare elements ko combine karta hai, lekin
│                 order fix nahi — isliye parallel chal sakta hai. Sirf
│                 + aur × jaise operations ke saath use karo jahan order
│                 se fark na pade.
│  ✔ Parameters : first, last → range,  init → start (default T{})
│                 policy → optional (std::execution::par for parallel)
│  ✔ Returns    : the combined value
│  ✔ Complexity : O(N)
│  ⚠ Subtraction / string joining → use accumulate (order matters)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    vector<int> steps = {4500, 7200, 6100, 8000};     // daily steps
    cout << reduce(steps.begin(), steps.end()) << endl;           // 25800
    cout << reduce(steps.begin(), steps.end(), 0LL) << endl;      // 25800

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  inner_product() ->  inner_product(first1, last1, first2, init);
│      inner_product(first1, last1, first2, init, op_add, op_mul);
│  ✔ Definition : Do ranges ke same position wale elements ko multiply
│                 karta hai aur sab results ko jod deta hai (dot product).
│                 init + a[0]*b[0] + a[1]*b[1] + ...
│  ✔ Parameters : first1, last1 → first range
│                 first2        → second range (same length)
│                 init          → starting value
│                 op_add, op_mul→ optional custom operations
│  ✔ Returns    : the final value
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
#include <functional>
using namespace std;

int main() {

    // bill = price × quantity, summed
    vector<int> price = {50, 20, 100};
    vector<int> qty   = {2, 3, 1};
    cout << inner_product(price.begin(), price.end(), qty.begin(), 0)
         << endl;                             // 260

    // how many answers match the key?
    vector<char> key = {'A', 'C', 'B', 'D'}, ans = {'A', 'B', 'B', 'D'};
    int score = inner_product(key.begin(), key.end(), ans.begin(), 0,
                              plus<int>(), equal_to<char>());
    cout << "Score: " << score << endl;       // Score: 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  transform_reduce()  (C++17) ->
│      transform_reduce(first, last, init, reduce_op, transform_op);
│      transform_reduce(first1, last1, first2, init);
│  ✔ Definition : Pehle har element par transform lagata hai, phir sab
│                 results ko reduce (combine) karta hai — ek hi pass mein.
│                 2-range version inner_product jaisa hai.
│  ✔ Parameters : first, last  → range,  init → start value
│                 reduce_op    → how to combine (e.g. plus)
│                 transform_op → what to do with each element
│  ✔ Returns    : the final value
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <functional>
using namespace std;

int main() {

    // total characters in all comments
    vector<string> comments = {"nice", "great post", "ok"};
    size_t chars = transform_reduce(comments.begin(), comments.end(),
                                    size_t(0), plus<>(),
                                    [](const string& s) { return s.size(); });
    cout << chars << endl;                    // 16

    // sum of squares
    vector<int> v = {1, 2, 3};
    cout << transform_reduce(v.begin(), v.end(), 0, plus<>(),
                             [](int x) { return x * x; }) << endl;   // 14

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  partial_sum() ->  partial_sum(first, last, d_first);
│                    partial_sum(first, last, d_first, binary_op);
│  ✔ Definition : Har position par ab tak ka running total likhta hai —
│                 out[i] = v[0] + v[1] + ... + v[i]. "Prefix sum" bhi
│                 kehte hain.
│  ✔ Parameters : first, last → input
│                 d_first     → output (can be the same range)
│                 binary_op   → optional (e.g. multiplies, max)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N)
│  ✔ Prefix sum trick: sum of v[l..r] = pre[r] - pre[l-1]  in O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4};
    vector<int> pre(4);
    partial_sum(v.begin(), v.end(), pre.begin());
    for (int x : pre) cout << x << " ";       // 1 3 6 10
    cout << endl;

    // bank balance after each transaction
    vector<int> txn = {1000, -200, -300, 500};
    vector<int> bal(4);
    partial_sum(txn.begin(), txn.end(), bal.begin());
    for (int b : bal) cout << b << " ";       // 1000 800 500 1000
    cout << endl;

    // sum of days 2..4 in O(1) using prefix sums
    vector<int> sales = {5, 3, 8, 6, 2}, ps(5);
    partial_sum(sales.begin(), sales.end(), ps.begin());
    cout << ps[3] - ps[0] << endl;            // 17   (3 + 8 + 6)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  inclusive_scan() | exclusive_scan()  (C++17) ->
│      inclusive_scan(first, last, d_first);
│      exclusive_scan(first, last, d_first, init);
│  ✔ Definition : inclusive_scan → partial_sum jaisa: current element
│                 bhi total mein shamil.
│                 exclusive_scan → total current element se PEHLE tak:
│                 out[i] = init + v[0] + ... + v[i-1]
│  ✔ Parameters : first, last → input,  d_first → output
│                 init → starting value (needed for exclusive_scan)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N)  (parallel-friendly)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4};
    vector<int> in(4), ex(4);

    inclusive_scan(v.begin(), v.end(), in.begin());
    exclusive_scan(v.begin(), v.end(), ex.begin(), 0);
    for (int x : in) cout << x << " ";        // 1 3 6 10
    cout << endl;
    for (int x : ex) cout << x << " ";        // 0 1 3 6
    cout << endl;

    // start index of each file when stored one after another
    vector<int> size = {300, 120, 500};
    vector<int> start(3);
    exclusive_scan(size.begin(), size.end(), start.begin(), 0);
    for (int s : start) cout << s << " ";     // 0 300 420

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  transform_inclusive_scan() | transform_exclusive_scan()  (C++17) ->
│      transform_inclusive_scan(first, last, d_first, op, transform);
│      transform_exclusive_scan(first, last, d_first, init, op, transform);
│  ✔ Definition : Pehle har element par transform lagata hai, phir uska
│                 running total (scan) banata hai — ek hi pass mein.
│  ✔ Parameters : first, last → input,  d_first → output
│                 op          → combine (e.g. plus<>())
│                 transform   → applied to each element first
│                 init        → start value (exclusive version)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
#include <functional>
using namespace std;

int main() {

    // running total distance walked (steps × 0.7 m)
    vector<int> steps = {1000, 2000, 1500};
    vector<double> metres(3);
    transform_inclusive_scan(steps.begin(), steps.end(), metres.begin(),
                             plus<>(), [](int s) { return s * 0.7; });
    for (double m : metres) cout << m << " "; // 700 2100 3150
    cout << endl;

    vector<int> v = {1, 2, 3}, ex(3);
    transform_exclusive_scan(v.begin(), v.end(), ex.begin(), 0, plus<>(),
                             [](int x) { return x * x; });
    for (int x : ex) cout << x << " ";        // 0 1 5

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  adjacent_difference() ->  adjacent_difference(first, last, d_first);
│                  adjacent_difference(first, last, d_first, binary_op);
│  ✔ Definition : Har element ka uske PICHLE element se fark likhta hai:
│                 out[0] = v[0],  out[i] = v[i] − v[i-1].
│                 partial_sum ka ulta kaam.
│  ✔ Parameters : first, last → input,  d_first → output
│                 binary_op   → optional (default minus)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    vector<int> v = {2, 5, 9, 14};
    vector<int> d(4);
    adjacent_difference(v.begin(), v.end(), d.begin());
    for (int x : d) cout << x << " ";         // 2 3 4 5
    cout << endl;

    // daily growth in followers
    vector<int> followers = {1000, 1050, 1200, 1180};
    vector<int> growth(4);
    adjacent_difference(followers.begin(), followers.end(), growth.begin());
    for (size_t i = 1; i < growth.size(); i++) cout << growth[i] << " ";
    cout << endl;                             // 50 150 -20

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  iota() ->  iota(first, last, start_value);
│  ✔ Definition : iota() range ko start_value, start_value+1,
│                 start_value+2 ... se bhar deta hai. Index list ya
│                 1 to N numbers banane ke liye.
│  ✔ Parameters : first, last  → range to fill
│                 start_value  → first value (then ++ each time)
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

int main() {

    vector<int> roll(5);
    iota(roll.begin(), roll.end(), 101);
    for (int r : roll) cout << r << " ";      // 101 102 103 104 105
    cout << endl;

    // sort INDEXES by marks (keep the original data)
    vector<int> marks = {70, 95, 60};
    vector<int> idx(3);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(),
         [&](int a, int b) { return marks[a] > marks[b]; });
    for (int i : idx) cout << i << " ";       // 1 0 2   (rank order)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  gcd() | lcm() | midpoint() ->  gcd(a, b);   lcm(a, b);   midpoint(a, b);
│  ✔ Definition : gcd() → sabse bada number jo dono ko divide kare
│                 lcm() → sabse chhota number jo dono se divide ho
│                 midpoint() → a aur b ka beech wala number, bina
│                 overflow ke (C++20)
│  ✔ Parameters : a, b → integers (midpoint: also floats / pointers)
│  ✔ Returns    : the result value
│  ✔ Complexity : gcd / lcm O(log min(a, b)),  midpoint O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <numeric>
#include <climits>
using namespace std;

int main() {

    cout << gcd(12, 18) << endl;              // 6
    cout << lcm(4, 6) << endl;                // 12

    // simplify a fraction 18/24
    int g = gcd(18, 24);
    cout << 18 / g << "/" << 24 / g << endl;  // 3/4

    // two buses every 15 and 20 min: when together again?
    cout << lcm(15, 20) << " min" << endl;    // 60 min

    int big = INT_MAX - 1;
    cout << midpoint(big, INT_MAX) << endl;   // 2147483646  (no overflow)

    return 0;
}

/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     6. 🔃 PARTITIONING ALGORITHMS                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is partitioning?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Splitting a range into TWO groups using a condition:
 *        elements where condition is TRUE  → go to the FRONT
 *        elements where condition is FALSE → go to the BACK
 *  ✔ It is NOT sorting — order inside each group can change
 *  ✔ Header:  #include <algorithm>
 *
 *        condition: is even?
 *
 *        before :  [1][2][3][4][5][6]
 *        after  :  [6][2][4] | [3][5][1]
 *                  ──true───   ──false──
 *                            ▲
 *                     partition point
 *
 *  ✔ Quick sort uses partition internally
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   partition()           ─► true wale front, false wale back
 *   stable_partition()    ─► same, lekin original order safe
 *   partition_copy()      ─► true / false ko do alag destinations mein
 *   partition_point()     ─► false group kahan se shuru hota hai
 *   is_partitioned()      ─► range already partitioned hai?
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  partition() ->  partition(first, last, predicate);
│  ✔ Definition : partition() range ko do groups mein baant deta hai —
│                 condition TRUE wale elements front mein, FALSE wale
│                 back mein. Group ke andar order fix nahi rehta.
│  ✔ Parameters : first, last → range
│                 predicate   → condition
│  ✔ Returns    : iterator to the first element of the FALSE group
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5, 6};
    auto mid = partition(v.begin(), v.end(), [](int x) { return x % 2 == 0; });

    cout << "Even: ";
    for (auto it = v.begin(); it != mid; ++it) cout << *it << " ";
    cout << endl;                             // Even: 6 2 4  (order may vary)
    cout << "Even count: " << mid - v.begin() << endl;    // Even count: 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  stable_partition() ->  stable_partition(first, last, predicate);
│  ✔ Definition : stable_partition() bhi partition karta hai, lekin har
│                 group ke andar elements ka ORIGINAL order safe rehta hai.
│  ✔ Parameters : first, last → range
│                 predicate   → condition
│  ✔ Returns    : iterator to the first element of the FALSE group
│  ✔ Complexity : O(N) with extra memory, else O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Task {
    string name;
    bool urgent;
};

int main() {

    vector<int> v = {1, 2, 3, 4, 5, 6};
    stable_partition(v.begin(), v.end(), [](int x) { return x % 2 == 0; });
    for (int x : v) cout << x << " ";         // 2 4 6 1 3 5
    cout << endl;

    // to-do list: urgent tasks first, but keep the order you added them
    vector<Task> todo = {{"email", false}, {"server fix", true},
                         {"lunch", false}, {"client call", true}};
    stable_partition(todo.begin(), todo.end(),
                     [](const Task& t) { return t.urgent; });
    for (const auto& t : todo) cout << t.name << " | ";
    // server fix | client call | email | lunch |

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  partition_copy() ->
│      partition_copy(first, last, d_true, d_false, predicate);
│  ✔ Definition : partition_copy() har element ko condition ke hisaab se
│                 do alag destinations mein copy karta hai — true wale
│                 ek mein, false wale doosre mein. Source safe rehta hai.
│  ✔ Parameters : first, last → source
│                 d_true      → output for TRUE elements
│                 d_false     → output for FALSE elements
│                 predicate   → condition
│  ✔ Returns    : pair of iterators (end of d_true, end of d_false)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    // exam result: pass and fail lists
    vector<int> marks = {72, 35, 88, 20, 55, 39};
    vector<int> pass, fail;

    partition_copy(marks.begin(), marks.end(),
                   back_inserter(pass), back_inserter(fail),
                   [](int m) { return m >= 40; });

    for (int m : pass) cout << m << " ";      // 72 88 55
    cout << endl;
    for (int m : fail) cout << m << " ";      // 35 20 39

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  partition_point() ->  partition_point(first, last, predicate);
│  ✔ Definition : Already partitioned range mein FALSE group ka pehla
│                 element dhundhta hai. Binary search use karta hai,
│                 isliye bahut fast hai.
│  ✔ Parameters : first, last → PARTITIONED range
│                 predicate   → the same condition
│  ✔ Returns    : iterator to the first element where predicate is false
│  ✔ Complexity : O(log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // sorted ages: first person who is NOT a minor (age >= 18)
    vector<int> ages = {5, 9, 14, 17, 18, 25, 40};
    auto adult = partition_point(ages.begin(), ages.end(),
                                 [](int a) { return a < 18; });

    cout << "Minors: " << adult - ages.begin() << endl;   // Minors: 4
    cout << "First adult age: " << *adult << endl;        // First adult age: 18

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  is_partitioned() ->  is_partitioned(first, last, predicate);
│  ✔ Definition : Check karta hai ki range already partitioned hai ya
│                 nahi — saare TRUE wale pehle, phir saare FALSE wale.
│  ✔ Parameters : first, last → range
│                 predicate   → condition
│  ✔ Returns    : true → partitioned,  false → not
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    auto isEven = [](int x) { return x % 2 == 0; };

    vector<int> a = {2, 4, 6, 1, 3};
    vector<int> b = {2, 1, 4, 3};

    cout << boolalpha;
    cout << is_partitioned(a.begin(), a.end(), isEven) << endl;   // true
    cout << is_partitioned(b.begin(), b.end(), isEven) << endl;   // false

    return 0;
}

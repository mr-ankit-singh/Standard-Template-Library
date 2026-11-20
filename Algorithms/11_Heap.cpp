/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       11. 🔢 HEAP ALGORITHMS ⭐⭐⭐                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a heap?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A way of arranging a vector so the BIGGEST element is always at
 *    the front (v[0])  → "max-heap"
 *  ✔ Each parent >= its children. It is NOT fully sorted.
 *  ✔ Get max: O(1),  add / remove: O(log N)
 *  ✔ priority_queue is built on these same functions
 *  ✔ Header:  #include <algorithm>
 *
 *        vector after make_heap:  [9][5][8][1][3][7]
 *
 *                     9            ← v[0] = max
 *                   /   \
 *                  5     8
 *                 / \   /
 *                1   3 7
 *
 *  ✔ For a MIN-heap pass greater<int>() to EVERY heap function
 *
 *  Order of calls (important!)
 *  ────────────────────────────────────────────────────────────────────────────
 *        ADD    :  v.push_back(x);   then  push_heap(v.begin(), v.end());
 *        REMOVE :  pop_heap(v.begin(), v.end());   then  v.pop_back();
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   make_heap()           ─► range ko heap banao (max front par)
 *   push_heap()           ─► naya (last) element heap mein sahi jagah
 *   pop_heap()            ─► max ko END par bhejo, baaki heap
 *   sort_heap()           ─► heap ko sorted (ascending) bana do
 *   is_heap()             ─► range heap hai ya nahi?
 *   is_heap_until()       ─► heap property kahan tak sahi hai?
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  make_heap() ->  make_heap(first, last);
│                  make_heap(first, last, comparator);
│  ✔ Definition : make_heap() range ko heap ki shape mein arrange karta
│                 hai — sabse bada element front (first) par aa jaata
│                 hai. Baaki elements fully sorted nahi hote.
│  ✔ Parameters : first, last → range
│                 comparator  → optional (greater<T>() = min-heap)
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> v = {3, 1, 8, 5, 9, 7};
    make_heap(v.begin(), v.end());
    cout << "Max: " << v.front() << endl;     // Max: 9

    vector<int> m = {3, 1, 8, 5, 9, 7};
    make_heap(m.begin(), m.end(), greater<int>());
    cout << "Min: " << m.front() << endl;     // Min: 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_heap() ->  push_heap(first, last);
│                  push_heap(first, last, comparator);
│  ✔ Definition : push_heap() maanta hai ki [first, last-1) already heap
│                 hai aur last wala element NAYA hai. Us naye element ko
│                 heap mein sahi jagah pahuncha deta hai.
│  ✔ Parameters : first, last → range (new element is at last - 1)
│                 comparator  → optional (same as make_heap)
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(log N)
│  ⚠ Pehle v.push_back(x), PHIR push_heap()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {5, 3, 4};
    make_heap(v.begin(), v.end());

    v.push_back(10);                          // 1. add at the end
    push_heap(v.begin(), v.end());            // 2. fix the heap
    cout << "Max: " << v.front() << endl;     // Max: 10

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop_heap() ->  pop_heap(first, last);
│                 pop_heap(first, last, comparator);
│  ✔ Definition : pop_heap() sabse bade element (front) ko range ke END
│                 par bhej deta hai aur baaki [first, last-1) ko phir se
│                 heap bana deta hai. Element delete NAHI hota.
│  ✔ Parameters : first, last → heap range
│                 comparator  → optional
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(log N)
│  ⚠ pop_heap() ke BAAD v.pop_back() se really remove karo
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {4, 9, 2, 7};
    make_heap(v.begin(), v.end());

    pop_heap(v.begin(), v.end());             // 1. max goes to the end
    cout << "Removed: " << v.back() << endl;  // Removed: 9
    v.pop_back();                             // 2. really remove it

    cout << "New max: " << v.front() << endl; // New max: 7

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  sort_heap() ->  sort_heap(first, last);
│                  sort_heap(first, last, comparator);
│  ✔ Definition : sort_heap() ek heap ko ascending sorted range mein
│                 badal deta hai (baar baar pop_heap karke). Iske baad
│                 range heap nahi rehti. make_heap + sort_heap = heap sort.
│  ✔ Parameters : first, last → a valid HEAP
│                 comparator  → optional
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {9, 4, 7, 1, 8, 2};
    make_heap(v.begin(), v.end());
    sort_heap(v.begin(), v.end());            // heap sort

    for (int x : v) cout << x << " ";         // 1 2 4 7 8 9

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  is_heap() | is_heap_until() ->  is_heap(first, last);
│                                  is_heap_until(first, last);
│  ✔ Definition : is_heap() check karta hai ki range valid (max) heap hai
│                 ya nahi. is_heap_until() batata hai ki shuru se kahan
│                 tak range heap hai — pehla galat element.
│  ✔ Parameters : first, last → range,  comparator → optional
│  ✔ Returns    : is_heap       → true / false
│                 is_heap_until → iterator to the first breaking element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {9, 5, 8, 1, 3, 7};
    vector<int> b = {9, 5, 8, 10, 3};

    cout << boolalpha;
    cout << is_heap(a.begin(), a.end()) << endl;  // true
    cout << is_heap(b.begin(), b.end()) << endl;  // false

    auto it = is_heap_until(b.begin(), b.end());
    cout << "Breaks at value " << *it << endl;    // Breaks at value 10

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — keep the K biggest orders (min-heap)
│  ✔ Min-heap of size K: smallest of the top K is at the front
│  ✔ New value bigger than front → replace it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> orders = {250, 900, 120, 700, 450, 1000, 300};
    const size_t K = 3;
    vector<int> top;                          // min-heap
    auto cmp = greater<int>();

    for (int o : orders) {
        top.push_back(o);
        push_heap(top.begin(), top.end(), cmp);
        if (top.size() > K) {
            pop_heap(top.begin(), top.end(), cmp);    // drop the smallest
            top.pop_back();
        }
    }

    sort(top.begin(), top.end(), cmp);
    for (int x : top) cout << x << " ";       // 1000 900 700

    return 0;
}

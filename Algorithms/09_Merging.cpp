/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       9. 🔗 MERGING ALGORITHMS                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is merging?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Joining TWO SORTED sequences into ONE sorted sequence
 *  ✔ Faster than "put together + sort again": O(N + M) instead of
 *    O((N + M) log (N + M))
 *  ✔ The heart of MERGE SORT
 *  ✔ Header:  #include <algorithm>
 *
 *        A = [1][4][7]         B = [2][3][8]
 *
 *        compare fronts, take the smaller each time:
 *        1 (A)  2 (B)  3 (B)  4 (A)  7 (A)  8 (B)
 *
 *        result = [1][2][3][4][7][8]
 *
 *  ⚠ Both inputs MUST be sorted (by the same order), otherwise the
 *    result is wrong — there is no error message
 *
 *  (set_union / set_intersection ... → 10_SetOperations)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   merge()               ─► do sorted ranges ko ek sorted range mein jodo
 *   inplace_merge()       ─► ek hi range ke do sorted halves ko jodo
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  merge() ->  merge(first1, last1, first2, last2, d_first);
│              merge(first1, last1, first2, last2, d_first, comparator);
│  ✔ Definition : merge() do SORTED ranges ko milakar ek naya sorted
│                 range DESTINATION mein banata hai. Duplicates dono
│                 taraf se aate hain (kuch hataya nahi jaata).
│  ✔ Parameters : first1, last1 → first sorted range
│                 first2, last2 → second sorted range
│                 d_first       → destination (size N + M)
│                 comparator    → optional (same order as the inputs)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N + M)
│  ✔ Stable     : equal elements — first range's come first
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

struct Event {
    int time;
    string what;
};

int main() {

    vector<int> a = {1, 4, 7}, b = {2, 3, 4, 8};
    vector<int> out;
    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(out));
    for (int x : out) cout << x << " ";       // 1 2 3 4 4 7 8
    cout << endl;

    // two branches' sorted sales logs → one timeline
    vector<Event> shopA = {{900, "A:sale"}, {1100, "A:sale"}};
    vector<Event> shopB = {{1000, "B:sale"}, {1200, "B:sale"}};
    vector<Event> all;
    merge(shopA.begin(), shopA.end(), shopB.begin(), shopB.end(),
          back_inserter(all),
          [](const Event& x, const Event& y) { return x.time < y.time; });
    for (const auto& e : all) cout << e.what << " ";
    // A:sale B:sale A:sale B:sale

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  inplace_merge() ->  inplace_merge(first, middle, last);
│                      inplace_merge(first, middle, last, comparator);
│  ✔ Definition : Ek hi range mein do sorted parts hon — [first, middle)
│                 aur [middle, last) — to inplace_merge() unhe usi jagah
│                 ek sorted range bana deta hai. Naya container nahi.
│  ✔ Parameters : first, last → whole range
│                 middle      → where the second sorted part starts
│                 comparator  → optional
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N) with extra memory, else O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // old sorted list + new sorted batch appended at the end
    vector<int> ids = {3, 8, 12, 20, 5, 9, 15};
    auto mid = ids.begin() + 4;               // new batch starts here

    inplace_merge(ids.begin(), mid, ids.end());
    for (int x : ids) cout << x << " ";       // 3 5 8 9 12 15 20

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Merge sort using inplace_merge
│  ✔ Split in half, sort each half (recursion), then merge
│  ✔ Always O(N log N) and stable
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void mergeSort(vector<int>::iterator first, vector<int>::iterator last) {
    if (last - first <= 1) return;
    auto mid = first + (last - first) / 2;
    mergeSort(first, mid);
    mergeSort(mid, last);
    inplace_merge(first, mid, last);
}

int main() {

    vector<int> v = {38, 27, 43, 3, 9, 82, 10};
    mergeSort(v.begin(), v.end());
    for (int x : v) cout << x << " ";         // 3 9 10 27 38 43 82

    return 0;
}

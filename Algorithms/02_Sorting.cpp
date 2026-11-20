/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       2. 🔢 SORTING ALGORITHMS                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is sorting?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Putting elements in an ORDER — small → big (ascending) by default
 *  ✔ For another order pass a comparator:  greater<int>()  or a lambda
 *  ✔ Header:  #include <algorithm>
 *  ✔ Needs RANDOM-ACCESS iterators (vector, array, deque, string)
 *    → list / forward_list have their own  .sort()
 *
 *  Stable vs unstable
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ STABLE  = items with EQUAL keys keep their original order
 *
 *        sort by marks:   (Riya 90) (Amit 80) (Neha 90) (Ravi 80)
 *
 *        stable_sort  →   (Amit 80) (Ravi 80) (Riya 90) (Neha 90)
 *                          Amit before Ravi, Riya before Neha — as given
 *        sort         →   equal ones MAY come in any order
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   sort()                ─► range ko ascending ya custom order mein arrange
 *   stable_sort()         ─► sort + equal elements ka ORIGINAL order safe
 *   partial_sort()        ─► sirf first k elements sorted
 *   partial_sort_copy()   ─► smallest k elements sorted, DESTINATION mein
 *   nth_element()         ─► nth position par sahi element, baaki unsorted
 *   is_sorted()           ─► range sorted hai ya nahi?
 *   is_sorted_until()     ─► sorted order kahan break hota hai?
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   WHICH ONE TO USE?                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                                   USE              TIME
 *   ─────────────────────────────────────  ───────────────  ──────────────
 *   whole range sorted                     sort             O(N log N)
 *   sorted + keep order of equal items     stable_sort      O(N log N)
 *   only top / bottom k in order           partial_sort     O(N log k)
 *   only the kth item (median, kth best)   nth_element      O(N) average
 *   just check if sorted                   is_sorted        O(N)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  sort() ->  sort(first, last);
│             sort(first, last, comparator);
│  ✔ Definition : sort() range ke elements ko ascending order ya custom
│                 comparator ke according arrange karta hai. Equal
│                 elements ka order fix nahi rehta (not stable).
│  ✔ Parameters : first, last → range to sort
│                 comparator  → optional, returns true if a comes before b
│  ✔ Returns    : nothing (void) — the range itself gets sorted
│  ✔ Complexity : O(N log N)
│  ⚠ Comparator must be "strict":  a < b  ✔     a <= b  ✘ (can crash)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> v = {47, 23, 90, 1, 56};

    sort(v.begin(), v.end());
    for (int x : v) cout << x << " ";         // 1 23 47 56 90
    cout << endl;

    sort(v.begin(), v.end(), greater<int>());
    for (int x : v) cout << x << " ";         // 90 56 47 23 1
    cout << endl;

    // sort words by length
    vector<string> w = {"banana", "kiwi", "apple", "fig"};
    sort(w.begin(), w.end(), [](const string& a, const string& b) {
        return a.size() < b.size();
    });
    for (const string& s : w) cout << s << " ";   // fig kiwi apple banana

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  stable_sort() ->  stable_sort(first, last);
│                    stable_sort(first, last, comparator);
│  ✔ Definition : stable_sort() elements ko sort karta hai aur equal
│                 elements ki ORIGINAL ORDER preserve karta hai.
│                 Multi-level sorting ke liye perfect.
│  ✔ Parameters : first, last → range to sort
│                 comparator  → optional
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N log N) with extra memory, else O(N log² N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Student {
    string name;
    int marks;
};

int main() {

    // list is already in "registration" order
    vector<Student> cls = {{"Riya", 90}, {"Amit", 80},
                           {"Neha", 90}, {"Ravi", 80}};

    stable_sort(cls.begin(), cls.end(),
                [](const Student& a, const Student& b) {
                    return a.marks < b.marks;
                });

    for (const auto& s : cls)
        cout << s.name << "(" << s.marks << ") ";
    // Amit(80) Ravi(80) Riya(90) Neha(90)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  partial_sort() ->  partial_sort(first, middle, last);
│                     partial_sort(first, middle, last, comparator);
│  ✔ Definition : partial_sort() range ke first part [first, middle) ko
│                 sorted order mein arrange karta hai. Baaki elements
│                 kisi bhi order mein reh jaate hain.
│  ✔ Parameters : first, last → full range
│                 middle      → kahan tak sorted chahiye (first + k)
│                 comparator  → optional
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N log k)   — faster than full sort when k is small
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> v = {9, 4, 7, 1, 8, 2, 6};

    partial_sort(v.begin(), v.begin() + 3, v.end());
    for (int i = 0; i < 3; i++) cout << v[i] << " ";  // 1 2 4
    cout << endl;

    // top 3 scores of a game (highest first)
    vector<int> score = {450, 980, 720, 300, 860, 610};
    partial_sort(score.begin(), score.begin() + 3, score.end(),
                 greater<int>());
    for (int i = 0; i < 3; i++) cout << score[i] << " ";  // 980 860 720

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  partial_sort_copy() ->
│      partial_sort_copy(first, last, d_first, d_last);
│      partial_sort_copy(first, last, d_first, d_last, comparator);
│  ✔ Definition : Source range ke smallest elements ko sorted order mein
│                 DESTINATION range mein copy karta hai.
│                 Source range directly sort nahi hoti (original safe).
│  ✔ Parameters : first, last     → source range
│                 d_first, d_last → destination (its size = how many)
│                 comparator      → optional
│  ✔ Returns    : iterator to the end of the copied part in destination
│  ✔ Complexity : O(N log k)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // 3 cheapest flights, original list unchanged
    vector<int> fares = {5400, 3200, 6100, 2900, 4500};
    vector<int> cheap(3);

    partial_sort_copy(fares.begin(), fares.end(), cheap.begin(), cheap.end());

    for (int f : cheap) cout << f << " ";     // 2900 3200 4500
    cout << endl;
    for (int f : fares) cout << f << " ";     // 5400 3200 6100 2900 4500

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  nth_element() ->  nth_element(first, nth, last);
│                    nth_element(first, nth, last, comparator);
│  ✔ Definition : nth position par wahi element aata hai jo full sort ke
│                 baad wahan hota. Usse pehle sab <= aur baad mein sab >=
│                 hote hain — LEKIN puri range sorted nahi hoti.
│  ✔ Parameters : first, last → range
│                 nth         → position you want correct
│                 comparator  → optional
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N) on average   — fastest way to get kth element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    // median house price
    vector<int> price = {45, 12, 80, 33, 60, 25, 70};
    auto mid = price.begin() + price.size() / 2;
    nth_element(price.begin(), mid, price.end());
    cout << "Median: " << *mid << endl;       // Median: 45

    // 2nd highest salary
    vector<int> sal = {300, 900, 500, 700, 100};
    nth_element(sal.begin(), sal.begin() + 1, sal.end(), greater<int>());
    cout << "2nd highest: " << sal[1] << endl;    // 2nd highest: 700

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  is_sorted() ->  is_sorted(first, last);
│                  is_sorted(first, last, comparator);
│  ✔ Definition : is_sorted() check karta hai ki given range sorted order
│                 mein hai ya nahi. Sorting nahi karta, sirf check.
│  ✔ Parameters : first, last → range
│                 comparator  → optional (check for that order)
│  ✔ Returns    : true → sorted,  false → not sorted
│  ✔ Complexity : O(N)
│  ✔ Use when   : binary search se pehle data check karna ho
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> a = {1, 2, 2, 5, 9};
    vector<int> b = {1, 5, 3};
    vector<int> c = {9, 5, 1};

    cout << boolalpha;
    cout << is_sorted(a.begin(), a.end()) << endl;    // true
    cout << is_sorted(b.begin(), b.end()) << endl;    // false
    cout << is_sorted(c.begin(), c.end(), greater<int>()) << endl;  // true

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  is_sorted_until() ->  is_sorted_until(first, last);
│                        is_sorted_until(first, last, comparator);
│  ✔ Definition : is_sorted_until() first position return karta hai jahan
│                 sorted order break hota hai.
│  ✔ Parameters : first, last → range
│                 comparator  → optional
│  ✔ Returns    : iterator to the first "out of order" element
│                 poori range sorted hai → last
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // timestamps must always increase — find the first wrong one
    vector<int> ts = {100, 105, 110, 108, 120};

    auto it = is_sorted_until(ts.begin(), ts.end());
    cout << "Sorted length: " << it - ts.begin() << endl;  // Sorted length: 3
    cout << "Problem value: " << *it << endl; // Problem value: 108

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Sorting objects by many keys
│  ✔ Compare key 1 first; if equal, compare key 2 ...
│  ✔ tie(a.x, a.y) < tie(b.x, b.y) does it in one line
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <tuple>
#include <algorithm>
using namespace std;

struct Product {
    string name;
    int rating;
    int price;
};

int main() {

    // shop listing: best rating first, then cheaper first
    vector<Product> list = {{"Pen A", 4, 50}, {"Pen B", 5, 80},
                            {"Pen C", 4, 30}, {"Pen D", 5, 60}};

    sort(list.begin(), list.end(), [](const Product& a, const Product& b) {
        return tie(b.rating, a.price) < tie(a.rating, b.price);
    });

    for (const auto& p : list) cout << p.name << " ";
    // Pen D Pen B Pen C Pen A

    return 0;
}

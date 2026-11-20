/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  17. 🆕 C++20 / C++23 RANGES ALGORITHMS                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What are ranges?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ New versions of the algorithms in namespace  std::ranges
 *  ✔ Pass the WHOLE container — no more begin() / end()
 *
 *        old :  sort(v.begin(), v.end());
 *        new :  ranges::sort(v);
 *
 *  ✔ PROJECTIONS: tell the algorithm WHICH member to look at
 *        ranges::sort(students, {}, &Student::marks);   // sort by marks
 *  ✔ VIEWS: lazy pipelines with  |  (nothing is copied)
 *        v | views::filter(isEven) | views::transform(square)
 *  ✔ Safer: you can't mix iterators of two different containers
 *  ✔ Headers:  #include <algorithm>   #include <ranges>
 *  ✔ Compile:  g++ -std=c++20  (C++23 parts: -std=c++23)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SAME AS THE CLASSIC ONES  (take the whole range)
 *   ────────────────────────────────────────────────
 *   ranges::find() / find_if()      ─► search
 *   ranges::sort() / stable_sort()  ─► sort
 *   ranges::reverse() / rotate()    ─► rearrange
 *   ranges::count() / count_if()    ─► count
 *   ranges::min() / max()           ─► smallest / biggest VALUE
 *   ranges::min_element() ...       ─► iterator versions
 *   ranges::binary_search()         ─► sorted search
 *   ranges::lower_bound() / upper_bound()
 *   ranges::partition() / unique() / copy() / fill() / transform() ...
 *   (almost every algorithm has a ranges:: version)
 *
 *   NEW IN C++23
 *   ────────────
 *   ranges::contains()              ─► is the value present? (true/false)
 *   ranges::starts_with() / ends_with()  ─► prefix / suffix check
 *   ranges::fold_left()             ─► accumulate for ranges
 *   ranges::find_last()             ─► search from the end
 *
 *   VIEWS  (<ranges>, lazy)
 *   ───────────────────────
 *   views::filter     ─► keep elements that match
 *   views::transform  ─► change each element
 *   views::take / drop      ─► first N / skip N
 *   views::reverse    ─► backwards
 *   views::iota       ─► numbers a, a+1, a+2 ...
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  ranges::sort() | ranges::find() | ranges::count() ->
│      ranges::sort(range);          ranges::sort(range, comp, proj);
│      ranges::find(range, value);   ranges::count(range, value);
│  ✔ Definition : Purane algorithms jaisa hi kaam, bas poora container
│                 seedha pass karo — begin() / end() likhne ki zaroorat
│                 nahi. Galat iterator pair ka bug khatam.
│  ✔ Parameters : range → the container (or a view)
│                 comp  → optional comparator,  proj → optional projection
│  ✔ Returns    : same idea as the classic version
│                 (find → iterator, count → number, sort → end iterator)
│  ✔ Complexity : same as the classic version
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> v = {40, 10, 30, 10, 20};

    ranges::sort(v);
    for (int x : v) cout << x << " ";         // 10 10 20 30 40
    cout << endl;

    ranges::sort(v, greater<>());
    for (int x : v) cout << x << " ";         // 40 30 20 10 10
    cout << endl;

    cout << ranges::count(v, 10) << endl;     // 2

    auto it = ranges::find(v, 30);
    cout << it - v.begin() << endl;           // 1

    cout << ranges::max(v) << " " << ranges::min(v) << endl;   // 40 10

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Projections ->  ranges::algo(range, comparator, &Type::member);
│  ✔ Definition : Projection batata hai ki compare karte waqt object ka
│                 KAUN SA member dekhna hai. Lambda likhne ki zaroorat
│                 nahi — sirf member ka naam do.
│  ✔ Parameters : comparator → {} means default (less)
│                 projection → &Type::member  or a lambda
│  ✔ Returns    : same as the algorithm
│  ✔ Complexity : same as the algorithm
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
using namespace std;

struct Student {
    string name;
    int marks;
};

int main() {

    vector<Student> cls = {{"Riya", 88}, {"Amit", 72}, {"Neha", 95}};

    ranges::sort(cls, {}, &Student::marks);           // by marks
    for (const auto& s : cls) cout << s.name << " "; // Amit Riya Neha
    cout << endl;

    ranges::sort(cls, greater<>(), &Student::marks); // high → low
    cout << cls[0].name << endl;              // Neha

    auto it = ranges::find(cls, string("Riya"), &Student::name);
    cout << it->marks << endl;                // 88

    auto best = ranges::max_element(cls, {}, &Student::marks);
    cout << best->name << endl;               // Neha

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  ranges::binary_search() | lower_bound() | upper_bound() ->
│      ranges::binary_search(range, value);
│      ranges::lower_bound(range, value);
│  ✔ Definition : Sorted range par binary search — classic version jaisa,
│                 bas container seedha pass karo. Projection bhi de sakte
│                 ho (object ke kisi member par search).
│  ✔ Parameters : range → SORTED range,  value → target
│                 comp, proj → optional
│  ✔ Returns    : binary_search → bool,  bounds → iterator
│  ✔ Complexity : O(log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {10, 20, 20, 30, 40};

    cout << boolalpha << ranges::binary_search(v, 30) << endl;    // true

    auto lo = ranges::lower_bound(v, 20);
    auto hi = ranges::upper_bound(v, 20);
    cout << lo - v.begin() << " " << hi - v.begin() << endl;      // 1 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  ranges::reverse() | rotate() | partition() | unique() ->
│      ranges::reverse(range);
│      ranges::rotate(range, middle);
│      ranges::partition(range, pred);
│      ranges::unique(range);
│  ✔ Definition : Classic rearranging algorithms ke ranges versions.
│                 Jo algorithms "naya end" dete the (partition, unique),
│                 woh ab ek SUBRANGE return karte hain — [begin, end).
│  ✔ Parameters : range + the usual extra argument
│  ✔ Returns    : reverse → end iterator,  others → subrange
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5};
    ranges::reverse(v);
    for (int x : v) cout << x << " ";         // 5 4 3 2 1
    cout << endl;

    ranges::rotate(v, v.begin() + 2);
    for (int x : v) cout << x << " ";         // 3 2 1 5 4
    cout << endl;

    // unique returns the "tail" to erase
    vector<int> d = {1, 1, 2, 2, 3};
    auto tail = ranges::unique(d);
    d.erase(tail.begin(), tail.end());
    for (int x : d) cout << x << " ";         // 1 2 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  ranges::contains() | starts_with() | ends_with()  (C++23) ->
│      ranges::contains(range, value);
│      ranges::starts_with(range1, range2);
│      ranges::ends_with(range1, range2);
│  ✔ Definition : contains → value range mein hai ya nahi (true/false).
│                 starts_with / ends_with → range doosri range se shuru /
│                 khatam hoti hai ya nahi. find() != end() likhne se easy.
│  ✔ Parameters : range(s) + value,  optional predicate / projections
│  ✔ Returns    : true / false
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> blocked = {101, 205, 330};
    cout << boolalpha;
    cout << ranges::contains(blocked, 205) << endl;   // true

    vector<int> otp = {4, 7, 1, 9, 2, 6};
    vector<int> pre = {4, 7}, suf = {2, 6};
    cout << ranges::starts_with(otp, pre) << endl;    // true
    cout << ranges::ends_with(otp, suf) << endl;      // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  ranges::fold_left() | ranges::find_last()  (C++23) ->
│      ranges::fold_left(range, init, op);
│      ranges::find_last(range, value);
│  ✔ Definition : fold_left → accumulate ka ranges version: init se shuru
│                 karke har element ko op se jodta hai (left to right).
│                 find_last → value ka AAKHRI occurrence dhundhta hai.
│  ✔ Parameters : range, init (start value), op (e.g. plus<>())
│                 find_last: range + value
│  ✔ Returns    : fold_left → final value
│                 find_last → subrange starting at the last match
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> cart = {250, 120, 80};
    cout << ranges::fold_left(cart, 0, plus<>()) << endl;     // 450

    vector<int> logins = {3, 7, 3, 9, 3, 5};      // user ids
    auto last = ranges::find_last(logins, 3);
    cout << "Last seen at index " << last.begin() - logins.begin() << endl;
    // Last seen at index 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Views — filter | transform | take | drop | reverse | iota ->
│      range | views::filter(pred) | views::transform(f) | views::take(n)
│  ✔ Definition : View ek "lens" hai jo data ko copy kiye bina naye tarike
│                 se dikhata hai. | (pipe) se kai steps jod sakte ho.
│                 Kaam tab hota hai jab aap loop chalate ho (lazy).
│  ✔ Parameters : the range on the left, the view adaptor on the right
│  ✔ Returns    : a view (loop over it, or copy into a container)
│  ✔ Complexity : O(1) to build, work is done while iterating
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <ranges>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8};

    // squares of even numbers
    for (int x : v | views::filter([](int n) { return n % 2 == 0; })
                   | views::transform([](int n) { return n * n; }))
        cout << x << " ";                     // 4 16 36 64
    cout << endl;

    for (int x : v | views::reverse | views::take(3))
        cout << x << " ";                     // 8 7 6
    cout << endl;

    for (int x : v | views::drop(6)) cout << x << " ";    // 7 8
    cout << endl;

    for (int x : views::iota(1, 6)) cout << x << " ";     // 1 2 3 4 5
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — top 3 passing students with ranges + views
│  ✔ Sort by marks (projection), filter passed, take 3 — readable!
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <ranges>
using namespace std;

struct Student {
    string name;
    int marks;
};

int main() {

    vector<Student> cls = {{"Riya", 88}, {"Amit", 35}, {"Neha", 95},
                           {"Ravi", 72}, {"Sara", 60}, {"Karan", 20}};

    ranges::sort(cls, greater<>(), &Student::marks);

    auto top3 = cls
              | views::filter([](const Student& s) { return s.marks >= 40; })
              | views::take(3);

    for (const auto& s : top3) cout << s.name << " ";     // Neha Riya Ravi

    return 0;
}

/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     10. 🧮 SET OPERATIONS ALGORITHMS                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What are set operations?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Maths set operations on two SORTED ranges:
 *
 *        A = {1, 2, 3, 4}        B = {3, 4, 5, 6}
 *
 *        union                A ∪ B  = {1, 2, 3, 4, 5, 6}   in A or B
 *        intersection         A ∩ B  = {3, 4}               in both
 *        difference           A − B  = {1, 2}               in A, not B
 *        symmetric difference A △ B  = {1, 2, 5, 6}         in only one
 *        includes(A, {2, 3})          = true                 subset?
 *
 *  ✔ Work on sorted vectors, arrays, std::set ... (anything sorted)
 *  ✔ Result goes to a destination (use back_inserter / inserter)
 *  ✔ Header:  #include <algorithm>
 *  ⚠ Both ranges MUST be sorted (same order) — else wrong results
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   set_union()                 ─► A ∪ B — dono ke saare elements
 *   set_intersection()          ─► A ∩ B — jo dono mein common hain
 *   set_difference()            ─► A − B — jo A mein hain, B mein nahi
 *   set_symmetric_difference()  ─► A △ B — jo sirf ek mein hain
 *   includes()                  ─► kya B poora A ke andar hai?
 *
 *  ✔ Parameters (same for all 4 set_ functions):
 *        first1, last1 → sorted range A
 *        first2, last2 → sorted range B
 *        d_first       → destination
 *        comparator    → optional
 *  ✔ Returns : iterator just after the last written element
 *  ✔ Complexity : O(N + M)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  set_union() ->  set_union(first1, last1, first2, last2, d_first);
│  ✔ Definition : set_union() dono sorted ranges ke saare elements ko ek
│                 sorted result mein deta hai. Common element sirf EK
│                 baar aata hai.
│  ✔ Parameters : two sorted ranges + destination (+ comparator)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N + M)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4}, b = {3, 4, 5, 6};
    vector<int> u;
    set_union(a.begin(), a.end(), b.begin(), b.end(), back_inserter(u));
    for (int x : u) cout << x << " ";         // 1 2 3 4 5 6
    cout << endl;

    // all skills needed by a team (two members' skill lists, sorted)
    vector<string> ravi = {"C++", "Git", "SQL"};
    vector<string> neha = {"Docker", "Git", "Python"};
    vector<string> team;
    set_union(ravi.begin(), ravi.end(), neha.begin(), neha.end(),
              back_inserter(team));
    for (const auto& s : team) cout << s << " ";  // C++ Docker Git Python SQL

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  set_intersection() ->
│      set_intersection(first1, last1, first2, last2, d_first);
│  ✔ Definition : set_intersection() sirf woh elements deta hai jo DONO
│                 sorted ranges mein present hain (common elements).
│  ✔ Parameters : two sorted ranges + destination (+ comparator)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N + M)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4}, b = {3, 4, 5, 6};
    vector<int> common;
    set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                     back_inserter(common));
    for (int x : common) cout << x << " ";    // 3 4
    cout << endl;

    // mutual friends (sorted friend lists)
    vector<string> amit = {"Ajay", "Neha", "Ravi", "Zoya"};
    vector<string> sara = {"Kiran", "Neha", "Zoya"};
    vector<string> mutual;
    set_intersection(amit.begin(), amit.end(), sara.begin(), sara.end(),
                     back_inserter(mutual));
    for (const auto& f : mutual) cout << f << " ";    // Neha Zoya

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  set_difference() ->
│      set_difference(first1, last1, first2, last2, d_first);
│  ✔ Definition : set_difference() woh elements deta hai jo PEHLI range
│                 mein hain lekin doosri mein NAHI hain (A − B).
│  ✔ Parameters : two sorted ranges + destination (+ comparator)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N + M)
│  ⚠ Order matters:  A − B  ≠  B − A
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4}, b = {3, 4, 5, 6};
    vector<int> d;
    set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(d));
    for (int x : d) cout << x << " ";         // 1 2
    cout << endl;

    // students who have NOT submitted the assignment
    vector<int> all = {101, 102, 103, 104, 105};
    vector<int> submitted = {101, 103, 104};
    vector<int> pending;
    set_difference(all.begin(), all.end(), submitted.begin(), submitted.end(),
                   back_inserter(pending));
    for (int r : pending) cout << r << " ";   // 102 105

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  set_symmetric_difference() ->
│      set_symmetric_difference(first1, last1, first2, last2, d_first);
│  ✔ Definition : Woh elements deta hai jo SIRF EK range mein hain —
│                 dono mein common wale hata diye jaate hain.
│                 = (A − B) ∪ (B − A)
│  ✔ Parameters : two sorted ranges + destination (+ comparator)
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N + M)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    // what changed between yesterday's and today's file list?
    vector<int> yesterday = {1, 2, 3, 4};
    vector<int> today     = {3, 4, 5, 6};
    vector<int> changed;
    set_symmetric_difference(yesterday.begin(), yesterday.end(),
                             today.begin(), today.end(),
                             back_inserter(changed));
    for (int x : changed) cout << x << " ";   // 1 2 5 6

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  includes() ->  includes(first1, last1, first2, last2);
│  ✔ Definition : includes() check karta hai ki doosri sorted range ke
│                 SAARE elements pehli sorted range mein maujood hain ya
│                 nahi (subset check).
│  ✔ Parameters : first1, last1 → bigger sorted range (A)
│                 first2, last2 → sorted range to look for (B)
│                 comparator    → optional
│  ✔ Returns    : true → B is inside A,  false → not
│  ✔ Complexity : O(N + M)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4, 5};
    vector<int> b = {2, 4}, c = {2, 6};
    cout << boolalpha;
    cout << includes(a.begin(), a.end(), b.begin(), b.end()) << endl; // true
    cout << includes(a.begin(), a.end(), c.begin(), c.end()) << endl; // false

    // does the candidate have all required skills?
    vector<string> has = {"C++", "Git", "Linux", "SQL"};
    vector<string> need = {"C++", "SQL"};
    cout << includes(has.begin(), has.end(), need.begin(), need.end())
         << endl;                             // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Set operations on std::set
│  ✔ std::set is already sorted → use inserter(result, result.end())
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    set<int> a = {1, 3, 5, 7}, b = {3, 4, 5};
    set<int> both;
    set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                     inserter(both, both.end()));
    for (int x : both) cout << x << " ";      // 3 5

    return 0;
}

/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   4. 🗑️  REMOVE / ERASE ALGORITHMS                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The BIG confusion: remove() does NOT really delete!
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Algorithms only see ITERATORS, they can't change a container's size
 *  ✔ So remove() moves the elements you KEEP to the front and returns the
 *    "new logical end". The tail still has leftover (garbage) values.
 *  ✔ To really delete, call the container's erase() on that tail
 *    → this is the "erase-remove idiom"
 *
 *        v = [1][0][2][0][3]          remove(v.begin(), v.end(), 0)
 *
 *        v = [1][2][3][0][3]          size is STILL 5
 *                      ▲
 *                 returned iterator (new end)
 *
 *        v.erase(newEnd, v.end());   → v = [1][2][3]   size 3 ✔
 *
 *  ✔ C++20 shortcut:  std::erase(v, 0);   std::erase_if(v, cond);
 *  ✔ Header:  #include <algorithm>
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   REMOVE
 *   ──────
 *   remove()              ─► value ko logically hatao, baaki front mein
 *   remove_if()           ─► condition wale logically hatao
 *   remove_copy()         ─► copy karo, value skip karo
 *   remove_copy_if()      ─► copy karo, condition wale skip karo
 *
 *   UNIQUE
 *   ──────
 *   unique()              ─► consecutive duplicates hatao
 *   unique_copy()         ─► consecutive duplicates skip karke copy
 *
 *   REALLY DELETE
 *   ─────────────
 *   erase-remove idiom    ─► v.erase(remove(...), v.end())
 *   std::erase()          ─► C++20: value ke saare elements delete
 *   std::erase_if()       ─► C++20: condition wale saare delete
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  remove() ->  remove(first, last, value);
│  ✔ Definition : remove() range mein given value ki occurrences ko
│                 logical way se hatata hai — baaki elements front ki
│                 taraf shift ho jaate hain. Container ka size SAME rehta.
│  ✔ Parameters : first, last → range
│                 value       → value to remove
│  ✔ Returns    : iterator to the NEW logical end
│  ✔ Complexity : O(N)
│  ⚠ Size change nahi hota — erase() ke saath use karo
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 0, 2, 0, 3};

    auto newEnd = remove(v.begin(), v.end(), 0);
    cout << v.size() << endl;                 // 5   (not deleted yet!)
    for (auto it = v.begin(); it != newEnd; ++it)
        cout << *it << " ";                   // 1 2 3
    cout << endl;

    v.erase(newEnd, v.end());                 // now really delete
    cout << v.size() << endl;                 // 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  remove_if() ->  remove_if(first, last, predicate);
│  ✔ Definition : remove_if() un elements ko logically hatata hai jo
│                 given condition satisfy karte hain. Baaki front mein.
│  ✔ Parameters : first, last → range
│                 predicate   → condition (true = remove)
│  ✔ Returns    : iterator to the NEW logical end
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct User {
    string name;
    bool active;
};

int main() {

    vector<int> marks = {35, 80, 20, 67, 39, 90};
    marks.erase(remove_if(marks.begin(), marks.end(),
                          [](int m) { return m < 40; }),
                marks.end());
    for (int m : marks) cout << m << " ";     // 80 67 90
    cout << endl;

    // delete inactive accounts
    vector<User> users = {{"amit", true}, {"bot1", false}, {"neha", true}};
    users.erase(remove_if(users.begin(), users.end(),
                          [](const User& u) { return !u.active; }),
                users.end());
    for (const auto& u : users) cout << u.name << " ";    // amit neha

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  remove_copy() ->  remove_copy(first, last, d_first, value);
│  ✔ Definition : remove_copy() source range ke elements ko destination
│                 mein copy karta hai, lekin given value ko skip karta
│                 hai. Source bilkul change nahi hota.
│  ✔ Parameters : first, last → source
│                 d_first     → destination
│                 value       → value to skip
│  ✔ Returns    : iterator just after the last copied element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    // phone number without dashes, original kept
    string raw = "987-654-3210";
    string clean;
    remove_copy(raw.begin(), raw.end(), back_inserter(clean), '-');

    cout << clean << endl;                    // 9876543210
    cout << raw << endl;                      // 987-654-3210

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  remove_copy_if() ->  remove_copy_if(first, last, d_first, predicate);
│  ✔ Definition : remove_copy_if() source range ko destination mein copy
│                 karta hai, lekin jo elements predicate satisfy karte
│                 hain unhe skip karta hai.
│  ✔ Parameters : first, last → source
│                 d_first     → destination
│                 predicate   → condition (true = skip)
│  ✔ Returns    : iterator just after the last copied element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
#include <iterator>
#include <cctype>
using namespace std;

int main() {

    // keep only letters of a username
    string input = "r@vi_99!";
    string letters;
    remove_copy_if(input.begin(), input.end(), back_inserter(letters),
                   [](char c) { return !isalpha(c); });
    cout << letters << endl;                  // rvi

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  unique() ->  unique(first, last);
│               unique(first, last, predicate);
│  ✔ Definition : unique() consecutive (side-by-side) duplicate elements
│                 ko hatata/shift karta hai aur new logical end iterator
│                 return karta hai. Size change nahi hota.
│  ✔ Parameters : first, last → range
│                 predicate   → optional "are these equal?" check
│  ✔ Returns    : iterator to the new logical end
│  ✔ Complexity : O(N)
│  ⚠ Saare duplicates hatane hain → pehle sort(), phir unique() + erase()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 1, 2, 2, 2, 3, 1};
    v.erase(unique(v.begin(), v.end()), v.end());
    for (int x : v) cout << x << " ";         // 1 2 3 1   (last 1 stays)
    cout << endl;

    // remove ALL duplicates: sort + unique + erase
    vector<int> ids = {5, 3, 5, 1, 3, 5};
    sort(ids.begin(), ids.end());
    ids.erase(unique(ids.begin(), ids.end()), ids.end());
    for (int x : ids) cout << x << " ";       // 1 3 5

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  unique_copy() ->  unique_copy(first, last, d_first);
│                    unique_copy(first, last, d_first, predicate);
│  ✔ Definition : unique_copy() source range ke consecutive duplicates
│                 ko skip karke destination mein unique sequence copy
│                 karta hai.
│  ✔ Parameters : first, last → source
│                 d_first     → destination
│                 predicate   → optional equality check
│  ✔ Returns    : iterator just after the last copied element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    // collapse many spaces into one
    string text = "hello    world   from   STL";
    string clean;
    unique_copy(text.begin(), text.end(), back_inserter(clean),
                [](char a, char b) { return a == ' ' && b == ' '; });
    cout << clean << endl;                    // hello world from STL

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  std::erase() | std::erase_if()  (C++20) ->  erase(container, value);
│                                              erase_if(container, pred);
│  ✔ Definition : Container se value (ya condition wale) elements ko
│                 SACH MEIN delete karta hai — ek line mein, erase-remove
│                 likhne ki zaroorat nahi.
│  ✔ Parameters : container → vector, string, deque, list, map, set ...
│                 value     → value to delete,  pred → condition
│  ✔ Returns    : number of elements deleted
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <map>
using namespace std;

int main() {

    vector<int> v = {1, 0, 2, 0, 3};
    auto n = erase(v, 0);
    cout << n << " " << v.size() << endl;     // 2 3

    string s = "b a n a n a";
    erase(s, ' ');
    cout << s << endl;                        // banana

    // remove out-of-stock items from a map
    map<string, int> stock = {{"pen", 0}, {"book", 4}, {"bag", 0}};
    erase_if(stock, [](const auto& p) { return p.second == 0; });
    cout << stock.size() << endl;             // 1

    return 0;
}

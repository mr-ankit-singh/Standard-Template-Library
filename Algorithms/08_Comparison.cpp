/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  8. ⚖️  COMPARISON / CHECKING ALGORITHMS                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What do they do?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ COMPARE two ranges → are they equal? where do they differ?
 *    which comes first in dictionary order?
 *  ✔ CHECK one range    → do all / any / none of the elements match?
 *  ✔ They never change the data
 *  ✔ Header:  #include <algorithm>
 *
 *        a = [1][2][3][4]
 *        b = [1][2][9][4]
 *                   ▲
 *        mismatch → first place they differ (index 2)
 *        equal    → false
 *
 *  (is_permutation → 12_Permutation,  includes → 10_SetOperations)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   COMPARE TWO RANGES
 *   ──────────────────
 *   equal()                     ─► do ranges same hain?
 *   mismatch()                  ─► pehli jagah jahan alag hain
 *   lexicographical_compare()   ─► dictionary order mein pehle kaun?
 *   lexicographical_compare_three_way()  ─► <, ==, > ek saath (C++20)
 *
 *   CHECK A CONDITION
 *   ─────────────────
 *   all_of()                    ─► SAARE elements condition satisfy?
 *   any_of()                    ─► KOI EK element satisfy?
 *   none_of()                   ─► KOI BHI satisfy nahi karta?
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  equal() ->  equal(first1, last1, first2);
│              equal(first1, last1, first2, last2);
│              equal(first1, last1, first2, predicate);
│  ✔ Definition : equal() do ranges ko element-by-element compare karta
│                 hai. Har position par value same ho to true.
│  ✔ Parameters : first1, last1 → first range
│                 first2(,last2)→ second range (give last2 to also check
│                                 that the sizes match)
│                 predicate     → optional custom "equal" test
│  ✔ Returns    : true → same,  false → different
│  ✔ Complexity : O(N)
│  ⚠ Without last2, second range must be at least as long as the first
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3}, b = {1, 2, 3}, c = {1, 2};

    cout << boolalpha;
    cout << equal(a.begin(), a.end(), b.begin()) << endl;     // true
    cout << equal(a.begin(), a.end(), c.begin(), c.end()) << endl;  // false

    // case-insensitive compare of two codes
    string x = "ABC123", y = "abc123";
    bool same = equal(x.begin(), x.end(), y.begin(), y.end(),
                      [](char p, char q) { return tolower(p) == tolower(q); });
    cout << same << endl;                     // true

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  mismatch() ->  mismatch(first1, last1, first2);
│                 mismatch(first1, last1, first2, last2);
│                 mismatch(first1, last1, first2, predicate);
│  ✔ Definition : mismatch() dono ranges ko saath-saath chalata hai aur
│                 PEHLI position deta hai jahan values alag hoti hain.
│  ✔ Parameters : first1, last1 → first range
│                 first2(,last2)→ second range
│                 predicate     → optional equality test
│  ✔ Returns    : pair of iterators → mismatch position in each range
│                 (no difference → .first == last1)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    // where does the typed password go wrong?
    string real  = "sunrise42";
    string typed = "sunrize42";

    auto [p, q] = mismatch(real.begin(), real.end(),
                           typed.begin(), typed.end());
    cout << "Wrong at " << p - real.begin() << endl;  // Wrong at 5
    cout << *p << " vs " << *q << endl;       // s vs z

    // common prefix of two paths
    string a = "/home/ravi/docs", b = "/home/ravi/music";
    auto [i, j] = mismatch(a.begin(), a.end(), b.begin(), b.end());
    cout << string(a.begin(), i) << endl;     // /home/ravi/

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  lexicographical_compare() ->
│      lexicographical_compare(first1, last1, first2, last2);
│      lexicographical_compare(first1, last1, first2, last2, comparator);
│  ✔ Definition : Do ranges ko DICTIONARY order mein compare karta hai.
│                 Pehla alag element decide karta hai; agar ek range
│                 doosri ka shuru wala hissa hai to chhoti range pehle.
│  ✔ Parameters : two full ranges,  comparator → optional
│  ✔ Returns    : true → first range comes BEFORE the second
│  ✔ Complexity : O(min(N, M))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

int main() {

    string a = "apple", b = "apricot", c = "app";

    cout << boolalpha;
    cout << lexicographical_compare(a.begin(), a.end(), b.begin(), b.end())
         << endl;                             // true   ('p' < 'r')
    cout << lexicographical_compare(c.begin(), c.end(), a.begin(), a.end())
         << endl;                             // true   (shorter prefix)

    // version numbers: is 2.4.1 older than 2.10.0?
    vector<int> v1 = {2, 4, 1}, v2 = {2, 10, 0};
    cout << lexicographical_compare(v1.begin(), v1.end(), v2.begin(), v2.end())
         << endl;                             // true

    // case-insensitive dictionary order
    string x = "Zebra", y = "apple";
    cout << lexicographical_compare(x.begin(), x.end(), y.begin(), y.end(),
            [](char p, char q) { return tolower(p) < tolower(q); }) << endl;
    // false  (apple comes first)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  lexicographical_compare_three_way()  (C++20) ->
│      lexicographical_compare_three_way(first1, last1, first2, last2);
│  ✔ Definition : Ek hi call mein batata hai ki first range chhoti hai,
│                 barabar hai, ya badi (spaceship operator <=> jaisa).
│  ✔ Parameters : two full ranges,  optional 3-way comparator
│  ✔ Returns    : ordering result → compare with 0:
│                 < 0 (less),  == 0 (equal),  > 0 (greater)
│  ✔ Complexity : O(min(N, M))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <compare>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3}, b = {1, 2, 4};

    auto r = lexicographical_compare_three_way(a.begin(), a.end(),
                                               b.begin(), b.end());
    if (r < 0)       cout << "a < b" << endl; // a < b
    else if (r == 0) cout << "a == b" << endl;
    else             cout << "a > b" << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  all_of() | any_of() | none_of() ->
│      all_of(first, last, predicate);
│      any_of(first, last, predicate);
│      none_of(first, last, predicate);
│  ✔ Definition : all_of  → SAARE elements condition satisfy karte hain?
│                 any_of  → KAM SE KAM EK element satisfy karta hai?
│                 none_of → KOI BHI element satisfy nahi karta?
│  ✔ Parameters : first, last → range,  predicate → condition
│  ✔ Returns    : true / false
│                 (empty range: all_of → true, any_of → false,
│                  none_of → true)
│  ✔ Complexity : O(N) — stops early as soon as the answer is known
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

int main() {

    vector<int> marks = {72, 85, 40, 91};
    cout << boolalpha;
    cout << all_of(marks.begin(), marks.end(), [](int m) { return m >= 40; })
         << endl;                             // true   (everyone passed)
    cout << any_of(marks.begin(), marks.end(), [](int m) { return m > 90; })
         << endl;                             // true   (someone got 90+)
    cout << none_of(marks.begin(), marks.end(), [](int m) { return m < 0; })
         << endl;                             // true   (no bad data)

    // password rules
    string pass = "Secret2026";
    bool hasDigit = any_of(pass.begin(), pass.end(), ::isdigit);
    bool hasUpper = any_of(pass.begin(), pass.end(), ::isupper);
    bool noSpace  = none_of(pass.begin(), pass.end(), ::isspace);
    cout << (hasDigit && hasUpper && noSpace) << endl;    // true

    return 0;
}

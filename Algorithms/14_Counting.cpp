/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      14. 📈 COUNTING ALGORITHMS                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What do they do?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ count     → how many elements are EQUAL to a value
 *  ✔ count_if  → how many elements MATCH a condition
 *  ✔ distance  → how many steps between two iterators (= size of a range)
 *  ✔ Headers:  count / count_if → <algorithm>,  distance → <iterator>
 *
 *        v = [3][1][3][7][3]
 *
 *        count(v, 3)                → 3
 *        count_if(v, x > 2)         → 4
 *        distance(begin, end)       → 5
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   count()               ─► value kitni baar aayi
 *   count_if()            ─► condition kitne elements satisfy karte hain
 *   distance()            ─► do iterators ke beech kitne elements
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  count() ->  count(first, last, value);
│  ✔ Definition : count() range mein given value kitni baar aayi hai woh
│                 ginta hai. Sorted hona zaroori nahi.
│  ✔ Parameters : first, last → range
│                 value       → value to count
│  ✔ Returns    : number of matches (type: difference_type, like long)
│  ✔ Complexity : O(N)
│  ✔ For sets / maps prefer the member  .count()  — it is O(log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {3, 1, 3, 7, 3};
    cout << count(v.begin(), v.end(), 3) << endl;     // 3

    // how many times was "error" logged?
    vector<string> log = {"ok", "error", "ok", "error", "warn"};
    cout << count(log.begin(), log.end(), "error") << endl;   // 2

    // how many vowels 'a' in a word
    string w = "banana";
    cout << count(w.begin(), w.end(), 'a') << endl;   // 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  count_if() ->  count_if(first, last, predicate);
│  ✔ Definition : count_if() un elements ko ginta hai jo given condition
│                 satisfy karte hain. Value nahi, rule ke basis par count.
│  ✔ Parameters : first, last → range
│                 predicate   → condition (returns bool)
│  ✔ Returns    : number of elements where predicate is true
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

struct Order {
    string city;
    int amount;
};

int main() {

    vector<int> marks = {72, 35, 88, 20, 55};
    cout << count_if(marks.begin(), marks.end(),
                     [](int m) { return m >= 40; }) << endl;   // 3

    // orders above Rs 500 from Pune
    vector<Order> orders = {{"Pune", 800}, {"Delhi", 900}, {"Pune", 300},
                            {"Pune", 650}};
    cout << count_if(orders.begin(), orders.end(), [](const Order& o) {
        return o.city == "Pune" && o.amount > 500;
    }) << endl;                               // 2

    // digits in a string
    string id = "AB12C345";
    cout << count_if(id.begin(), id.end(), ::isdigit) << endl;    // 5

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  distance() ->  distance(first, last);
│  ✔ Definition : distance() first se last tak kitne steps (elements) hain
│                 woh batata hai. Kisi iterator ka INDEX nikalne ke liye
│                 bhi use hota hai:  distance(v.begin(), it).
│  ✔ Parameters : first, last → two iterators of the same container
│  ✔ Returns    : number of steps (can be negative for random access)
│  ✔ Complexity : O(1) random access (vector),  O(N) others (list, set)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};
    cout << distance(v.begin(), v.end()) << endl;     // 5

    auto it = find(v.begin(), v.end(), 40);
    cout << "Index: " << distance(v.begin(), it) << endl;     // Index: 3

    // list has no index → distance is the way
    list<char> q = {'a', 'b', 'c', 'd'};
    auto pos = find(q.begin(), q.end(), 'c');
    cout << distance(q.begin(), pos) << endl; // 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — word frequency report
│  ✔ count for one word, count_if for a rule, map for all words
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<string> words = {"the", "cat", "sat", "on", "the", "mat", "the"};

    cout << "'the': " << count(words.begin(), words.end(), "the") << endl;
    // 'the': 3

    auto shortWords = count_if(words.begin(), words.end(),
                               [](const string& w) { return w.size() <= 2; });
    cout << "Short words: " << shortWords << endl;    // Short words: 1

    return 0;
}

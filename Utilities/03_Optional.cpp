/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          std::optional  (C++17)                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is optional?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A box that holds EITHER a value OR nothing
 *  ✔ Perfect for functions that "may not find" an answer:
 *        old way :  return -1;   return "";   return nullptr;   (confusing)
 *        new way :  return nullopt;   → clearly means "no value"
 *  ✔ No heap memory — the value lives inside the optional
 *  ✔ Header:  #include <optional>
 *
 *        optional<int> a = 42;          optional<int> b = nullopt;
 *        ┌──────────────┐               ┌──────────────┐
 *        │ has value ✔  │               │ has value ✘ │
 *        │      42      │               │   (empty)    │
 *        └──────────────┘               └──────────────┘
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Search results (user found / not found)
 *  ✔ Parsing input ("123" → 123, "abc" → nothing)
 *  ✔ Optional settings (middle name, discount code, nickname)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CHECK
 *   ─────
 *   has_value()           ─► true if a value is inside
 *   if (opt)              ─► same check, shorter
 *
 *   ACCESS
 *   ──────
 *   value()               ─► the value (throws bad_optional_access if empty)
 *   *opt / opt->member    ─► the value (NO check — empty = undefined)
 *   value_or(def)         ─► the value, or def if empty
 *
 *   MODIFY
 *   ──────
 *   = value / = nullopt   ─► put a value / make it empty
 *   reset()               ─► make it empty
 *   emplace(args)         ─► build a new value inside
 *
 *   C++23 (chaining)
 *   ────────────────
 *   and_then(f)           ─► if value → f(value) (f returns optional)
 *   transform(f)          ─► if value → wrap f(value) in optional
 *   or_else(f)            ─► if empty → call f() to get a fallback
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare | has_value() | value_or() ->
│      optional<T> o = value;     optional<T> o = nullopt;
│      o.has_value();             o.value_or(default);
│
│  ✔ Definition : optional batata hai ki value hai ya nahi. has_value() /
│                 if (o) se check karo, value_or() se value lo — khaali ho
│                 to default value mil jaati hai.
│  ✔ Parameters : default → value to use when empty
│  ✔ Returns    : has_value → bool,  value_or → the value or the default
│  ✔ Complexity : O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <optional>
#include <string>
using namespace std;

int main() {

    optional<int> a = 42;
    optional<int> b = nullopt;                // empty

    cout << boolalpha;
    cout << a.has_value() << endl;            // true
    cout << b.has_value() << endl;            // false

    cout << a.value_or(0) << endl;            // 42
    cout << b.value_or(0) << endl;            // 0

    // nickname is optional — show the real name if not set
    optional<string> nickname;
    cout << "Hi " << nickname.value_or("Ravi") << endl;   // Hi Ravi

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Function that may fail — return optional
│  ✔ Return the value when found, nullopt when not
│  ✔ The caller MUST check → no silent -1 / "" bugs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <optional>
#include <string>
#include <vector>
using namespace std;

struct User {
    int id;
    string name;
};

optional<User> findUser(const vector<User>& db, int id) {
    for (const auto& u : db)
        if (u.id == id) return u;             // found
    return nullopt;                           // not found
}

optional<int> toNumber(const string& s) {
    try {
        size_t used;
        int n = stoi(s, &used);
        if (used == s.size()) return n;
    } catch (...) {}
    return nullopt;
}

int main() {

    vector<User> db = {{1, "Amit"}, {2, "Neha"}};

    if (auto u = findUser(db, 2)) cout << u->name << endl;    // Neha
    if (!findUser(db, 9)) cout << "No user 9" << endl;        // No user 9

    cout << toNumber("123").value_or(-1) << endl;     // 123
    cout << toNumber("12ab").value_or(-1) << endl;    // -1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  value() | * | -> ->  o.value();     *o;     o->member;
│  ✔ Definition : Teeno se andar ki value milti hai.
│                 value() → khaali ho to exception (safe)
│                 * aur → → koi check nahi (fast, but empty = bug)
│  ✔ Returns    : reference to the stored value
│  ✔ Complexity : O(1)
│  ⚠ Use * / -> only after checking  if (o)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <optional>
#include <string>
using namespace std;

int main() {

    optional<string> city = "Pune";
    cout << city.value() << endl;             // Pune
    cout << *city << endl;                    // Pune
    cout << city->size() << endl;             // 4

    optional<string> none;
    try {
        cout << none.value() << endl;
    } catch (const bad_optional_access&) {
        cout << "no value!" << endl;          // no value!
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  reset() | emplace() | assign ->
│      o.reset();     o = nullopt;     o = value;     o.emplace(args);
│  ✔ Definition : reset() / = nullopt → optional ko khaali karo.
│                 = value → nayi value rakho. emplace() → value ko seedha
│                 andar construct karo.
│  ✔ Complexity : O(1) (plus the value's own constructor)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <optional>
#include <string>
using namespace std;

int main() {

    // discount code at checkout
    optional<string> coupon;
    coupon = "SAVE10";
    cout << *coupon << endl;                  // SAVE10

    coupon.reset();                           // user removed it
    cout << boolalpha << coupon.has_value() << endl;  // false

    coupon.emplace(5, 'X');                   // string(5, 'X')
    cout << *coupon << endl;                  // XXXXX

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  and_then() | transform() | or_else()  (C++23) ->
│      o.and_then(f);     o.transform(f);     o.or_else(f);
│  ✔ Definition : Kai steps ko chain karna bina har baar if lagaye.
│                 Koi step khaali hua to aage ke steps skip ho jaate hain.
│                 transform → f normal value deta hai
│                 and_then  → f khud optional deta hai
│                 or_else   → khaali ho to fallback deta hai
│  ✔ Returns    : a new optional
│  ✔ Complexity : O(1) + the functions you pass
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <optional>
#include <string>
using namespace std;

optional<int> parseAge(const string& s) {
    if (s.empty() || s.find_first_not_of("0123456789") != string::npos)
        return nullopt;
    return stoi(s);
}

optional<int> checkAdult(int age) {
    if (age >= 18) return age;
    return nullopt;
}

int main() {

    auto ticket = [](const string& input) {
        return parseAge(input)
            .and_then(checkAdult)
            .transform([](int a) { return "Ticket for age " + to_string(a); })
            .value_or("Not allowed");
    };

    cout << ticket("25") << endl;             // Ticket for age 25
    cout << ticket("15") << endl;             // Not allowed
    cout << ticket("abc") << endl;            // Not allowed

    return 0;
}

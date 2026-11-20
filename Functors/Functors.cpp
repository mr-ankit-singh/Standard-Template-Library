/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    FUNCTORS  (Function Objects) IN C++                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a functor?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Functor = Function + Object
 *  ✔ A class / struct that overloads  operator()
 *  ✔ So its OBJECT can be called like a FUNCTION:  obj(args)
 *  ✔ More powerful than a normal function — it can STORE STATE
 *    (member variables that remember things between calls)
 *  ✔ Used everywhere in STL: sort, transform, for_each, set/map order,
 *    priority_queue comparators
 *
 *        Normal function  →  greet("Ankit");       // just a call, no memory
 *
 *        Functor          →  Greeter g;
 *                            g("Ankit");           // called like a function
 *                            g.count;              // and it remembers state!
 *
 *  Header:  no header needed for your own functors
 *           #include <functional>  for STL functors (less, plus ...)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KINDS OF FUNCTORS
 *   ─────────────────
 *   Basic Functor         ─► operator() overload
 *   Functor with State    ─► member variables
 *   Functor with Params   ─► constructor se config
 *   Predicate Functor     ─► bool return karne wale
 *   Template Functor      ─► har type ke saath kaam kare
 *
 *   BUILT-IN STL FUNCTORS  (<functional>)
 *   ─────────────────────────────────────
 *   Arithmetic            ─► plus, minus, multiplies, divides, modulus,
 *                            negate
 *   Comparison            ─► equal_to, not_equal_to, less, greater,
 *                            less_equal, greater_equal
 *   Logical               ─► logical_and, logical_or, logical_not
 *   Bitwise               ─► bit_and, bit_or, bit_xor, bit_not
 *
 *   HELPERS  (<functional>)
 *   ───────────────────────
 *   std::function<R(A)>   ─► holds ANY callable (function, functor,
 *                            lambda) of that signature
 *   std::not_fn(f)        ─► returns the opposite (NOT) of a predicate
 *   std::bind_front(f, a) ─► fixes the first arguments of f (C++20)
 *   less<> / greater<>    ─► "transparent" versions, work with any type
 *
 *   USE IN STL ALGORITHMS
 *   ─────────────────────
 *   sort()                ─► custom order se sort
 *   for_each()            ─► har element pe action
 *   transform()           ─► har element ko convert
 *   count_if()            ─► condition se count
 *   find_if()             ─► pehla match dhundo
 *   remove_if()           ─► condition se hatao
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  FUNCTION  vs  FUNCTOR  vs  LAMBDA                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT                 FUNCTION       FUNCTOR          LAMBDA
 *   ────────────────────  ─────────────  ───────────────  ─────────────────
 *   Keeps state           NO (static)    YES (members)    YES (capture)
 *   Configurable          NO             YES (ctor)       YES (capture)
 *   Reusable by name      YES            YES              if stored in auto
 *   Syntax                simple         more code        shortest
 *   Inlined by compiler   sometimes      YES              YES
 *
 *  ✔ One-time small logic → lambda
 *  ✔ Reused, stateful, or needs many operator() versions → functor
 *  ✔ A lambda IS a functor — the compiler makes a hidden class for it
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Basic functor — operator() ->  struct Name { R operator()(params) { ... } };
│                                 Name obj;   obj(args);
│  ✔ Any struct with operator() can be "called"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

struct Greet {
    void operator()(const string& name) const {
        cout << "Hello, " << name << "!" << endl;
    }
};

struct Square {
    int operator()(int x) const { return x * x; }
};

int main() {

    Greet greet;
    greet("Ankit");                           // Hello, Ankit!
    greet("Priya");                           // Hello, Priya!

    Square sq;
    cout << sq(5) << endl;                    // 25
    cout << sq(9) << endl;                    // 81

    cout << Square()(7) << endl;              // 49   (temporary object)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Functor with state
│  ✔ Member variables remember values between calls
│  ✔ The biggest advantage over a normal function
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

struct Logger {                               // counts log lines
    int count = 0;
    void operator()(const string& msg) {
        count++;
        cout << "[" << count << "] " << msg << endl;
    }
};

struct RunningSum {
    int total = 0;
    int operator()(int n) { return total += n; }
};

int main() {

    Logger log;
    log("Server started");                    // [1] Server started
    log("User logged in");                    // [2] User logged in
    log("Data fetched");                      // [3] Data fetched
    cout << "Total logs: " << log.count << endl;      // Total logs: 3

    // wallet balance after each transaction
    RunningSum wallet;
    cout << wallet(500) << " ";               // 500
    cout << wallet(-120) << " ";              // 380
    cout << wallet(250) << endl;              // 630

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Functor with parameters (configured by constructor)
│  ✔ Set it up ONCE with the constructor, use it MANY times
│  ✔ Different objects = different settings
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Discount {
    double percent;
    Discount(double p) : percent(p) {}
    double operator()(double price) const {
        return price - price * percent / 100;
    }
};

struct IsAbove {
    int limit;
    IsAbove(int l) : limit(l) {}
    bool operator()(int x) const { return x > limit; }
};

int main() {

    Discount festival(20), member(10);
    cout << festival(1000) << endl;           // 800
    cout << member(1000) << endl;             // 900

    IsAbove speeding(80);                     // speed limit 80
    cout << speeding(95) << endl;             // 1
    cout << speeding(60) << endl;             // 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Built-in arithmetic functors ->
│      plus<int>()(a, b);     multiplies<int>()(a, b);  ...
│  ✔ plus, minus, multiplies, divides, modulus, negate
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <functional>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    cout << plus<int>()(10, 5) << endl;       // 15
    cout << minus<int>()(10, 5) << endl;      // 5
    cout << multiplies<int>()(10, 5) << endl; // 50
    cout << divides<int>()(10, 5) << endl;    // 2
    cout << modulus<int>()(10, 3) << endl;    // 1
    cout << negate<int>()(10) << endl;        // -10

    // product of all numbers with accumulate
    vector<int> v = {1, 2, 3, 4, 5};
    cout << accumulate(v.begin(), v.end(), 1, multiplies<int>()) << endl;  // 120

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Built-in comparison functors ->
│      less<int>()(a, b);     greater<int>()(a, b);  ...
│  ✔ equal_to, not_equal_to, less, greater, less_equal, greater_equal
│  ✔ Most common use: change sort order or container order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <functional>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

int main() {

    cout << less<int>()(3, 5) << endl;        // 1
    cout << greater<int>()(3, 5) << endl;     // 0
    cout << equal_to<int>()(5, 5) << endl;    // 1

    vector<int> v = {30, 10, 50, 20};
    sort(v.begin(), v.end(), greater<int>()); // descending
    for (int x : v) cout << x << " ";         // 50 30 20 10
    cout << endl;

    set<int, greater<int>> s = {3, 1, 2};     // set in descending order
    for (int x : s) cout << x << " ";         // 3 2 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Built-in logical and bitwise functors
│  ✔ logical_and, logical_or, logical_not
│  ✔ bit_and, bit_or, bit_xor, bit_not
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <functional>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    cout << logical_and<bool>()(true, false) << endl;     // 0
    cout << logical_or<bool>()(true, false) << endl;      // 1
    cout << logical_not<bool>()(true) << endl;            // 0

    cout << bit_and<int>()(6, 3) << endl;     // 2   (110 & 011)
    cout << bit_or<int>()(6, 3) << endl;      // 7
    cout << bit_xor<int>()(6, 3) << endl;     // 5

    // combine permission flags: read=1, write=2, exec=4
    vector<int> flags = {1, 4};
    cout << accumulate(flags.begin(), flags.end(), 0, bit_or<int>()) << endl;  // 5

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Functor in sort()
│  ✔ Comparator returns true if a should come BEFORE b
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Employee {
    string name;
    int salary;
};

struct BySalaryDesc {
    bool operator()(const Employee& a, const Employee& b) const {
        return a.salary > b.salary;
    }
};

int main() {

    vector<Employee> team = {{"Ravi", 50000}, {"Neha", 72000}, {"Amit", 61000}};

    sort(team.begin(), team.end(), BySalaryDesc());
    for (const auto& e : team) cout << e.name << " ";     // Neha Amit Ravi

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Functor in for_each()
│  ✔ for_each RETURNS the functor → you can read its state after
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Stats {
    int count = 0, sum = 0;
    void operator()(int x) { count++; sum += x; }
};

int main() {

    vector<int> marks = {70, 85, 90, 65};

    Stats st = for_each(marks.begin(), marks.end(), Stats());
    cout << st.count << " " << st.sum << endl;        // 4 310
    cout << "Average: " << st.sum / st.count << endl; // Average: 77

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Functor in transform()
│  ✔ Applies the functor to each element and stores the result
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct AddGST {
    double rate;
    AddGST(double r) : rate(r) {}
    double operator()(double p) const { return p + p * rate / 100; }
};

int main() {

    vector<double> prices = {100, 250, 80};
    vector<double> final(prices.size());

    transform(prices.begin(), prices.end(), final.begin(), AddGST(18));
    for (double p : final) cout << p << " ";  // 118 295 94.4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Predicate functors — count_if, find_if, remove_if
│  ✔ Predicate = a functor that returns bool
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct IsEven {
    bool operator()(int x) const { return x % 2 == 0; }
};

struct InRange {
    int lo, hi;
    InRange(int l, int h) : lo(l), hi(h) {}
    bool operator()(int x) const { return x >= lo && x <= hi; }
};

int main() {

    vector<int> v = {5, 12, 7, 20, 33, 18};

    cout << count_if(v.begin(), v.end(), IsEven()) << endl;           // 3
    cout << *find_if(v.begin(), v.end(), InRange(15, 25)) << endl;    // 20

    v.erase(remove_if(v.begin(), v.end(), IsEven()), v.end());
    for (int x : v) cout << x << " ";         // 5 7 33

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Template functor
│  ✔ One functor that works for int, double, string ...
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

template <typename T>
struct Max {
    T operator()(const T& a, const T& b) const { return a > b ? a : b; }
};

struct Printer {                              // templated operator()
    template <typename T>
    void operator()(const T& x) const { cout << "<" << x << "> "; }
};

int main() {

    cout << Max<int>()(3, 9) << endl;         // 9
    cout << Max<double>()(2.5, 1.5) << endl;  // 2.5
    cout << Max<string>()("apple", "mango") << endl;  // mango

    Printer p;
    p(42); p(3.14); p("hi");                  // <42> <3.14> <hi>

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  std::function ->  function<ReturnType(Args)> f = anyCallable;
│  ✔ Can hold a normal function, a functor, or a lambda
│  ✔ Great for callbacks and "menu of actions"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <functional>
#include <map>
#include <string>
using namespace std;

int add(int a, int b) { return a + b; }

struct Mul {
    int operator()(int a, int b) const { return a * b; }
};

int main() {

    // calculator: operator symbol → action
    map<char, function<int(int, int)>> calc;
    calc['+'] = add;                                  // function
    calc['*'] = Mul();                                // functor
    calc['-'] = [](int a, int b) { return a - b; };   // lambda

    cout << calc['+'](8, 2) << endl;          // 10
    cout << calc['*'](8, 2) << endl;          // 16
    cout << calc['-'](8, 2) << endl;          // 6

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  std::not_fn() | std::bind_front() ->
│      not_fn(pred);              // opposite of pred
│      bind_front(f, a);          // f with first argument fixed
│  ✔ Build new functors from old ones, without writing a struct
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <functional>
#include <vector>
#include <algorithm>
using namespace std;

bool isEven(int x) { return x % 2 == 0; }
int power(int base, int exp) {
    int r = 1;
    while (exp--) r *= base;
    return r;
}

int main() {

    vector<int> v = {1, 2, 3, 4, 5};
    cout << count_if(v.begin(), v.end(), not_fn(isEven)) << endl;     // 3  (odd)

    auto powerOf2 = bind_front(power, 2);     // power(2, exp)
    cout << powerOf2(10) << endl;             // 1024

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Functor returning a functor (composition)
│  ✔ Combine two functors into one: compose(f, g)(x) = f(g(x))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

template <typename F, typename G>
struct Compose {
    F f;
    G g;
    int operator()(int x) const { return f(g(x)); }
};

struct Double { int operator()(int x) const { return x * 2; } };
struct AddTen { int operator()(int x) const { return x + 10; } };

int main() {

    Compose<Double, AddTen> doubleAfterAdd{Double(), AddTen()};
    cout << doubleAfterAdd(5) << endl;        // 30   ((5 + 10) * 2)

    Compose<AddTen, Double> addAfterDouble{AddTen(), Double()};
    cout << addAfterDouble(5) << endl;        // 20   (5 * 2 + 10)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — functor as comparator in a container
│  ✔ Functors decide the order inside set / map / priority_queue
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <queue>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

struct CaseInsensitive {                      // "apple" == "APPLE"
    bool operator()(const string& a, const string& b) const {
        for (size_t i = 0; i < a.size() && i < b.size(); i++) {
            char x = tolower(a[i]), y = tolower(b[i]);
            if (x != y) return x < y;
        }
        return a.size() < b.size();
    }
};

struct ShortestJobFirst {                     // smallest time on top
    bool operator()(int a, int b) const { return a > b; }
};

int main() {

    set<string, CaseInsensitive> tags = {"cpp", "CPP", "Stl", "algo"};
    for (const string& t : tags) cout << t << " ";    // algo cpp Stl
    cout << endl;

    priority_queue<int, vector<int>, ShortestJobFirst> jobs;
    for (int t : {30, 5, 12}) jobs.push(t);
    cout << jobs.top() << endl;               // 5

    return 0;
}

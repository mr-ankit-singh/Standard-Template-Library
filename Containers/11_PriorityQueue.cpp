/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             std::priority_queue  (Heap — Container Adaptor)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is priority_queue?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A queue where the MOST IMPORTANT element always comes out first
 *    (not the one that came first)
 *  ✔ Default: the BIGGEST value is on top → "max-heap"
 *  ✔ With greater<T>: the SMALLEST value is on top → "min-heap"
 *  ✔ Inside it is a HEAP stored in a vector
 *  ✔ NO iterators, only top() is visible
 *
 *        push 30, 10, 50, 20           (max-heap)
 *
 *                    50   ◄── top()
 *                   /  \
 *                 30    10
 *                /
 *              20
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <queue>
 *        priority_queue<int> pq;                                // max-heap
 *        priority_queue<int, vector<int>, greater<int>> pq;     // min-heap
 *        priority_queue<T, vector<T>, Compare> pq;              // custom
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Hospital emergency room (most serious patient first)
 *  ✔ OS process scheduling by priority
 *  ✔ Top-K results (top 3 scores, top 10 products)
 *  ✔ Dijkstra shortest path (Google Maps style routing)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   push(value)           ─► Adds an element to the priority queue.
 *   pop()                 ─► Removes the top element (highest priority).
 *   top()                 ─► Returns a reference to the top element.
 *   empty()               ─► Returns true if the priority queue is empty.
 *   size()                ─► Returns the number of elements.
 *   swap(other)           ─► Exchanges the contents with another priority
 *                            queue.
 *   emplace(value)        ─► Constructs an element in place.
 *   push_range(range)     ─► Adds a range of elements to the priority queue.
 *
 *  ✔ Heap types:
 *        Max-Heap (default) → largest element at top  → less<T>
 *        Min-Heap           → smallest element at top → greater<T>
 *  ⚠ pop() does NOT return the value → read top() first
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  CUSTOM COMPARATOR — the confusing part                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Comparator comp(a, b) returns true when a has LOWER priority than b
 *    (a goes BELOW b)
 *
 *   COMPARATOR          RETURNS        TOP OF HEAP
 *   ──────────────────  ─────────────  ───────────────────
 *   less<T>  (default)  a < b          the BIGGEST
 *   greater<T>          a > b          the SMALLEST
 *
 *  ⚠ It feels "reversed" compared to sort():
 *    sort with greater → descending,  heap with greater → smallest on top
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Max-heap (default) ->  priority_queue<int> pq;
│  ✔ The biggest element is always on top
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {

    priority_queue<int> pq1;
    pq1.push(30); pq1.push(10); pq1.push(50); pq1.push(20);
    cout << pq1.top() << endl;                // 50

    vector<int> vec = {30, 10, 50, 20};
    priority_queue<int> pq2(vec.begin(), vec.end());  // from a vector
    cout << pq2.top() << endl;                // 50

    // print → comes out in DESCENDING order
    while (!pq1.empty()) {
        cout << pq1.top() << " ";             // 50 30 20 10
        pq1.pop();
    }

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Min-heap (greater<T>) ->  priority_queue<int, vector<int>, greater<int>> pq;
│  ✔ The smallest element is always on top
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    priority_queue<int, vector<int>, greater<int>> pq;
    pq.push(30); pq.push(10); pq.push(50); pq.push(20);
    cout << pq.top() << endl;                 // 10

    // print → comes out in ASCENDING order
    while (!pq.empty()) {
        cout << pq.top() << " ";              // 10 20 30 50
        pq.pop();
    }

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  top() ->  pq.top();
│  ✔ Max-heap → biggest,  min-heap → smallest
│  ✔ Read-only (you can NOT change the top directly)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    priority_queue<int> pq;
    pq.push(10);
    pq.push(20);
    cout << pq.top() << endl;                 // 20

    // pq.top() = 5;   ❌ error: top() is const

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() | size() ->  pq.empty();     pq.size();
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    priority_queue<int> pq;
    cout << pq.empty() << endl;               // 1

    pq.push(10);
    pq.push(20);
    cout << pq.empty() << endl;               // 0
    cout << pq.size() << endl;                // 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push() ->  pq.push(value);
│  ✔ Adds value — the heap puts it in the right place,  O(log n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    priority_queue<int> pq;
    pq.push(10);
    cout << pq.top() << endl;                 // 10
    pq.push(50);
    cout << pq.top() << endl;                 // 50   (new max)
    pq.push(30);
    cout << pq.top() << endl;                 // 50   (still max)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop() ->  pq.pop();
│  ✔ Removes the top; the next best becomes top,  O(log n)
│  ⚠ Returns nothing → read top() first
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    priority_queue<int> pq;
    pq.push(10);
    pq.push(20);
    pq.push(15);

    int best = pq.top();
    pq.pop();
    cout << best << endl;                     // 20
    cout << pq.top() << endl;                 // 15

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace() ->  pq.emplace(args...);
│  ✔ Builds the element in place (no temporary object)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
#include <utility>
using namespace std;

int main() {

    priority_queue<string> pq;
    pq.emplace("Hello");
    pq.emplace("World");
    cout << pq.top() << endl;                 // World   ('W' > 'H')

    priority_queue<pair<int, string>> jobs;   // (priority, name)
    jobs.emplace(2, "backup");
    jobs.emplace(5, "security patch");
    cout << jobs.top().second << endl;        // security patch

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_range()  (C++23) ->  pq.push_range(container);
│  ✔ Adds all elements of a range
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {

    priority_queue<int> pq;
    vector<int> vec = {10, 30, 20};
    pq.push_range(vec);

    cout << pq.top() << endl;                 // 30
    cout << pq.size() << endl;                // 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() ->  pq1.swap(pq2);
│  ✔ Exchanges the contents of two priority queues (same type)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    priority_queue<int> pq1, pq2;
    pq1.push(10);
    pq2.push(20);

    pq1.swap(pq2);
    cout << pq1.top() << endl;                // 20
    cout << pq2.top() << endl;                // 10

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  priority_queue with pairs
│  ✔ Pairs compare by .first, and if equal, by .second
│  ✔ Max-heap → biggest first;  min-heap → greater<pair<...>>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <utility>
#include <functional>
using namespace std;

int main() {

    priority_queue<pair<int, int>> mx;
    mx.push({1, 50});
    mx.push({3, 20});
    mx.push({3, 40});                         // same first → second decides
    mx.push({2, 10});
    cout << mx.top().first << ", " << mx.top().second << endl;    // 3, 40

    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>> mn;
    mn.push({3, 50});
    mn.push({1, 20});
    mn.push({2, 10});
    cout << mn.top().first << ", " << mn.top().second << endl;    // 1, 20

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Custom comparator — struct ->  priority_queue<T, vector<T>, MyComp> pq;
│  ✔ operator()(a, b) returns true → a goes BELOW b
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <utility>
using namespace std;

struct MinComp {
    bool operator()(int a, int b) const { return a > b; }   // small on top
};

struct BySecond {                             // smallest .second on top
    bool operator()(pair<int, int> a, pair<int, int> b) const {
        return a.second > b.second;
    }
};

int main() {

    priority_queue<int, vector<int>, MinComp> pq;
    pq.push(30); pq.push(10); pq.push(50);
    cout << pq.top() << endl;                 // 10

    priority_queue<pair<int, int>, vector<pair<int, int>>, BySecond> pp;
    pp.push({1, 50});
    pp.push({2, 10});
    pp.push({3, 30});
    cout << pp.top().first << ", " << pp.top().second << endl;    // 2, 10

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Custom comparator — lambda (with objects) ->
│      auto cmp = [](const T& a, const T& b) { return ...; };
│      priority_queue<T, vector<T>, decltype(cmp)> pq(cmp);
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

struct Patient {
    string name;
    int severity;                             // 1 (low) … 10 (critical)
};

int main() {

    // hospital emergency room: most serious patient first
    auto cmp = [](const Patient& a, const Patient& b) {
        return a.severity < b.severity;
    };
    priority_queue<Patient, vector<Patient>, decltype(cmp)> er(cmp);

    er.push({"Ravi", 3});
    er.push({"Sneha", 9});
    er.push({"Arjun", 6});

    while (!er.empty()) {
        cout << er.top().name << " ";         // Sneha Arjun Ravi
        er.pop();
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — top K scores
│  ✔ Keep a MIN-heap of size K: if a new score beats the smallest of
│    the top K, replace it.  O(n log K) — great for huge data
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    vector<int> scores {45, 92, 67, 88, 73, 99, 51};
    int K = 3;

    priority_queue<int, vector<int>, greater<int>> top;
    for (int s : scores) {
        top.push(s);
        if ((int)top.size() > K) top.pop();   // drop the smallest
    }

    while (!top.empty()) {
        cout << top.top() << " ";             // 88 92 99
        top.pop();
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — Dijkstra shortest path (city map)
│  ✔ Always expand the city with the SMALLEST distance so far
│  ✔ Min-heap of (distance, city)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <utility>
#include <functional>
#include <climits>
using namespace std;

int main() {

    // roads: city → list of (neighbour, km)
    vector<vector<pair<int, int>>> road(4);
    road[0] = {{1, 4}, {2, 1}};               // 0 → 1 (4km), 0 → 2 (1km)
    road[2] = {{1, 2}, {3, 7}};
    road[1] = {{3, 1}};

    vector<int> dist(4, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;
    dist[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;            // old entry, skip
        for (auto [v, w] : road[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    for (int x : dist) cout << x << " ";      // 0 3 1 4

    return 0;
}

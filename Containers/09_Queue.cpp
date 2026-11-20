/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  std::queue  (FIFO — Container Adaptor)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::queue?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ FIFO = First In, First Out  (like a line at a ticket counter)
 *  ✔ Add at the BACK, remove from the FRONT
 *  ✔ A CONTAINER ADAPTOR — uses deque inside by default (list also OK)
 *  ✔ NO iterators, NO index, NO range-for loop
 *
 *        push(10) → push(20) → push(30)
 *
 *        front()                     back()
 *          ▼                           ▼
 *        ┌─────┬─────┬─────┐
 *   ◄──  │ 10  │ 20  │ 30  │  ◄──  push() adds here
 *  pop() └─────┴─────┴─────┘
 *  removes here
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <queue>
 *        queue<type> name;
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Printer jobs, customer support tickets, order processing
 *  ✔ Task scheduling, message queues
 *  ✔ BFS (breadth-first search) in graphs / shortest path in grids
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   push()                ─► Adds an element to the end of the queue.
 *   push_range()          ─► Adds a range of elements to the end of the queue.
 *   pop()                 ─► Removes the front element from the queue.
 *   front()               ─► Returns a reference to the front element in the
 *                            queue.
 *   back()                ─► Returns a reference to the last element in the
 *                            queue.
 *   empty()               ─► Returns true if the queue is empty, false
 *                            otherwise.
 *   size()                ─► Returns the number of elements in the queue.
 *   swap()                ─► Exchanges the contents of the queue with another
 *                            queue of the same type.
 *   emplace()             ─► Constructs an element in place at the end of the
 *                            queue.
 *
 *  ✔ All are O(1)  (push_range is O(n))
 *  ⚠ pop() does NOT return the value → read front() first
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & print a queue
│  ✔ No iterator → look at front(), then pop(), repeat
│  ⚠ Printing empties it → print a COPY
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <deque>
#include <list>
using namespace std;

int main() {

    queue<int> q1;                            // empty, uses deque
    q1.push(10); q1.push(20); q1.push(30);

    deque<int> d {1, 2, 3};
    queue<int> q2(d);                         // from a deque

    queue<int, list<int>> q3;                 // uses list inside
    q3.push(7);

    queue<int> temp = q1;                     // copy to print
    while (!temp.empty()) {
        cout << temp.front() << " ";          // 10 20 30
        temp.pop();
    }
    cout << endl;

    cout << q2.front() << " " << q2.back() << endl;   // 1 3
    cout << q3.front() << endl;               // 7

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  front() ->  q.front();
│  ✔ The FIRST element — the one that will leave next
│  ✔ Only looks, does not remove. Can also change it.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {

    queue<int> q;
    q.push(10);
    q.push(20);
    cout << q.front() << endl;                // 10

    q.front() = 15;
    cout << q.front() << endl;                // 15

    // support desk: who is served next?
    queue<string> tickets;
    tickets.push("Ticket #1 - Login issue");
    tickets.push("Ticket #2 - Payment failed");
    cout << "Now serving: " << tickets.front() << endl;
    // Now serving: Ticket #1 - Login issue

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  back() ->  q.back();
│  ✔ The LAST element — the one added most recently
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {

    queue<int> q;
    q.push(10);
    q.push(20);
    cout << q.back() << endl;                 // 20

    // last person who joined the line
    queue<string> line;
    line.push("Aman"); line.push("Bela"); line.push("Chirag");
    cout << "Last in line: " << line.back() << endl;  // Last in line: Chirag

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() ->  q.empty();
│  ✔ 1 if no elements, else 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    queue<int> q;
    cout << q.empty() << endl;                // 1

    q.push(10);
    cout << q.empty() << endl;                // 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  size() ->  q.size();
│  ✔ How many elements are waiting
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    queue<int> printer;
    printer.push(101); printer.push(102); printer.push(103);

    cout << printer.size() << endl;           // 3
    cout << "Jobs waiting: " << printer.size() << endl;   // Jobs waiting: 3

    printer.pop();
    cout << printer.size() << endl;           // 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push() ->  q.push(value);
│  ✔ Adds value at the BACK of the line
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    queue<int> q;
    q.push(10);
    q.push(20);
    q.push(30);

    cout << q.front() << endl;                // 10   (first one stays front)
    cout << q.back() << endl;                 // 30   (newest at back)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace() ->  q.emplace(args...);
│  ✔ Like push(), but builds the object directly at the back
│  ✔ Pass constructor arguments, no temporary object
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Order {
    int id;
    string dish;
    Order(int i, string d) : id(i), dish(d) {}
};

int main() {

    queue<string> q;
    q.emplace("Hello");
    q.emplace("World");
    cout << q.front() << endl;                // Hello

    // restaurant kitchen: orders cooked in arrival order
    queue<Order> kitchen;
    kitchen.emplace(1, "Paneer Tikka");
    kitchen.emplace(2, "Dal Makhani");
    cout << "Cook #" << kitchen.front().id << ": "
         << kitchen.front().dish << endl;     // Cook #1: Paneer Tikka

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_range()  (C++23) ->  q.push_range(container);
│  ✔ Adds ALL elements of a range at the back, in order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {

    queue<int> q;
    q.push(10);

    vector<int> vec = {30, 40, 50};
    q.push_range(vec);

    cout << q.front() << endl;                // 10
    cout << q.back() << endl;                 // 50
    cout << q.size() << endl;                 // 4

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop() ->  q.pop();
│  ✔ Removes the FRONT element
│  ⚠ Returns nothing — read front() first
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {

    queue<int> q;
    q.push(10);
    q.push(20);
    q.pop();                                  // removes 10
    cout << q.front() << endl;                // 20

    // printer: print jobs one by one
    queue<string> jobs;
    jobs.push("resume.pdf");
    jobs.push("photo.jpg");
    jobs.push("notes.docx");
    while (!jobs.empty()) {
        cout << "Printing " << jobs.front() << endl;
        jobs.pop();
    }
    // Printing resume.pdf
    // Printing photo.jpg
    // Printing notes.docx

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() ->  q1.swap(q2);    or    swap(q1, q2);
│  ✔ Exchanges the contents of two queues
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    queue<int> q1, q2;
    q1.push(10);
    q2.push(20); q2.push(30);

    q1.swap(q2);
    cout << q1.front() << " " << q1.size() << endl;   // 20 2
    cout << q2.front() << " " << q2.size() << endl;   // 10 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — round-robin task scheduler
│  ✔ CPU gives each task a small time slice (here 2 units)
│  ✔ Unfinished task goes to the BACK of the queue again
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
#include <utility>
using namespace std;

int main() {

    queue<pair<string, int>> tasks;           // (name, time left)
    tasks.push({"A", 3});
    tasks.push({"B", 1});
    tasks.push({"C", 4});

    const int slice = 2;
    while (!tasks.empty()) {
        auto [name, left] = tasks.front();
        tasks.pop();
        int run = min(left, slice);
        cout << name << run << " ";           // A2 B1 C2 A1 C2
        if (left - run > 0) tasks.push({name, left - run});
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — BFS: shortest path in a grid (maze)
│  ✔ BFS explores level by level using a queue
│  ✔ First time we reach the goal = shortest number of steps
│  ✔ Used in maps, games (enemy path), network routing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<string> maze = {
        "S.#.",
        "..#.",
        "...E"
    };
    int R = maze.size(), C = maze[0].size();
    vector<vector<int>> dist(R, vector<int>(C, -1));

    queue<pair<int, int>> q;
    q.push({0, 0});
    dist[0][0] = 0;
    int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        if (maze[r][c] == 'E') {
            cout << "Shortest steps: " << dist[r][c] << endl;  // Shortest steps: 5
            break;
        }
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
                maze[nr][nc] != '#' && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }

    return 0;
}

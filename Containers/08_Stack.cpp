/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  std::stack  (LIFO — Container Adaptor)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::stack?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ LIFO = Last In, First Out  (like a pile of plates)
 *  ✔ You can only work at the TOP — add on top, remove from top
 *  ✔ It is a CONTAINER ADAPTOR: it sits on top of another container
 *    (deque by default; vector or list also allowed)
 *  ✔ NO iterators, NO index, NO range-for loop
 *  ✔ No sort(), insert(), find() — only top / push / pop
 *
 *        push(10) → push(20) → push(30)
 *
 *            │ 30 │  ◄── top()   (push and pop happen here)
 *            │ 20 │
 *            │ 10 │
 *            └────┘
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <stack>
 *        stack<type> name;                       // uses deque
 *        stack<type, vector<type>> name;         // uses vector
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Undo / Redo in editors        ✔ Browser BACK button
 *  ✔ Checking brackets ( { [ ] } ) ✔ Function call stack
 *  ✔ Reversing things              ✔ Expression evaluation
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ELEMENT ACCESS
 *   ──────────────
 *   top()                 ─► Returns top element (last pushed)
 *
 *   CAPACITY
 *   ────────
 *   empty()               ─► Check whether stack is empty
 *   size()                ─► Number of elements in stack
 *
 *   MODIFIERS
 *   ─────────
 *   push()                ─► Insert element at top
 *   emplace()             ─► Construct and insert at top
 *   pop()                 ─► Remove top element
 *   swap()                ─► Swap two stacks
 *   push_range()          ─► Insert a range of elements at top (C++23)
 *
 *  ✔ All of these are O(1)  (push_range is O(n))
 *  ⚠ pop() does NOT return the value → read top() first
 *  ⚠ top() / pop() on an EMPTY stack → undefined behaviour (crash)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & initialize
│  ✔ No initializer list directly:  stack<int> st {1,2,3};  ❌
│  ✔ Build from a container instead (its BACK becomes the top)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <deque>
#include <vector>
#include <list>
using namespace std;

int main() {

    stack<int> st1;                           // empty
    st1.push(10);
    st1.push(20);
    st1.push(30);

    deque<int> dq {1, 2, 3, 4, 5};
    stack<int> st2(dq);                       // top = 5 (last of deque)

    stack<int> st3(st1);                      // copy

    stack<int, vector<int>> st4;              // uses vector inside
    st4.push(7);

    stack<int, list<int>> st5(list<int>{8, 9});   // uses list inside

    cout << st1.top() << endl;                // 30
    cout << st2.top() << endl;                // 5
    cout << st3.top() << endl;                // 30
    cout << st4.top() << endl;                // 7
    cout << st5.top() << endl;                // 9

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Print / traverse a stack
│  ✔ No iterator → look at top(), then pop(), repeat
│  ⚠ This EMPTIES the stack → print a COPY if you need it later
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
using namespace std;

int main() {

    stack<int> st;
    st.push(10); st.push(20); st.push(30); st.push(40);

    stack<int> temp = st;                     // copy
    while (!temp.empty()) {
        cout << temp.top() << " ";            // 40 30 20 10
        temp.pop();
    }
    cout << endl;

    cout << st.size() << endl;                // 4   (original safe)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  top() ->  st.top();
│  ✔ The element on top (the LAST one pushed)
│  ✔ Only LOOKS — does not remove. Can also change it.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
using namespace std;

int main() {

    stack<int> st;
    st.push(10);
    st.push(20);
    st.push(30);

    cout << st.top() << endl;                 // 30

    st.top() = 99;
    cout << st.top() << endl;                 // 99

    st.pop();
    cout << st.top() << endl;                 // 20

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() ->  st.empty();
│  ✔ 1 if empty, else 0
│  ✔ Always check before top() / pop()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
using namespace std;

int main() {

    stack<int> st;
    cout << st.empty() << endl;               // 1

    st.push(5);
    cout << st.empty() << endl;               // 0

    // safe pop
    st.pop();
    if (!st.empty()) st.pop();
    else cout << "nothing to pop" << endl;    // nothing to pop

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  size() ->  st.size();
│  ✔ How many elements are in the stack
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {

    stack<int> st;
    cout << st.size() << endl;                // 0

    st.push(10); st.push(20); st.push(30);
    cout << st.size() << endl;                // 3

    st.pop();
    cout << st.size() << endl;                // 2

    // how many undo steps are available?
    stack<string> undo;
    undo.push("typed A"); undo.push("typed B");
    cout << "Undo steps: " << undo.size() << endl;    // Undo steps: 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push() ->  st.push(value);
│  ✔ Puts value on TOP — it becomes the new top()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {

    stack<int> st;
    st.push(10);
    cout << st.top() << endl;                 // 10
    st.push(20);
    cout << st.top() << endl;                 // 20

    // browser history: each visited page goes on top
    stack<string> history;
    history.push("google.com");
    history.push("youtube.com");
    history.push("github.com");
    cout << "Current page: " << history.top() << endl;    // Current page: github.com

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  emplace() ->  st.emplace(args...);
│  ✔ Like push(), but builds the object directly on top
│  ✔ Pass constructor arguments — no temporary object
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
#include <utility>
using namespace std;

int main() {

    stack<pair<int, int>> pst;
    pst.push(make_pair(1, 2));                // push: make the pair first
    pst.emplace(3, 4);                        // emplace: just the values
    cout << pst.top().first << ", " << pst.top().second << endl;  // 3, 4

    // text editor: (action, text)
    stack<pair<string, string>> actions;
    actions.emplace("insert", "Hello");
    actions.emplace("delete", "o");
    cout << actions.top().first << " '" << actions.top().second << "'" << endl;
    // delete 'o'

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop() ->  st.pop();
│  ✔ Removes the TOP element
│  ⚠ Returns NOTHING → read top() first if you need the value
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {

    stack<int> st;
    st.push(10); st.push(20); st.push(30);

    int x = st.top();                         // read first
    st.pop();                                 // then remove
    cout << x << endl;                        // 30
    cout << st.top() << endl;                 // 20

    // browser BACK button
    stack<string> history;
    history.push("google.com");
    history.push("youtube.com");
    history.pop();                            // go back
    cout << "Back to: " << history.top() << endl;     // Back to: google.com

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() ->  st1.swap(st2);    or    swap(st1, st2);
│  ✔ Exchanges the contents of two stacks (same type)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
using namespace std;

int main() {

    stack<int> a, b;
    a.push(1); a.push(2);
    b.push(10); b.push(20); b.push(30);

    a.swap(b);
    cout << a.top() << " " << a.size() << endl;   // 30 3
    cout << b.top() << " " << b.size() << endl;   // 2 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_range()  (C++23)  and  comparison ->
│      st.push_range(container);     // push all, in order
│      st1 == st2;   st1 < st2;
│  ✔ The LAST element of the range becomes the top
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <vector>
using namespace std;

int main() {

    vector<int> v {1, 2, 3};
    stack<int> st;
    st.push_range(v);
    cout << st.top() << " " << st.size() << endl;     // 3 3

    stack<int> other;
    other.push(1); other.push(2); other.push(3);
    cout << boolalpha << (st == other) << endl;       // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — balanced brackets check
│  ✔ Code editors use this to show "missing bracket" errors
│  ✔ Open bracket → push.  Close bracket → top must be its pair → pop.
│  ✔ At the end the stack must be empty
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool isBalanced(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
        } else if (c == ')' || c == '}' || c == ']') {
            if (st.empty()) return false;
            char open = st.top();
            st.pop();
            if ((c == ')' && open != '(') ||
                (c == '}' && open != '{') ||
                (c == ']' && open != '['))
                return false;
        }
    }
    return st.empty();
}

int main() {

    cout << boolalpha;
    cout << isBalanced("{[()]}") << endl;                 // true
    cout << isBalanced("if (a[0] > 1) { x(); }") << endl; // true
    cout << isBalanced("((]") << endl;                    // false
    cout << isBalanced("((") << endl;                     // false

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — reverse a string / word order
│  ✔ Push everything, then pop → comes out in REVERSE order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
#include <sstream>
using namespace std;

int main() {

    string name = "ANKIT";
    stack<char> st;
    for (char c : name) st.push(c);

    string rev;
    while (!st.empty()) {
        rev += st.top();
        st.pop();
    }
    cout << rev << endl;                      // TIKNA

    // reverse word order of a sentence
    stringstream ss("I love coding");
    stack<string> words;
    string w;
    while (ss >> w) words.push(w);
    while (!words.empty()) {
        cout << words.top() << " ";           // coding love I
        words.pop();
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — Undo / Redo in a text editor
│  ✔ Every change → push on UNDO stack (and clear REDO)
│  ✔ Undo → move top from UNDO to REDO
│  ✔ Redo → move top from REDO back to UNDO
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {

    stack<string> undoSt, redoSt;
    string doc = "";

    auto type = [&](const string& t) {
        undoSt.push(doc);                     // save old state
        doc += t;
        redoSt = stack<string>();             // new action clears redo
    };
    auto undo = [&]() {
        if (undoSt.empty()) return;
        redoSt.push(doc);
        doc = undoSt.top();
        undoSt.pop();
    };
    auto redo = [&]() {
        if (redoSt.empty()) return;
        undoSt.push(doc);
        doc = redoSt.top();
        redoSt.pop();
    };

    type("Hello");
    type(" World");
    cout << doc << endl;                      // Hello World

    undo();
    cout << doc << endl;                      // Hello

    redo();
    cout << doc << endl;                      // Hello World

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — next greater element (stock price)
│  ✔ For each day: on which later day does the price go HIGHER?
│  ✔ Classic interview problem — "monotonic stack", O(n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <vector>
using namespace std;

int main() {

    vector<int> price {100, 80, 120, 90, 130};
    vector<int> nextHigher(price.size(), -1);
    stack<int> st;                            // stores day indexes

    for (int i = 0; i < (int)price.size(); i++) {
        while (!st.empty() && price[i] > price[st.top()]) {
            nextHigher[st.top()] = price[i];
            st.pop();
        }
        st.push(i);
    }

    for (int x : nextHigher) cout << x << " ";    // 120 120 130 130 -1

    return 0;
}

/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    5. 🔀 REARRANGEMENT ALGORITHMS                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is rearrangement?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Changing the POSITIONS of elements, not their values
 *  ✔ reverse → flip,  rotate → circular shift,  shift → slide left/right
 *  ✔ Header:  #include <algorithm>
 *
 *        v = [1][2][3][4][5]
 *
 *        reverse          → [5][4][3][2][1]
 *        rotate left by 2 → [3][4][5][1][2]
 *        shift_left by 2  → [3][4][5][?][?]   (? = leftover, not valid)
 *
 *  (shuffle / sample → 16_Randomization)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   reverse()             ─► range ka order ulta karo (in-place)
 *   reverse_copy()        ─► ulta order DESTINATION mein copy
 *   rotate()              ─► circular shift — middle wala element first
 *   rotate_copy()         ─► rotated result DESTINATION mein copy
 *   shift_left()          ─► elements left slide (C++20)
 *   shift_right()         ─► elements right slide (C++20)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reverse() ->  reverse(first, last);
│  ✔ Definition : reverse() range ke elements ka order ulta kar deta hai —
│                 pehla aakhri ban jaata hai, aakhri pehla. Same container
│                 mein hi change hota hai.
│  ✔ Parameters : first, last → range (needs bidirectional iterators)
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N)   (N/2 swaps)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5};
    reverse(v.begin(), v.end());
    for (int x : v) cout << x << " ";         // 5 4 3 2 1
    cout << endl;

    // reverse only a part: middle three
    vector<int> w = {1, 2, 3, 4, 5};
    reverse(w.begin() + 1, w.begin() + 4);
    for (int x : w) cout << x << " ";         // 1 4 3 2 5
    cout << endl;

    // palindrome check
    string s = "racecar", r = s;
    reverse(r.begin(), r.end());
    cout << boolalpha << (s == r) << endl;    // true

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reverse_copy() ->  reverse_copy(first, last, d_first);
│  ✔ Definition : reverse_copy() range ko ulte order mein DESTINATION
│                 mein copy karta hai. Original range waisi hi rehti hai.
│  ✔ Parameters : first, last → source
│                 d_first     → destination
│  ✔ Returns    : iterator just after the last copied element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    // chat app: show newest message first, keep original log
    vector<string> log = {"Hi", "How are you?", "See you"};
    vector<string> feed;
    reverse_copy(log.begin(), log.end(), back_inserter(feed));

    for (const auto& m : feed) cout << m << " | ";
    // See you | How are you? | Hi |
    cout << endl;
    cout << log[0] << endl;                   // Hi

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  rotate() ->  rotate(first, middle, last);
│  ✔ Definition : rotate() elements ko circular way mein ghumata hai —
│                 middle wala element naya FIRST ban jaata hai, aur usse
│                 pehle wale elements end mein chale jaate hain.
│  ✔ Parameters : first, last → range
│                 middle      → element that should become first
│  ✔ Returns    : iterator to where the OLD first element now is
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5};
    rotate(v.begin(), v.begin() + 2, v.end());    // left by 2
    for (int x : v) cout << x << " ";         // 3 4 5 1 2
    cout << endl;

    vector<int> w = {1, 2, 3, 4, 5};
    rotate(w.rbegin(), w.rbegin() + 1, w.rend()); // right by 1
    for (int x : w) cout << x << " ";         // 5 1 2 3 4
    cout << endl;

    // round-robin: whose turn is next in a game?
    vector<string> turn = {"Ana", "Ben", "Cia"};
    rotate(turn.begin(), turn.begin() + 1, turn.end());
    cout << "Now playing: " << turn[0] << endl;   // Now playing: Ben

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  rotate_copy() ->  rotate_copy(first, middle, last, d_first);
│  ✔ Definition : rotate_copy() rotated result ko DESTINATION mein copy
│                 karta hai. Original range change nahi hoti.
│  ✔ Parameters : first, last → source
│                 middle      → element that becomes first
│                 d_first     → destination
│  ✔ Returns    : iterator just after the last copied element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
using namespace std;

int main() {

    // weekly schedule starting from Wednesday, original kept
    vector<string> days = {"Mon", "Tue", "Wed", "Thu", "Fri"};
    vector<string> fromWed;
    rotate_copy(days.begin(), days.begin() + 2, days.end(),
                back_inserter(fromWed));

    for (const auto& d : fromWed) cout << d << " ";   // Wed Thu Fri Mon Tue
    cout << endl;
    cout << days[0] << endl;                  // Mon

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  shift_left() | shift_right()  (C++20) ->
│      shift_left(first, last, n);
│      shift_right(first, last, n);
│  ✔ Definition : Elements ko n positions left (ya right) slide karta hai.
│                 rotate ki tarah wapas nahi aate — jo jagah khaali hoti
│                 hai usme leftover (unspecified) values rehti hain.
│  ✔ Parameters : first, last → range
│                 n           → how many positions
│  ✔ Returns    : shift_left  → iterator to the new end of valid part
│                 shift_right → iterator to the new start of valid part
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // keep only the latest readings: drop the 2 oldest
    vector<int> r = {10, 20, 30, 40, 50};
    auto end = shift_left(r.begin(), r.end(), 2);
    r.erase(end, r.end());
    for (int x : r) cout << x << " ";         // 30 40 50
    cout << endl;

    vector<int> s = {1, 2, 3, 4, 5};
    auto start = shift_right(s.begin(), s.end(), 2);
    fill(s.begin(), start, 0);                // fill the gap
    for (int x : s) cout << x << " ";         // 0 0 1 2 3

    return 0;
}

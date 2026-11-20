/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              std::bitset                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is bitset?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A FIXED-size sequence of bits (0 / 1), size N given at compile time
 *  ✔ Uses 1 BIT per value (vector<bool> / bool array use more memory)
 *  ✔ Very fast bit operations:  &  |  ^  ~  <<  >>
 *  ✔ Easy conversion to / from numbers and strings
 *  ✔ Header:  #include <bitset>
 *
 *        bitset<8> b(13);          13 = 0000 1101
 *
 *        index →   7   6   5   4   3   2   1   0
 *                ┌───┬───┬───┬───┬───┬───┬───┬───┐
 *                │ 0 │ 0 │ 0 │ 0 │ 1 │ 1 │ 0 │ 1 │
 *                └───┴───┴───┴───┴───┴───┴───┴───┘
 *        ⚠ index 0 is the RIGHTMOST bit (least significant)
 *
 *  Real-world uses:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Permission flags (read / write / execute), feature toggles
 *  ✔ Days of the week a shop is open, seat maps
 *  ✔ DSA: subsets, sieve of primes, fast set operations
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ACCESS
 *   ──────
 *   b[i]                  ─► bit at index i (no bounds check)
 *   test(i)               ─► bit at index i (checks index, throws)
 *   size()                ─► number of bits (N)
 *
 *   CHECKS
 *   ──────
 *   count()               ─► how many bits are 1
 *   all() / any() / none()─► all 1? / at least one 1? / all 0?
 *
 *   MODIFY
 *   ──────
 *   set() / set(i)        ─► make all / bit i = 1
 *   reset() / reset(i)    ─► make all / bit i = 0
 *   flip() / flip(i)      ─► toggle all / bit i
 *
 *   CONVERT
 *   ───────
 *   to_string()           ─► "00001101"
 *   to_ulong() / to_ullong() ─► back to a number
 *
 *   OPERATORS
 *   ─────────
 *   & | ^ ~               ─► AND, OR, XOR, NOT (bit by bit)
 *   << >>                 ─► shift bits left / right
 *   == !=                 ─► compare
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare & initialize
│  ✔ From a number, from a binary string, or all zeros
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
#include <string>
using namespace std;

int main() {

    bitset<8> a;                              // all 0
    bitset<8> b(13);                          // from number
    bitset<8> c(string("10110001"));          // from binary text

    cout << a << endl;                        // 00000000
    cout << b << endl;                        // 00001101
    cout << c << endl;                        // 10110001
    cout << b.size() << endl;                 // 8

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  [ ] | test() ->  b[i];     b.test(i);
│  ✔ Definition : Index i par bit 0 hai ya 1 — read (aur [] se change)
│                 kar sakte ho. Index 0 = sabse RIGHT wala bit.
│  ✔ Parameters : i → bit position (0 … N-1)
│  ✔ Returns    : [] → bit (can assign),  test → bool
│  ✔ Complexity : O(1)
│  ⚠ test() throws out_of_range for a bad index, [] does not check
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    bitset<8> b(13);                          // 00001101

    cout << b[0] << b[1] << b[2] << b[3] << endl;     // 1011
    cout << b.test(2) << endl;                // 1

    b[1] = 1;
    cout << b << endl;                        // 00001111

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  count() | all() | any() | none() ->  b.count();   b.all();   b.any();
│  ✔ Definition : count() batata hai kitne bits 1 hain. all() → saare 1?
│                 any() → koi ek 1? none() → saare 0?
│  ✔ Parameters : none
│  ✔ Returns    : count → number,  others → bool
│  ✔ Complexity : O(N / word size) — very fast
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    // shop open days: Mon … Sun = bits 0 … 6
    bitset<7> open(string("0011111"));        // Mon–Fri open

    cout << open.count() << " days open" << endl;     // 5 days open
    cout << boolalpha;
    cout << open.all() << endl;               // false
    cout << open.any() << endl;               // true
    cout << open.none() << endl;              // false

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  set() | reset() | flip() ->  b.set(i);   b.reset(i);   b.flip(i);
│  ✔ Definition : set → bit ko 1 karo,  reset → bit ko 0 karo,
│                 flip → 0 ko 1 aur 1 ko 0. Index na do to SAARE bits par.
│  ✔ Parameters : i → optional bit position
│                 set(i, value) → set bit i to value
│  ✔ Returns    : reference to the bitset (calls can be chained)
│  ✔ Complexity : O(1) for one bit,  O(N) for all
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    // file permissions: bit 0 = read, 1 = write, 2 = execute
    bitset<3> perm;
    perm.set(0).set(1);                       // read + write
    cout << perm << endl;                     // 011

    perm.reset(1);                            // remove write
    cout << perm << endl;                     // 001

    perm.flip();                              // toggle all
    cout << perm << endl;                     // 110

    perm.set();                               // everything allowed
    cout << perm << endl;                     // 111

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  to_string() | to_ulong() | to_ullong() ->
│      b.to_string();   b.to_ulong();   b.to_ullong();
│  ✔ Definition : Bitset ko text ("0101") ya wapas number mein badalta hai.
│                 Decimal ↔ binary conversion ka sabse easy tarika.
│  ✔ Parameters : none
│  ✔ Returns    : string / unsigned long / unsigned long long
│  ✔ Complexity : O(N)
│  ⚠ to_ulong() throws overflow_error if the value does not fit
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
#include <string>
using namespace std;

int main() {

    // decimal → binary
    cout << bitset<8>(42).to_string() << endl;        // 00101010

    // binary → decimal
    bitset<8> b(string("11111111"));
    cout << b.to_ulong() << endl;             // 255

    // binary text without leading zeros
    string s = bitset<16>(10).to_string();
    cout << s.substr(s.find('1')) << endl;    // 1010

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Bitwise operators  & | ^ ~ << >>
│  ✔ Work bit by bit on two bitsets of the SAME size
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    bitset<4> a(string("1100")), b(string("1010"));

    cout << (a & b) << endl;                  // 1000   AND
    cout << (a | b) << endl;                  // 1110   OR
    cout << (a ^ b) << endl;                  // 0110   XOR
    cout << (~a) << endl;                     // 0011   NOT
    cout << (a << 1) << endl;                 // 1000   shift left
    cout << (a >> 2) << endl;                 // 0011   shift right

    // common free time of two people (bit = free hour)
    bitset<8> ravi(string("11001100")), neha(string("10101010"));
    cout << (ravi & neha).count() << " common hours" << endl;  // 2 common hours

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — sieve of Eratosthenes (primes up to N)
│  ✔ bitset uses 1 bit per number → 8× less memory than bool array
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    const int N = 50;
    bitset<N + 1> isComposite;                // all 0 = assume prime

    for (int i = 2; i * i <= N; i++)
        if (!isComposite[i])
            for (int j = i * i; j <= N; j += i) isComposite[j] = 1;

    for (int i = 2; i <= N; i++)
        if (!isComposite[i]) cout << i << " ";
    cout << endl;
    // 2 3 5 7 11 13 17 19 23 29 31 37 41 43 47

    return 0;
}

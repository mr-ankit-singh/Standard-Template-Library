/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    16. 🔢 RANDOMIZATION ALGORITHMS                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What do they do?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ shuffle → mix the elements into a random order
 *  ✔ sample  → pick N random elements (without repeats)
 *  ✔ Both need a RANDOM ENGINE from <random>:
 *
 *        random_device rd;          // real random seed (different each run)
 *        mt19937 gen(rd());         // fast, good random engine
 *        mt19937 gen(42);           // FIXED seed → same result every run
 *                                   //   (good for testing / these notes)
 *
 *  ✔ Headers:  #include <algorithm>   #include <random>
 *  ⚠ random_shuffle() is REMOVED in C++17 — use shuffle()
 *  ⚠ Outputs below are with seed 42 on g++ — other compilers / seeds
 *    give different orders (that is the point of random!)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   shuffle()             ─► elements ko random order mein mix karo
 *   sample()              ─► range se N random elements chuno (C++17)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  shuffle() ->  shuffle(first, last, random_engine);
│  ✔ Definition : shuffle() range ke elements ko random order mein mix
│                 kar deta hai — har arrangement ka chance barabar hota
│                 hai. Same container mein hi change hota hai.
│  ✔ Parameters : first, last   → range (random-access iterators)
│                 random_engine → e.g. mt19937
│  ✔ Returns    : nothing (void)
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
using namespace std;

int main() {

    mt19937 gen(42);                          // fixed seed

    vector<int> deck = {1, 2, 3, 4, 5, 6};
    shuffle(deck.begin(), deck.end(), gen);
    for (int c : deck) cout << c << " ";      // 2 4 3 1 6 5  (g++, seed 42)
    cout << endl;

    // quiz app: random question order for each student
    vector<string> q = {"Q1", "Q2", "Q3", "Q4"};
    shuffle(q.begin(), q.end(), gen);
    for (const auto& s : q) cout << s << " "; // Q4 Q1 Q3 Q2  (g++, seed 42)
    cout << endl;

    // real use: different every run
    random_device rd;
    mt19937 realGen(rd());
    shuffle(deck.begin(), deck.end(), realGen);
    cout << deck.size() << endl;              // 6   (same items, new order)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  sample()  (C++17) ->  sample(first, last, d_first, n, random_engine);
│  ✔ Definition : sample() range mein se n elements randomly chunta hai
│                 (koi element do baar nahi). Chune hue elements ka
│                 relative order original jaisa rehta hai.
│  ✔ Parameters : first, last   → source range
│                 d_first       → destination
│                 n             → how many to pick (if more than size,
│                                 all are taken)
│                 random_engine → e.g. mt19937
│  ✔ Returns    : iterator just after the last written element
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
#include <random>
using namespace std;

int main() {

    mt19937 gen(42);

    // lucky draw: pick 3 winners from the participants
    vector<string> people = {"Amit", "Bela", "Chirag", "Dia", "Esha", "Farhan"};
    vector<string> winners;
    sample(people.begin(), people.end(), back_inserter(winners), 3, gen);

    for (const auto& w : winners) cout << w << " ";
    // Amit Bela Dia  (g++, seed 42)
    cout << endl;
    cout << winners.size() << endl;           // 3

    return 0;
}

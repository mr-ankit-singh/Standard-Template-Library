/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        std::string_view  (C++17)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is string_view?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A READ-ONLY "window" onto characters that live somewhere else
 *  ✔ It does NOT own or copy the text — just a pointer + a length
 *  ✔ So passing it and taking parts (substr) is super cheap, O(1)
 *  ✔ Accepts std::string, "literals", char arrays — all the same way
 *  ✔ Header:  #include <string_view>
 *
 *        string s = "Hello World";
 *        string_view v = s;
 *        string_view w = v.substr(6, 5);      // NO copy
 *
 *        s : │ H │ e │ l │ l │ o │   │ W │ o │ r │ l │ d │
 *              ▲                       ▲
 *              v (len 11)              w (len 5)  — both point INTO s
 *
 *  ⚠ The text must stay alive while the view is used:
 *        string_view bad = string("temp");   ✘ dangling (temp is gone)
 *  ⚠ Not always '\0'-terminated → don't pass .data() to C functions
 *
 *  string  vs  string_view
 *  ────────────────────────────────────────────────────────────────────────────
 *   POINT              std::string           std::string_view
 *   ─────────────────  ────────────────────  ──────────────────────
 *   Owns the text      YES                   NO
 *   Can modify         YES                   NO (read-only)
 *   substr()           copies → O(n)         no copy → O(1)
 *   Pass to function   const string& / copy  by value (cheap)
 *
 *  ✔ Function only READS text → take string_view
 *  ✔ Need to store / change text → use string
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ALL FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ACCESS / SIZE
 *   ─────────────
 *   [i] / at(i)           ─► character at index i
 *   front() / back()      ─► first / last character
 *   size() / length()     ─► number of characters
 *   empty()               ─► is it empty?
 *   data()                ─► pointer to the first character
 *
 *   SHRINK THE VIEW  (text itself is not touched)
 *   ─────────────────────────────────────────────
 *   remove_prefix(n)      ─► hide the first n characters
 *   remove_suffix(n)      ─► hide the last n characters
 *   substr(pos, len)      ─► smaller view (no copy)
 *
 *   SEARCH / CHECK  (same as std::string)
 *   ─────────────────────────────────────
 *   find / rfind / find_first_of / find_last_not_of ...
 *   starts_with() / ends_with()    (C++20)
 *   contains()                     (C++23)
 *   compare() / == / <
 *
 *   CONVERT
 *   ───────
 *   string(view)          ─► make a real std::string (copy) when needed
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Declare | size() | [ ] ->  string_view v = text;    v.size();    v[i];
│  ✔ Definition : string_view kisi bhi text ko bina copy kiye dekhne
│                 deta hai — std::string, literal ya char array, sab.
│  ✔ Returns    : size → length,  [i] → character (read-only)
│  ✔ Complexity : O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <string_view>
using namespace std;

int main() {

    string s = "Hello World";
    const char* c = "C-style text";

    string_view a = s;                        // from std::string
    string_view b = "literal";                // from a literal
    string_view d = c;                        // from char*

    cout << a << " | " << b << " | " << d << endl;
    // Hello World | literal | C-style text

    cout << a.size() << " " << a[4] << " " << a.back() << endl;   // 11 o d
    // a[0] = 'J';   ✘ error: read-only

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Function parameter — why string_view?
│  ✔ One function accepts string, literal and char* — with NO copy
│  ✔ const string& would make a temporary copy for "literals"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <string_view>
using namespace std;

bool isValidEmail(string_view email) {        // cheap to pass
    auto at = email.find('@');
    return at != string_view::npos && at > 0 &&
           email.find('.', at) != string_view::npos;
}

int main() {

    string userInput = "ravi@gmail.com";

    cout << boolalpha;
    cout << isValidEmail(userInput) << endl;          // true
    cout << isValidEmail("neha.gmail.com") << endl;   // false
    cout << isValidEmail("a@b.in") << endl;           // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  substr() | remove_prefix() | remove_suffix() ->
│      v.substr(pos, len);   v.remove_prefix(n);   v.remove_suffix(n);
│  ✔ Definition : View ko chhota karna — text copy nahi hota, sirf
│                 window ki boundary badalti hai. Isliye bahut fast.
│  ✔ Parameters : pos, len → start and length,  n → how many chars
│  ✔ Returns    : substr → new view,  remove_* → nothing (view changes)
│  ✔ Complexity : O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string_view>
using namespace std;

int main() {

    string_view url = "https://shop.com/cart";

    url.remove_prefix(8);                     // drop "https://"
    cout << url << endl;                      // shop.com/cart

    auto slash = url.find('/');
    cout << url.substr(0, slash) << endl;     // shop.com
    cout << url.substr(slash + 1) << endl;    // cart

    string_view file = "report.pdf";
    file.remove_suffix(4);                    // drop ".pdf"
    cout << file << endl;                     // report

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Search & check — find | starts_with | ends_with | contains
│  ✔ Same search functions as std::string, but no copies made
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string_view>
using namespace std;

int main() {

    string_view log = "[ERROR] disk full on /dev/sda1";

    cout << boolalpha;
    cout << log.starts_with("[ERROR]") << endl;   // true
    cout << log.ends_with("sda1") << endl;        // true
    cout << log.contains("disk") << endl;         // true
    cout << log.find("full") << endl;             // 13

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real world — split a CSV line without copying
│  ✔ Each field is a view into the original line → zero allocations
│  ✔ Convert to std::string only when you need to keep a field
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <string_view>
#include <vector>
using namespace std;

vector<string_view> split(string_view line, char sep) {
    vector<string_view> parts;
    while (true) {
        auto pos = line.find(sep);
        parts.push_back(line.substr(0, pos));
        if (pos == string_view::npos) break;
        line.remove_prefix(pos + 1);
    }
    return parts;
}

int main() {

    string row = "1042,Pizza,349,Delivered";
    auto f = split(row, ',');

    cout << f.size() << endl;                 // 4
    cout << f[1] << " - " << f[3] << endl;    // Pizza - Delivered

    string saved(f[1]);                       // real copy to keep
    cout << saved << endl;                    // Pizza

    return 0;
}

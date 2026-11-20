/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               std::string                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is std::string?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A CLASS that stores text (a sequence of characters) as an object
 *  ✔ Grows and shrinks by itself — no fixed size, no '\0' worries
 *  ✔ Works like vector<char> + many text tools (find, replace, substr)
 *  ✔ Easy operators:  s1 + s2,  s1 == s2,  s1 < s2,  s += "abc"
 *  ✔ Small strings (≤ 15 chars in g++) are stored INSIDE the object
 *    (no heap) → "Small String Optimization" (SSO)
 *
 *  Header & Syntax:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <string>
 *        string name = "Hello";
 *
 *  ✔ string::npos = special value meaning "NOT FOUND"
 *    (find() returns it when nothing matches)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARE  &  INITIALIZE                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   METHOD                        RESULT
 *   ────────────────────────────  ─────────────────────────
 *   string s;                     ""   (empty)
 *   string s = "Hello";           "Hello"
 *   string s("Hello");            "Hello"
 *   string s(5, '*');             "*****"
 *   string s2(s);                 copy of s
 *   string s2(s, 1, 3);           3 chars of s from index 1
 *   string s = s1 + " " + s2;     joined
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ACCESS
 *   ──────
 *   at(i)                 ─► access specified element with bounds checking.
 *   [i]                   ─► access specified element.
 *   front()               ─► access the first element.
 *   back()                ─► access the last element.
 *   data()                ─► gives access to the underlying array.
 *   c_str()               ─► get C string equivalent.
 *
 *   CAPACITY
 *   ────────
 *   size()                ─► return length of string.
 *   length()              ─► return length of string.
 *   max_size()            ─► return maximum size of string.
 *   resize()              ─► resize string.
 *   capacity()            ─► return size of allocated storage.
 *   reserve()             ─► request a change in capacity.
 *   clear()               ─► clear string.
 *   empty()               ─► test if string is empty.
 *   shrink_to_fit()       ─► shrink to fit.
 *
 *   OPERATIONS
 *   ──────────
 *   insert()              ─► inserts characters.
 *   erase()               ─► removes characters.
 *   push_back()           ─► appends a character to the end.
 *   pop_back()            ─► removes the last character.
 *   append()              ─► appends characters to the end.
 *   operator+=            ─► appends characters to the end.
 *   compare()             ─► compares two strings.
 *   starts_with()         ─► checks if the string starts with the given
 *                            prefix.
 *   ends_with()           ─► checks if the string ends with the given suffix.
 *   contains()            ─► checks if the string contains the given substring
 *                            or character.
 *   replace()             ─► replaces specified portion of a string.
 *   substr()              ─► returns a substring.
 *   copy()                ─► copies characters.
 *   swap()                ─► swaps the contents.
 *   resize_and_overwrite()─► changes the number of characters stored and
 *                            possibly overwrites indeterminate contents via
 *                            user-provided operation.
 *
 *   SEARCH
 *   ──────
 *   find()                ─► find content in string.
 *   rfind()               ─► find last occurrence of content in string.
 *   find_first_of()       ─► find character in string.
 *   find_last_of()        ─► find character in string from the end.
 *   find_first_not_of()   ─► find absence of character in string.
 *   find_last_not_of()    ─► find non-matching character in string from the
 *                            end.
 *
 *   EXTRA
 *   ─────
 *   reverse()             ─► reverses the string (<algorithm>).
 *   to_string()           ─► converts a number to a string.
 *   stoi() / stod()       ─► converts a string to int / double.
 *   stringstream          ─► splits a string into words (<sstream>).
 *
 *  ✔ Search functions return string::npos when nothing is found
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, initialize, join with +
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s1;                                // empty
    string s2 = "Hello";
    string s3("World");
    string s4(5, '*');
    string s5(s2);                            // copy
    string s6(s2, 1, 3);                      // "ell"

    cout << "[" << s1 << "]" << endl;         // []
    cout << s2 << " " << s3 << endl;          // Hello World
    cout << s4 << endl;                       // *****
    cout << s5 << endl;                       // Hello
    cout << s6 << endl;                       // ell

    // greeting message
    string name = "Priya";
    string msg = "Hi " + name + ", welcome back!";
    cout << msg << endl;                      // Hi Priya, welcome back!

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Input — cin vs getline() ->
│      cin >> s;                // ONE word (stops at space)
│      getline(cin, s);         // whole line
│      getline(cin, s, ',');    // read till ','
│  ⚠ After cin >> x, call cin.ignore() before getline, otherwise
│    getline reads the leftover '\n' and returns empty
│  ✔ Run in a terminal and type the input
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string first;
    cout << "First name : ";
    cin >> first;                             // type: Ravi Kumar
    cout << first << endl;                    // Ravi

    cin.ignore(1000, '\n');                   // skip rest of line

    string address;
    cout << "Address    : ";
    getline(cin, address);                    // type: 12 MG Road, Pune
    cout << address << endl;                  // 12 MG Road, Pune

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  at()  and  [ ] ->  s.at(i);    // safe → out_of_range on bad index
│                     s[i];       // fast → no check
│  ✔ Both can read and change a character
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "I love C";
    cout << s.at(5) << endl;                  // e
    cout << s[2] << endl;                     // l

    s[7] = 'D';
    cout << s << endl;                        // I love D

    // mask a card number: show only last 4 digits
    string card = "4532981276541234";
    for (size_t i = 0; i < card.size() - 4; i++) card[i] = '*';
    cout << card << endl;                     // ************1234

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  front() | back() ->  s.front();   s.back();
│  ✔ First and last character
│  ⚠ Don't call on an empty string
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    cout << name.front() << endl;             // I
    cout << name.back() << endl;              // s

    // is the sentence properly ended?
    string line = "Meeting at 5 pm";
    if (line.back() != '.') line += '.';
    cout << line << endl;                     // Meeting at 5 pm.

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  data()  and  c_str() ->  const char* p = s.c_str();
│                           const char* p = s.data();      // same since C++11
│  ✔ Gives a C-string (ends with '\0')
│  ✔ Needed for old C functions like printf, strlen, fopen
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
using namespace std;

int main() {

    string name = "I have 4 chocolates";

    const char* p = name.c_str();
    cout << p << endl;                        // I have 4 chocolates
    cout << *name.data() << endl;             // I
    cout << strlen(p) << endl;                // 19

    printf("Hello %s\n", string("Amit").c_str());    // Hello Amit

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  size()  and  length() ->  s.size();   s.length();
│  ✔ Both return the number of characters — exactly the same
│  ✔ length() sounds natural for text, size() matches other containers
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    cout << name.length() << endl;            // 19
    cout << name.size() << endl;              // 19

    // tweet length limit
    string tweet = "Learning STL today!";
    cout << 280 - tweet.size() << " chars left" << endl;  // 261 chars left

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  max_size() ->  s.max_size();
│  ✔ The longest string possible on this system (a huge number)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    cout << name.max_size() << endl;          // 9223372036854775806 (g++)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  capacity() ->  s.capacity();
│  ✔ How many chars fit without getting new memory
│  ✔ g++: an empty / short string already has capacity 15 (SSO)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string a;
    string b = "I have 4 chocolates";

    cout << a.capacity() << endl;             // 15   (SSO buffer)
    cout << b.capacity() << endl;             // 19

    b += "!";
    cout << b.capacity() << endl;             // 38   (grew 2x)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reserve() ->  s.reserve(n);
│  ✔ Books space for n chars in advance (length does not change)
│  ✔ Useful when building a big string in a loop
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string report;
    report.reserve(100);
    cout << report.capacity() << endl;        // 100
    cout << report.size() << endl;            // 0

    for (int i = 1; i <= 5; i++) report += "Line " + to_string(i) + "; ";
    cout << report << endl;                   // Line 1; Line 2; ... Line 5;
    cout << report.capacity() << endl;        // 100  (no realloc)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  shrink_to_fit() ->  s.shrink_to_fit();
│  ✔ Frees extra memory → capacity close to size (a request)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name;
    name.reserve(100);
    name = "I have 4 chocolates";
    cout << name.capacity() << endl;          // 100

    name.shrink_to_fit();
    cout << name.capacity() << endl;          // 19

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  resize() ->  s.resize(n);         // extra chars = '\0'
│               s.resize(n, ch);     // extra chars = ch
│  ✔ Smaller n → cuts the string,  bigger n → adds chars at end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    name.resize(22, '!');
    cout << name << endl;                     // I have 4 chocolates!!!

    name.resize(6);
    cout << name << endl;                     // I have

    // pad a column to fixed width (receipt printing)
    string item = "Tea";
    item.resize(10, '.');
    cout << item << "Rs 20" << endl;          // Tea.......Rs 20

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  clear() ->  s.clear();
│  ✔ Removes all characters → size 0  (capacity is kept)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    name.clear();
    cout << "[" << name << "]" << endl;       // []
    cout << name.size() << endl;              // 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  empty() ->  s.empty();
│  ✔ 1 if length is 0, else 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    string blank;
    cout << name.empty() << endl;             // 0
    cout << blank.empty() << endl;            // 1

    // form validation
    string username = "";
    if (username.empty())
        cout << "Username is required" << endl;   // Username is required

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  insert() ->  s.insert(pos, str);       // text at index pos
│               s.insert(pos, n, ch);     // n copies of ch
│  ✔ Text after pos shifts right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    name.insert(2, "love ");
    cout << name << endl;                     // I love have 4 chocolates

    // format a phone number
    string phone = "9876543210";
    phone.insert(5, " ");
    phone.insert(0, "+91 ");
    cout << phone << endl;                    // +91 98765 43210

    string id = "42";
    id.insert(0, 4, '0');
    cout << id << endl;                       // 000042

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  erase() ->  s.erase(pos, len);     // remove len chars from pos
│              s.erase(pos);          // remove from pos to end
│  ✔ Text after it shifts left
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    name.erase(2, 5);                         // remove "have "
    cout << name << endl;                     // I 4 chocolates

    name.erase(3);                            // keep first 3 chars
    cout << name << endl;                     // I 4

    // remove all spaces
    string code = "AB 12 CD 34";
    for (size_t i = 0; i < code.size(); ) {
        if (code[i] == ' ') code.erase(i, 1);
        else i++;
    }
    cout << code << endl;                     // AB12CD34

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_back() ->  s.push_back(ch);
│  ✔ Adds ONE character at the end
│  ⚠ Only one char: '!' is OK, '!?' is wrong (use append for more)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    name.push_back('!');
    cout << name << endl;                     // I have 4 chocolates!

    // build a string char by char (only digits)
    string raw = "a1b2c3", digits;
    for (char c : raw)
        if (isdigit(c)) digits.push_back(c);
    cout << digits << endl;                   // 123

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop_back() ->  s.pop_back();
│  ✔ Removes the LAST character
│  ⚠ Don't call on an empty string
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates!";
    name.pop_back();
    cout << name << endl;                     // I have 4 chocolates

    // remove trailing comma from a list
    string list = "red,green,blue,";
    if (!list.empty() && list.back() == ',') list.pop_back();
    cout << list << endl;                     // red,green,blue

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  append() ->  s.append(str);
│               s.append(n, ch);           // n copies of ch
│               s.append(str, pos, len);   // part of str
│  ✔ Adds text at the end (like +=, but with more options)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    name.append(" and 2 ice creams");
    cout << name << endl;                     // I have 4 chocolates and 2 ice creams

    string bar = "Loading";
    bar.append(3, '.');
    cout << bar << endl;                      // Loading...

    string s = "Hi ";
    s.append("Hello World", 6, 5);            // "World"
    cout << s << endl;                        // Hi World

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  operator +=  and  + ->  s += "text";       s += 'c';
│                          s3 = s1 + s2;
│  ✔ Easiest way to add / join text
│  ⚠ "Hi" + "there" → ERROR (two C-literals). At least one side must
│    be a std::string:  string("Hi") + "there"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    name += " and 2 ice creams";
    cout << name << endl;                     // I have 4 chocolates and 2 ice creams

    // build a URL
    string base = "https://shop.com";
    string url = base + "/search?q=" + "shoes";
    cout << url << endl;                      // https://shop.com/search?q=shoes

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  compare()  and  ==  <  > ->  s1.compare(s2);
│  ✔ 0 → equal,  negative → s1 comes first,  positive → s1 comes after
│  ✔ Only the SIGN matters (exact number depends on the compiler)
│  ✔ Case SENSITIVE: "Apple" < "apple"  ('A' = 65, 'a' = 97)
│  ✔ Simple checks: just use  s1 == s2,  s1 < s2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string a = "have apple";
    cout << a.compare("have app") << endl;    // 2    (a is longer)
    cout << a.compare("have apple") << endl;  // 0    (equal)
    cout << a.compare("have apple pie") << endl;  // -4  (a is shorter)
    cout << string("have gpple").compare(a) << endl;  // 1   ('g' > 'a')

    cout << boolalpha;
    cout << (a == "have apple") << endl;      // true
    cout << (string("Apple") < "apple") << endl;  // true

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  starts_with()  (C++20) ->  s.starts_with(prefix);
│  ✔ true if s BEGINS with prefix (string or char)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "have apple";
    cout << s.starts_with("have app") << endl;    // 1
    cout << s.starts_with('x') << endl;           // 0

    // secure link check
    string link = "https://bank.com";
    if (link.starts_with("https://"))
        cout << "Secure link" << endl;        // Secure link

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  ends_with()  (C++20) ->  s.ends_with(suffix);
│  ✔ true if s ENDS with suffix
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "have apple";
    cout << s.ends_with("apple") << endl;     // 1

    // allow only image uploads
    string file = "profile.png";
    if (file.ends_with(".png") || file.ends_with(".jpg"))
        cout << "Image accepted" << endl;     // Image accepted

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  contains()  (C++23) ->  s.contains(x);
│  ✔ true if x appears ANYWHERE inside s
│  ✔ Before C++23:  s.find(x) != string::npos
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "have apple";
    cout << s.contains("apple") << endl;      // 1
    cout << s.contains('z') << endl;          // 0

    // search a product list
    string product = "Wireless Bluetooth Headphones";
    if (product.contains("Bluetooth"))
        cout << "Matches search" << endl;     // Matches search

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  replace() ->  s.replace(pos, len, newText);
│  ✔ Removes len chars from pos and puts newText there
│  ✔ newText can be shorter or longer
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    name.replace(2, 4, "love");
    cout << name << endl;                     // I love 4 chocolates

    // replace ALL "cat" with "dog" (find + replace loop)
    string text = "cat sat on cat mat";
    size_t pos = 0;
    while ((pos = text.find("cat", pos)) != string::npos) {
        text.replace(pos, 3, "dog");
        pos += 3;
    }
    cout << text << endl;                     // dog sat on dog mat

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  substr() ->  s.substr(pos, len);     // len chars from pos
│               s.substr(pos);          // from pos to end
│  ✔ Returns a NEW string (original is not changed)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    cout << name.substr(2, 4) << endl;        // have
    cout << name.substr(9) << endl;           // chocolates

    // split a date "2026-11-20"
    string date = "2026-11-20";
    cout << date.substr(0, 4) << endl;        // 2026
    cout << date.substr(5, 2) << endl;        // 11
    cout << date.substr(8, 2) << endl;        // 20

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  copy() ->  s.copy(charArray, len, pos);
│  ✔ Copies len chars (from pos) into a CHAR ARRAY (not a string)
│  ✔ Returns how many chars were copied
│  ⚠ Does NOT add '\0' — add it yourself
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    char buf[10];
    size_t len = name.copy(buf, 4, 2);        // 4 chars from index 2
    buf[len] = '\0';
    cout << buf << endl;                      // have

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() ->  s1.swap(s2);    or    swap(s1, s2);
│  ✔ Exchanges the contents — very fast
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name1 = "I have 4 chocolates";
    string name2 = "I love 4 chocolates";
    name1.swap(name2);
    cout << name1 << endl;                    // I love 4 chocolates
    cout << name2 << endl;                    // I have 4 chocolates

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  resize_and_overwrite()  (C++23) ->
│      s.resize_and_overwrite(n, [](char* p, size_t n) {
│                // write chars into p ...
│                return finalLength;
│            });
│  ✔ Gives you raw space for n chars to fill quickly
│  ✔ The lambda MUST return the final length you want
│  ✔ Advanced / performance use — normal code rarely needs it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    string s = "Hi";
    s.resize_and_overwrite(10, [](char* p, size_t n) {
        fill(p + 2, p + n, '!');              // keep "Hi", fill rest
        return n;                             // final length = 10
    });
    cout << s << endl;                        // Hi!!!!!!!!

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find() ->  s.find(x);          // search from start
│             s.find(x, from);    // search from index 'from'
│  ✔ Returns the INDEX of the first match
│  ✔ Not found → string::npos (always check this!)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "I have 4 chocolates";
    cout << s.find("have") << endl;           // 2
    cout << s.find('o') << endl;              // 11
    cout << s.find('o', 12) << endl;          // 13

    if (s.find("candy") == string::npos)
        cout << "not found" << endl;          // not found

    // count how many times a word appears
    string review = "good food, good service, good price";
    int count = 0;
    for (size_t p = review.find("good"); p != string::npos;
         p = review.find("good", p + 1))
        count++;
    cout << count << endl;                    // 3

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  rfind() ->  s.rfind(x);
│  ✔ Finds the LAST match (searches from the end)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "I have 4 chocolates";
    cout << s.rfind('o') << endl;             // 13

    // file name from a full path
    string path = "C:/Users/Ravi/Documents/notes.txt";
    cout << path.substr(path.rfind('/') + 1) << endl;     // notes.txt

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find_first_of() | find_last_of() ->  s.find_first_of("aeiou");
│                                       s.find_last_of("aeiou");
│  ✔ Looks for ANY ONE of the given characters (not the whole word)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "Hello World";
    cout << s.find_first_of("aeiou") << endl; // 1   ('e')
    cout << s.find_last_of("aeiou") << endl;  // 7   ('o')

    // password must have a special character
    string pass = "abc@123";
    if (pass.find_first_of("!@#$%&*") != string::npos)
        cout << "has special char" << endl;   // has special char

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find_first_not_of() | find_last_not_of() ->  s.find_first_not_of(" ");
│                                               s.find_last_not_of(" ");
│  ✔ Finds the first / last char that is NOT in the given set
│  ✔ Classic use: TRIM spaces from both ends
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string input = "    hello world   ";

    size_t start = input.find_first_not_of(" ");
    size_t end   = input.find_last_not_of(" ");
    string trimmed = input.substr(start, end - start + 1);
    cout << "[" << trimmed << "]" << endl;    // [hello world]

    // is it a number? (only digits)
    string pin = "40a1";
    if (pin.find_first_not_of("0123456789") != string::npos)
        cout << "PIN must be digits only" << endl;    // PIN must be digits only

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  reverse()  (<algorithm>) ->  reverse(s.begin(), s.end());
│  ✔ Not a member of string — it comes from <algorithm>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    string name = "I have 4 chocolates";
    reverse(name.begin(), name.end());
    cout << name << endl;                     // setalocohc 4 evah I

    // palindrome check
    string w = "madam";
    string r(w.rbegin(), w.rend());
    cout << (w == r ? "palindrome" : "not palindrome") << endl;  // palindrome

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Loop over chars, upper/lower case
│  ✔ for (char c : s)   → read each char
│  ✔ for (char& c : s)  → change each char
│  ✔ transform(s.begin(), s.end(), s.begin(), ::toupper);
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

int main() {

    string s = "Hello World";

    int vowels = 0;
    for (char c : s)
        if (string("aeiouAEIOU").contains(c)) vowels++;
    cout << vowels << endl;                   // 3

    for (char& c : s) c = tolower(c);
    cout << s << endl;                        // hello world

    transform(s.begin(), s.end(), s.begin(), ::toupper);
    cout << s << endl;                        // HELLO WORLD

    // case-insensitive email compare
    string e1 = "Ravi@Gmail.com", e2 = "ravi@gmail.COM";
    transform(e1.begin(), e1.end(), e1.begin(), ::tolower);
    transform(e2.begin(), e2.end(), e2.begin(), ::tolower);
    cout << boolalpha << (e1 == e2) << endl;  // true

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Number ↔ string — to_string, stoi, stod ->
│      to_string(42);      // 42    → "42"
│      stoi("42");         // "42"  → 42      (int)
│      stol / stoll        // long / long long
│      stod("3.14");       // "3.14"→ 3.14    (double)
│  ⚠ stoi("abc") throws invalid_argument
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    int qty = 3;
    double price = 49.5;
    string bill = "Qty: " + to_string(qty);
    cout << bill << endl;                     // Qty: 3

    string a = "120", b = "80";
    cout << a + b << endl;                    // 12080  (text join)
    cout << stoi(a) + stoi(b) << endl;        // 200    (number add)

    cout << stod("2.5") * price << endl;      // 123.75

    try {
        stoi("abc");
    } catch (const invalid_argument&) {
        cout << "not a number" << endl;       // not a number
    }

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Split a string — stringstream / getline ->
│      stringstream ss(s);
│      ss >> word;                  // split by spaces
│      getline(ss, part, ',');      // split by any char
│  ✔ Needs #include <sstream>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

int main() {

    // word count of a sentence
    string line = "STL makes C++ easy";
    stringstream ss(line);
    string word;
    int words = 0;
    while (ss >> word) words++;
    cout << words << endl;                    // 4

    // parse a CSV row
    string row = "Neha,24,Pune";
    stringstream cs(row);
    vector<string> parts;
    string part;
    while (getline(cs, part, ',')) parts.push_back(part);
    cout << parts[0] << " | " << parts[1] << " | " << parts[2] << endl;
    // Neha | 24 | Pune

    return 0;
}

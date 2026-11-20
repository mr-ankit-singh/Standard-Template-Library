/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     STRINGS IN C++  (C-style strings)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a string?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A string = a sequence (collection) of characters
 *  ✔ C++ has 2 kinds of strings:
 *        a. C-style string  → char array ending with '\0'   (THIS file)
 *        b. std::string     → smart string class            (05_StdString)
 *  ✔ '\0' (null character) marks the END of a C-string
 *
 *        char s[] = "Hello";
 *
 *        index →  [0]  [1]  [2]  [3]  [4]  [5]
 *               ┌────┬────┬────┬────┬────┬────┐
 *               │ H  │ e  │ l  │ l  │ o  │ \0 │
 *               └────┴────┴────┴────┴────┴────┘
 *        strlen(s) = 5        sizeof(s) = 6  (includes '\0')
 *
 *  ⚠ C-strings have NO size check. If the array is too small,
 *    strcpy/strcat write past the end → crash / security bug.
 *    In modern C++ prefer std::string. Learn C-strings because
 *    old code, C libraries and interviews still use them.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARE  &  INITIALIZE                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   METHOD                                RESULT
 *   ────────────────────────────────────  ──────────────────────────────
 *   char s[] = "Hello";                   size 6 (auto, with '\0')
 *   char s[10] = "Hello";                 size 10, rest are '\0'
 *   char s[] = {'H','i','\0'};            same as "Hi"
 *   const char* p = "Hello";              pointer to a READ-ONLY literal
 *
 *  ⚠ char s[] = {'H','i'};  → NO '\0' → NOT a valid string
 *  ⚠ p[0] = 'J';  on a const char* literal → not allowed
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  <cstring> FUNCTIONS                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   strlen(s)             ─► calculates the length of string.
 *   strcat(d, s)          ─► appends one string at the end of another.
 *   strncat(d, s, n)      ─► appends first n characters of a string at the end
 *                            of another.
 *   strcpy(d, s)          ─► copies a string into another.
 *   strncpy(d, s, n)      ─► copies first n characters of one string into
 *                            another.
 *   strcmp(a, b)          ─► compares two strings.
 *   strncmp(a, b, n)      ─► compares first n characters of two strings.
 *   strchr(s, c)          ─► finds first occurrence of a given character in a
 *                            string.
 *   strrchr(s, c)         ─► finds last occurrence of a given character in a
 *                            string.
 *   strstr(s, sub)        ─► finds first occurrence of a given string in
 *                            another string.
 *   strtok(s, delim)      ─► splits a string into tokens using delimiters.
 *
 *  ✔ "Not found" → strchr / strrchr / strstr return nullptr
 *  ✔ (pointer - s) gives the INDEX of the found place
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  <cctype> CHARACTER HELPERS                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION        TRUE WHEN ...           FUNCTION      DOES
 *   ──────────────  ──────────────────────  ────────────  ──────────────
 *   isalpha(c)      letter a-z / A-Z        toupper(c)    'a' → 'A'
 *   isdigit(c)      digit 0-9               tolower(c)    'A' → 'a'
 *   isalnum(c)      letter or digit
 *   isspace(c)      space, tab, newline
 *   isupper(c)      capital letter
 *   islower(c)      small letter
 *   ispunct(c)      ! , . ? etc.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Declare, print, loop till '\0'
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    char s1[] = "Hello";
    char s2[10] = "Hi";
    char s3[] = {'C', '+', '+', '\0'};
    const char* s4 = "World";

    cout << s1 << endl;                       // Hello
    cout << s2 << endl;                       // Hi
    cout << s3 << endl;                       // C++
    cout << s4 << endl;                       // World

    // walk till the '\0'
    for (int i = 0; s1[i] != '\0'; i++)
        cout << s1[i] << "-";                 // H-e-l-l-o-
    cout << endl;

    s1[0] = 'J';                              // array → can change
    cout << s1 << endl;                       // Jello

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Input — cin vs cin.getline() ->
│      cin >> s;                  // reads ONE word (stops at space)
│      cin.getline(s, size);      // reads the WHOLE line
│  ✔ Run in a terminal and type the input
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    char word[20];
    char line[50];

    cout << "Enter a word : ";
    cin >> word;                              // type: Ram Kumar
    cout << word << endl;                     // Ram   (stops at space)

    cin.ignore(100, '\n');                    // clear rest of the line

    cout << "Enter a line : ";
    cin.getline(line, 50);                    // type: I love C++
    cout << line << endl;                     // I love C++

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strlen()  (and sizeof vs strlen) ->  strlen(s);
│  ✔ Counts characters BEFORE '\0'
│  ✔ sizeof(s) = full array size in bytes (includes '\0' and spare space)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char str[] = "Hello";
    cout << strlen(str) << endl;              // 5
    cout << sizeof(str) << endl;              // 6

    char box[20] = "Hi";
    cout << strlen(box) << endl;              // 2
    cout << sizeof(box) << endl;              // 20

    // password length check
    char password[] = "abc12";
    if (strlen(password) < 8)
        cout << "Password too short" << endl; // Password too short

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strcat() ->  strcat(dest, src);
│  ✔ Joins src at the END of dest
│  ⚠ dest must have enough space for both + '\0'
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char str1[20] = "Hello";
    char str2[] = " World";
    strcat(str1, str2);
    cout << str1 << endl;                     // Hello World

    // build a full name
    char full[30] = "";
    strcat(full, "Rahul");
    strcat(full, " ");
    strcat(full, "Sharma");
    cout << full << endl;                     // Rahul Sharma

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strncat() ->  strncat(dest, src, n);
│  ✔ Joins only the FIRST n characters of src
│  ✔ Always adds '\0' at the end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char str1[20] = "Hello";
    char str2[] = " World";
    strncat(str1, str2, 3);                   // only " Wo"
    cout << str1 << endl;                     // Hello Wo

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strcpy() ->  strcpy(dest, src);
│  ✔ Copies src into dest (with '\0'), old content is replaced
│  ✔ You can NOT write  dest = src;  for char arrays → use strcpy
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char src[] = "Hello World";
    char dest[20];
    strcpy(dest, src);
    cout << dest << endl;                     // Hello World

    strcpy(dest, "Bye");                      // overwrite
    cout << dest << endl;                     // Bye

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strncpy() ->  strncpy(dest, src, n);
│  ✔ Copies only the first n characters
│  ⚠ Does NOT add '\0' if src is longer than n → add it yourself
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char src[] = "Hello World";
    char dest[20];
    strncpy(dest, src, 5);
    dest[5] = '\0';                           // add end marker manually
    cout << dest << endl;                     // Hello

    // short code from a long product id
    char id[] = "IND-2026-00045";
    char country[4];
    strncpy(country, id, 3);
    country[3] = '\0';
    cout << country << endl;                  // IND

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strcmp() ->  strcmp(a, b);
│  ✔ Compares letter by letter (dictionary order)
│        0         → equal
│        negative  → a comes BEFORE b
│        positive  → a comes AFTER b
│  ⚠ a == b compares ADDRESSES, not text → always use strcmp
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char str1[] = "apple";
    char str2[] = "apple";
    char str3[] = "banana";

    cout << strcmp(str1, str2) << endl;       // 0         (equal)
    cout << strcmp(str1, str3) << endl;       // negative  (apple < banana)
    cout << strcmp(str3, str1) << endl;       // positive  (banana > apple)

    // simple login check
    char input[] = "admin";
    if (strcmp(input, "admin") == 0)
        cout << "Welcome admin" << endl;      // Welcome admin

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strncmp() ->  strncmp(a, b, n);
│  ✔ Compares only the FIRST n characters
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char str1[] = "apple";
    char str2[] = "apricot";
    cout << strncmp(str1, str2, 2) << endl;   // 0         ("ap" == "ap")
    cout << strncmp(str1, str2, 3) << endl;   // negative  ("app" < "apr")

    // check phone number prefix
    char phone[] = "+91-9876543210";
    if (strncmp(phone, "+91", 3) == 0)
        cout << "Indian number" << endl;      // Indian number

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strchr() ->  char* p = strchr(s, ch);
│  ✔ Finds the FIRST place of ch → returns pointer (or nullptr)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char str[] = "Hello World";
    char* ptr = strchr(str, 'o');
    if (ptr) {
        cout << ptr - str << endl;            // 4        (index)
        cout << ptr << endl;                  // o World  (rest of string)
    }

    // get the domain from an email
    char email[] = "ravi@gmail.com";
    char* at = strchr(email, '@');
    if (at) cout << at + 1 << endl;           // gmail.com

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strrchr() ->  char* p = strrchr(s, ch);
│  ✔ Finds the LAST place of ch (r = reverse)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char str[] = "Hello World";
    char* ptr = strrchr(str, 'o');
    if (ptr) {
        cout << ptr - str << endl;            // 7
        cout << ptr << endl;                  // orld
    }

    // file extension
    char file[] = "report.final.pdf";
    char* dot = strrchr(file, '.');
    if (dot) cout << dot + 1 << endl;         // pdf

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strstr() ->  char* p = strstr(s, sub);
│  ✔ Finds the first place where sub appears inside s
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char str[] = "Hello World";
    char* ptr = strstr(str, "World");
    if (ptr) {
        cout << ptr - str << endl;            // 6
        cout << ptr << endl;                  // World
    }

    // simple bad-word filter
    char comment[] = "this is spam content";
    if (strstr(comment, "spam") != nullptr)
        cout << "Comment blocked" << endl;    // Comment blocked

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  strtok() ->  char* t = strtok(s, ",");      // first piece
│               t = strtok(nullptr, ",");      // next pieces
│  ✔ Splits a string by delimiter characters
│  ⚠ It CHANGES the original string (puts '\0' at the commas)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    // one line of a CSV file: name,age,city
    char row[] = "Neha,24,Pune";

    char* token = strtok(row, ",");
    while (token != nullptr) {
        cout << token << endl;                // Neha / 24 / Pune
        token = strtok(nullptr, ",");
    }

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  <cctype> — isalpha, isdigit, toupper, tolower ... ->
│      isdigit(c);   toupper(c);   ...
│  ✔ Work on ONE character at a time
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cctype>
using namespace std;

int main() {

    char text[] = "Hello C++ 2026!";
    int letters = 0, digits = 0, spaces = 0, others = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i]))      letters++;
        else if (isdigit(text[i])) digits++;
        else if (isspace(text[i])) spaces++;
        else                       others++;
    }
    cout << letters << " " << digits << " "
         << spaces << " " << others << endl;  // 6 4 2 3

    // make it UPPER CASE
    for (int i = 0; text[i] != '\0'; i++)
        text[i] = toupper(text[i]);
    cout << text << endl;                     // HELLO C++ 2026!

    return 0;
}

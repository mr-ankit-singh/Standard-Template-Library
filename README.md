# 📦 C++ STL Notes

**Standard Template Library — complete notes with runnable examples**

Easy-English (with a little Hinglish) notes on every STL container, iterator,
functor and algorithm. Each method is explained in a box (what it does,
syntax, parameters, return value, complexity) and followed by a small program
you can run on its own. Most examples are real-world: shopping carts, chat
apps, leaderboards, bank balances, train timetables and so on.

---

## 📁 Folder Structure

```
Standard Template Library/
│
├── 📂 Containers/                 26 files
│   ├── 01_Introduction.cpp        what STL is, container types, iterators
│   ├── 02_Array.cpp               std::array
│   ├── 03_Vector.cpp              std::vector
│   ├── 04_String.cpp              C-style strings + <cstring>
│   ├── 05_StdString.cpp           std::string
│   ├── 06_ForwardList.cpp         std::forward_list
│   ├── 07_List.cpp                std::list
│   ├── 08_Stack.cpp               std::stack
│   ├── 09_Queue.cpp               std::queue
│   ├── 10_Deque.cpp               std::deque
│   ├── 11_PriorityQueue.cpp       std::priority_queue
│   ├── 12_Set.cpp                 std::set
│   ├── 13_Map.cpp                 std::map
│   ├── 14_Pair.cpp                std::pair
│   ├── 15_InplaceVector.cpp       std::inplace_vector     (C++26)
│   ├── 16_Hive.cpp                std::hive               (C++26)
│   ├── 17_Multiset.cpp            std::multiset
│   ├── 18_Multimap.cpp            std::multimap
│   ├── 19_UnorderedSet.cpp        std::unordered_set
│   ├── 20_UnorderedMultiset.cpp   std::unordered_multiset
│   ├── 21_UnorderedMap.cpp        std::unordered_map
│   ├── 22_UnorderedMultimap.cpp   std::unordered_multimap
│   ├── 23_FlatSet.cpp             std::flat_set           (C++23)
│   ├── 24_FlatMultiset.cpp        std::flat_multiset      (C++23)
│   ├── 25_FlatMap.cpp             std::flat_map           (C++23)
│   └── 26_FlatMultimap.cpp        std::flat_multimap      (C++23)
│
├── 📂 Iterators/
│   └── Iterators.cpp              types, begin/end, advance/next/prev,
│                                  inserters, stream iterators, invalidation
│
├── 📂 Functors/
│   └── Functors.cpp               function objects, STL functors,
│                                  std::function, not_fn, bind_front
│
├── 📂 Algorithms/                 18 files
│   ├── 00_Introduction.cpp        tree of ALL algorithms + must-know list
│   ├── 01_Searching.cpp           find, search, binary_search, lower_bound …
│   ├── 02_Sorting.cpp             sort, stable_sort, partial_sort, nth_element
│   ├── 03_ModifyingSequence.cpp   copy, move, fill, generate, transform …
│   ├── 04_RemoveErase.cpp         remove, unique, erase-remove, std::erase
│   ├── 05_Rearrangement.cpp       reverse, rotate, shift_left/right
│   ├── 06_Partitioning.cpp        partition, stable_partition …
│   ├── 07_MinMax.cpp              min, max, clamp, min/max_element
│   ├── 08_Comparison.cpp          equal, mismatch, lexicographical_compare,
│   │                              all_of / any_of / none_of
│   ├── 09_Merging.cpp             merge, inplace_merge
│   ├── 10_SetOperations.cpp       set_union, set_intersection … includes
│   ├── 11_Heap.cpp                make_heap, push_heap, pop_heap, sort_heap
│   ├── 12_Permutation.cpp         next/prev_permutation, is_permutation
│   ├── 13_Numeric.cpp             accumulate, reduce, partial_sum, scans,
│   │                              iota, gcd, lcm, midpoint
│   ├── 14_Counting.cpp            count, count_if, distance
│   ├── 15_ApplyFunction.cpp       for_each, for_each_n
│   ├── 16_Randomization.cpp       shuffle, sample
│   └── 17_Ranges.cpp              C++20/23 std::ranges + views
│
├── 📂 Utilities/
│   ├── 01_Bitset.cpp              std::bitset
│   ├── 02_Tuple.cpp               std::tuple
│   ├── 03_Optional.cpp            std::optional           (C++17)
│   └── 04_StringView.cpp          std::string_view        (C++17)
│
├── PracticeQuestion.cpp           50 practice questions (easy → hard)
└── README.md
```

---

## 🧭 Suggested Learning Order

1. **Containers 01 → 14**: the everyday containers (vector, string, map, set …)
2. **Iterators**: how algorithms "walk" through containers
3. **Functors**: comparators and custom operations
4. **Algorithms 00 → 17**: start with `00_Introduction.cpp` for the full map
5. **Containers 15 → 26**: multi / unordered / flat / C++26 containers
6. **Utilities**: bitset, tuple, optional, string_view
7. **PracticeQuestion.cpp**: test yourself

For DSA / interviews, focus on the ⭐ "Must know" list in
`Algorithms/00_Introduction.cpp`.

---

## 📖 How Each File Is Organised

Every file starts with a header that explains the topic, shows a diagram and
lists **all functions** by category:

```
 *   ACCESS
 *   ──────
 *   at(i)                 ─► access specified element with bounds checking.
 *   front()               ─► access the first element.
```

Then every method gets its own box, followed by a **complete program**:

```cpp
/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  find() ->  find(first, last, value);
│  ✔ Definition : Given range mein kisi specific value ka first occurrence
│                 search karta hai.
│  ✔ Parameters : first, last → range,  value → what to search
│  ✔ Returns    : iterator to the match, or last if not found
│  ✔ Complexity : O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
...
    cout << *it << endl;                      // 30   ← expected output
```

* `┌── Syntax` boxes explain one method; `┌── Example` boxes show a topic or
  a real-world use case.
* The expected output is written as a comment **next to each `cout`**.
* ✔ = key point,  ⚠ = common mistake.

---

## ▶️ How to Run

A file has **many `main()` functions** (one per block), so you can't compile
the whole file at once.

**VS Code + Code Runner**
1. Select one block, from `#include` down to the end of its `main()`
2. Press **Ctrl + Alt + N**

**Terminal**: copy one block into its own file, then:

```bash
g++ -std=c++26 -Wall program.cpp -o program
./program
```

### Compiler version

| Feature used                                        | Needs                     |
|-----------------------------------------------------|---------------------------|
| Most files                                          | C++17 / C++20             |
| `contains`, `push_range`, `flat_map`, `flat_set`, `ranges::fold_left` … | C++23     |
| `inplace_vector`                                    | C++26 (g++ 16+)           |
| `hive`                                              | C++26, not in g++ yet     |

* All examples were tested with **g++ 16.2 (`-std=c++26`)**.
* Set Code Runner's C++ command to use `-std=c++26` (or `-std=c++23`),
  otherwise the newer blocks won't compile.
* `16_Hive.cpp` compiles everywhere: its programs print a "not available"
  message until your compiler ships `<hive>`.
* Outputs marked *(g++)* (capacity growth, `max_size`, random shuffle with a
  fixed seed) can differ on other compilers.

---

## 📝 Practice

`PracticeQuestion.cpp` has **50 questions**: 15 easy, 20 medium and 15 hard.
They cover vector, list, stack, queue, priority_queue, pair, map, set,
unordered_map, iterators, functors and algorithms. Solve each one below its
question comment.

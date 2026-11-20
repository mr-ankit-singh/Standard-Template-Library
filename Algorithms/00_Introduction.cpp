/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      C++ STL ALGORITHMS — INTRODUCTION                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is an STL algorithm?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A READY-MADE function that does common work on a range of data:
 *        search, sort, count, copy, remove, reverse, sum ...
 *  ✔ Works on ANY container through ITERATORS (vector, array, list, deque,
 *    even plain C-arrays) — one sort() for all
 *  ✔ Faster and safer than writing your own loops
 *
 *  Headers:
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <algorithm>    → almost all algorithms
 *        #include <numeric>      → accumulate, reduce, partial_sum, iota ...
 *        #include <random>       → random engine for shuffle / sample
 *        #include <ranges>       → C++20 ranges versions
 *
 *  The RANGE  [first, last)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Every algorithm takes a range: first = start, last = one AFTER the end
 *
 *        vector<int> v = {10, 20, 30, 40, 50};
 *
 *               ┌────┬────┬────┬────┬────┐
 *               │ 10 │ 20 │ 30 │ 40 │ 50 │
 *               └────┴────┴────┴────┴────┘
 *                 ▲                         ▲
 *             v.begin()                  v.end()     (not included)
 *
 *  ✔ Part of a container:  sort(v.begin(), v.begin() + 3)  → first 3 only
 *  ✔ "Not found" is reported by returning  last
 *
 *  How to read the boxes in every file
 *  ────────────────────────────────────────────────────────────────────────────
 *        │  find() ->  find(first, last, value);       ← name -> syntax
 *        │  ✔ Definition : what it does
 *        │  ✔ Parameters : what you pass
 *        │  ✔ Returns    : what you get back
 *        │  ✔ Complexity : how fast  (N = number of elements)
 *        │  ⚠ ...          common mistakes
 *
 *  Words you will see
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ predicate   → returns bool          [](int x) { return x > 5; }
 *  ✔ comparator  → "a comes before b"?   [](int a, int b) { return a < b; }
 *  ✔ unary op    → 1 value → new value   [](int x) { return x * 2; }
 *  ✔ out / dest  → iterator where results are written
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL ALGORITHMS — TREE                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   C++ STL ALGORITHMS
 *   │
 *   ├── 1. SEARCHING
 *   │   ├── find()
 *   │   ├── find_if()
 *   │   ├── find_if_not()
 *   │   ├── find_end()
 *   │   ├── find_first_of()
 *   │   ├── search()
 *   │   ├── search_n()
 *   │   ├── adjacent_find()
 *   │   └── Binary Search  ⭐ sorted range only
 *   │       ├── binary_search()
 *   │       ├── lower_bound()
 *   │       ├── upper_bound()
 *   │       └── equal_range()
 *   │
 *   ├── 2. SORTING
 *   │   ├── sort()
 *   │   ├── stable_sort()
 *   │   ├── partial_sort()
 *   │   ├── partial_sort_copy()
 *   │   ├── nth_element()
 *   │   ├── is_sorted()
 *   │   └── is_sorted_until()
 *   │
 *   ├── 3. MODIFYING SEQUENCE
 *   │   ├── copy()
 *   │   ├── copy_if()
 *   │   ├── copy_n()
 *   │   ├── copy_backward()
 *   │   ├── move()
 *   │   ├── move_backward()
 *   │   ├── fill()
 *   │   ├── fill_n()
 *   │   ├── generate()
 *   │   ├── generate_n()
 *   │   ├── transform()
 *   │   ├── replace()
 *   │   ├── replace_if()
 *   │   ├── replace_copy()
 *   │   ├── replace_copy_if()
 *   │   ├── swap()
 *   │   ├── iter_swap()
 *   │   └── swap_ranges()
 *   │
 *   ├── 4. REMOVE / ERASE
 *   │   ├── remove()
 *   │   ├── remove_if()
 *   │   ├── remove_copy()
 *   │   ├── remove_copy_if()
 *   │   ├── unique()
 *   │   ├── unique_copy()
 *   │   ├── erase-remove idiom
 *   │   └── std::erase() / std::erase_if()
 *   │
 *   ├── 5. REARRANGEMENT
 *   │   ├── reverse()
 *   │   ├── reverse_copy()
 *   │   ├── rotate()
 *   │   ├── rotate_copy()
 *   │   ├── shift_left()
 *   │   └── shift_right()
 *   │
 *   ├── 6. PARTITIONING
 *   │   ├── partition()
 *   │   ├── stable_partition()
 *   │   ├── partition_copy()
 *   │   ├── partition_point()
 *   │   └── is_partitioned()
 *   │
 *   ├── 7. MINIMUM / MAXIMUM
 *   │   ├── min()
 *   │   ├── max()
 *   │   ├── minmax()
 *   │   ├── min_element()
 *   │   ├── max_element()
 *   │   ├── minmax_element()
 *   │   └── clamp()
 *   │
 *   ├── 8. COMPARISON / CHECKING
 *   │   ├── equal()
 *   │   ├── mismatch()
 *   │   ├── lexicographical_compare()
 *   │   ├── lexicographical_compare_three_way()
 *   │   ├── all_of()
 *   │   ├── any_of()
 *   │   └── none_of()
 *   │
 *   ├── 9. MERGING
 *   │   ├── merge()
 *   │   └── inplace_merge()
 *   │
 *   ├── 10. SET OPERATIONS
 *   │   ├── set_union()
 *   │   ├── set_intersection()
 *   │   ├── set_difference()
 *   │   ├── set_symmetric_difference()
 *   │   └── includes()
 *   │
 *   ├── 11. HEAP
 *   │   ├── make_heap()
 *   │   ├── push_heap()
 *   │   ├── pop_heap()
 *   │   ├── sort_heap()
 *   │   ├── is_heap()
 *   │   └── is_heap_until()
 *   │
 *   ├── 12. PERMUTATION
 *   │   ├── next_permutation()
 *   │   ├── prev_permutation()
 *   │   └── is_permutation()
 *   │
 *   ├── 13. NUMERIC
 *   │   ├── accumulate()
 *   │   ├── reduce()
 *   │   ├── inner_product()
 *   │   ├── transform_reduce()
 *   │   ├── partial_sum()
 *   │   ├── inclusive_scan()
 *   │   ├── exclusive_scan()
 *   │   ├── transform_inclusive_scan()
 *   │   ├── transform_exclusive_scan()
 *   │   ├── adjacent_difference()
 *   │   ├── iota()
 *   │   ├── gcd()
 *   │   └── lcm()
 *   │
 *   ├── 14. COUNTING
 *   │   ├── count()
 *   │   ├── count_if()
 *   │   └── distance()
 *   │
 *   ├── 15. APPLY FUNCTION
 *   │   ├── for_each()
 *   │   └── for_each_n()
 *   │
 *   ├── 16. RANDOMIZATION
 *   │   ├── shuffle()
 *   │   └── sample()
 *   │
 *   └── 17. C++20 RANGES
 *       ├── ranges::find()
 *       ├── ranges::sort()
 *       ├── ranges::reverse()
 *       ├── ranges::count()
 *       ├── ranges::min() / max()
 *       ├── ranges::binary_search()
 *       ├── ranges::lower_bound() / upper_bound()
 *       ├── ranges::partition()
 *       ├── ranges::unique()
 *       └── views::filter / transform / take / reverse
 *
 *  ✔ Roadmap topics that repeated the same algorithms ("Equal Range",
 *    "Copy / Move", "Cleaning", "Bounds & Order") are covered ONCE above.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  🚨 MUST KNOW FOR DSA  ⭐⭐⭐                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   sort()  reverse()  find()  find_if()  count()  count_if()
 *   min_element()  max_element()  accumulate()  nth_element()
 *   binary_search()  lower_bound()  upper_bound()  equal_range()
 *   unique()  remove()  transform()  rotate()  partition()
 *   next_permutation()  merge()  set_union()  set_intersection()
 *   make_heap()  push_heap()  pop_heap()  sort_heap()
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  COMPLEXITY CHEAT SHEET                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   O(log N)      binary_search, lower_bound, upper_bound, equal_range,
 *                 push_heap, pop_heap
 *   O(N)          find, count, copy, fill, transform, remove, unique,
 *                 reverse, rotate, partition, merge, accumulate,
 *                 min_element, nth_element (average)
 *   O(N log N)    sort, stable_sort, partial_sort, sort_heap
 *   O(N × M)      search, find_end (pattern of size M)
 *
 *  ⚠ Binary search, merge and set operations need a SORTED range —
 *    on unsorted data they give WRONG answers (no error!)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Algorithms in action — one container, many tools
│  ✔ Same pattern every time:  algorithm(first, last, ...)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

int main() {

    vector<int> marks = {72, 95, 60, 88, 72, 50};

    sort(marks.begin(), marks.end());
    for (int m : marks) cout << m << " ";     // 50 60 72 72 88 95
    cout << endl;

    cout << count(marks.begin(), marks.end(), 72) << endl;    // 2
    cout << *max_element(marks.begin(), marks.end()) << endl; // 95
    cout << accumulate(marks.begin(), marks.end(), 0) << endl;// 437
    cout << binary_search(marks.begin(), marks.end(), 88) << endl;    // 1

    auto it = find_if(marks.begin(), marks.end(),
                      [](int m) { return m >= 80; });
    cout << "First 80+ : " << *it << endl;    // First 80+ : 88

    return 0;
}

# CPP_PROGRAMMING

C++ practice programs for DSA fundamentals.

## Programs

| File | Description |
|------|-------------|
| `matrix_multiplication.cpp` | Multiplies two matrices with dimension validation (O(n³) triple loop) |
| `sort_numbers.cpp` | Reads N integers from stdin and sorts them using `std::sort` |

## Build & Run

Requires a C++ compiler such as `g++`.

```bash
# Matrix multiplication
g++ -std=c++17 -Wall -o matrix_multiplication matrix_multiplication.cpp
./matrix_multiplication

# Sort numbers
g++ -std=c++17 -Wall -o sort_numbers sort_numbers.cpp
./sort_numbers
```

## Example Output

**matrix_multiplication.cpp**
```
Resultant matrix C:
38 58
59 91
```

**sort_numbers.cpp**
```
Enter number of elements: 5
Enter 5 numbers: 9 2 7 1 5
Sorted: 1 2 5 7 9
```

## Daily C++ practice: November 18–December 10, 2026

Each program below is a standalone C++17 example. Compile and run any one:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic daily_cpp/0687_prefix_sums_subarray_sum_equals_k.cpp -o /tmp/cpp_practice
/tmp/cpp_practice
```

| Practice date | Program | Topic |
|---------------|---------|-------|
| 2026-11-18 | [0687_prefix_sums_subarray_sum_equals_k.cpp](daily_cpp/0687_prefix_sums_subarray_sum_equals_k.cpp) | Prefix sums: subarray sum equals k |
| 2026-11-19 | [0688_sliding_window_longest_unique_substring.cpp](daily_cpp/0688_sliding_window_longest_unique_substring.cpp) | Sliding window: longest unique substring |
| 2026-11-20 | [0689_arrays_product_except_self.cpp](daily_cpp/0689_arrays_product_except_self.cpp) | Arrays: product except self |
| 2026-11-21 | [0690_intervals_merge_overlaps.cpp](daily_cpp/0690_intervals_merge_overlaps.cpp) | Intervals: merge overlapping ranges |
| 2026-11-22 | [0691_binary_search_lower_and_upper_bounds.cpp](daily_cpp/0691_binary_search_lower_and_upper_bounds.cpp) | Binary search: lower and upper bounds |
| 2026-11-23 | [0692_heaps_top_k_frequent_elements.cpp](daily_cpp/0692_heaps_top_k_frequent_elements.cpp) | Heaps: top k frequent elements |
| 2026-11-24 | [0693_heap_merge_k_sorted_arrays.cpp](daily_cpp/0693_heap_merge_k_sorted_arrays.cpp) | Heaps: merge k sorted arrays |
| 2026-11-25 | [0694_strings_kmp_pattern_search.cpp](daily_cpp/0694_strings_kmp_pattern_search.cpp) | Strings: KMP pattern matching |
| 2026-11-26 | [0695_strings_longest_palindromic_substring.cpp](daily_cpp/0695_strings_longest_palindromic_substring.cpp) | Strings: longest palindromic substring |
| 2026-11-27 | [0696_dynamic_programming_longest_common_subsequence.cpp](daily_cpp/0696_dynamic_programming_longest_common_subsequence.cpp) | Dynamic programming: longest common subsequence |
| 2026-11-28 | [0697_dynamic_programming_edit_distance.cpp](daily_cpp/0697_dynamic_programming_edit_distance.cpp) | Dynamic programming: edit distance |
| 2026-11-29 | [0698_dynamic_programming_zero_one_knapsack.cpp](daily_cpp/0698_dynamic_programming_zero_one_knapsack.cpp) | Dynamic programming: 0/1 knapsack |
| 2026-11-30 | [0699_dynamic_programming_matrix_chain_multiplication.cpp](daily_cpp/0699_dynamic_programming_matrix_chain_multiplication.cpp) | Dynamic programming: matrix chain multiplication |
| 2026-12-01 | [0700_graphs_dijkstra_shortest_paths.cpp](daily_cpp/0700_graphs_dijkstra_shortest_paths.cpp) | Graphs: Dijkstra shortest paths |
| 2026-12-02 | [0701_graphs_topological_sort.cpp](daily_cpp/0701_graphs_topological_sort.cpp) | Graphs: topological sorting |
| 2026-12-03 | [0702_graphs_disjoint_set_union.cpp](daily_cpp/0702_graphs_disjoint_set_union.cpp) | Graphs: disjoint set union |
| 2026-12-04 | [0703_graphs_kruskal_minimum_spanning_forest.cpp](daily_cpp/0703_graphs_kruskal_minimum_spanning_forest.cpp) | Graphs: Kruskal minimum spanning forest |
| 2026-12-05 | [0704_trees_binary_search_tree_validation.cpp](daily_cpp/0704_trees_binary_search_tree_validation.cpp) | Trees: binary search tree validation |
| 2026-12-06 | [0705_range_queries_fenwick_tree.cpp](daily_cpp/0705_range_queries_fenwick_tree.cpp) | Range queries: Fenwick tree |
| 2026-12-07 | [0706_range_queries_segment_tree_minimum.cpp](daily_cpp/0706_range_queries_segment_tree_minimum.cpp) | Range queries: minimum segment tree |
| 2026-12-08 | [0707_number_theory_modular_exponentiation.cpp](daily_cpp/0707_number_theory_modular_exponentiation.cpp) | Number theory: modular exponentiation |
| 2026-12-09 | [0708_backtracking_n_queens.cpp](daily_cpp/0708_backtracking_n_queens.cpp) | Backtracking: N-queens |
| 2026-12-10 | [0709_backtracking_sudoku_solver.cpp](daily_cpp/0709_backtracking_sudoku_solver.cpp) | Backtracking: Sudoku solver |

# Hashing DSA Problems for FAANG and Microsoft

Problems are grouped by pattern. Hashing questions repeat a small set of techniques, so learning the pattern matters more than memorizing each problem.

**Legend:** E = Easy, M = Medium, H = Hard. **Bold** = commonly reported in interviews. 🔒 = LeetCode Premium. ⬜ = to do, ✅ = done.

---

## Table of Contents

1. [Lookup and Complement](#1-lookup-and-complement-the-basic-pattern)
2. [Grouping by a Canonical Key](#2-grouping-by-a-canonical-key)
3. [Prefix Sum plus Hash Map](#3-prefix-sum-plus-hash-map-very-common-at-faang)
4. [Sliding Window plus Hash Map](#4-sliding-window-plus-hash-map)
5. [Set-Based Problems and Cycle Detection](#5-set-based-problems-and-cycle-detection)
6. [Frequency plus Heap or Bucket Sort](#6-frequency-plus-heap-or-bucket-sort)
7. [Design Problems](#7-design-problems-amazon-and-microsoft-favorites)
8. [Counting Pairs and Tuples](#8-counting-pairs-and-tuples)
9. [String Hashing and Rabin-Karp](#9-string-hashing-and-rabin-karp)
10. [Graph and Clone Problems That Use a Map](#10-graph-and-clone-problems-that-use-a-map)
11. [Array-as-Hash and Alternatives to Hashing](#11-array-as-hash-and-alternatives-to-hashing)

- [Pattern Recognition Cheat Sheet](#pattern-recognition-cheat-sheet)
- [Company Focus (community-reported)](#company-focus-community-reported)
- [Top 15 to Do First (in solving order)](#top-15-to-do-first-in-solving-order)
- [Templates to Memorize](#templates-to-memorize)
- [Common Pitfalls](#common-pitfalls)
- [Interview Follow-ups to Prepare For](#interview-follow-ups-to-prepare-for)

---

## 1. Lookup and Complement (the basic pattern)

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 1 | **[Two Sum](https://leetcode.com/problems/two-sum/)** | E | Store `value → index`, look up `target - x`. Check before inserting |
| ⬜ | 217 | [Contains Duplicate](https://leetcode.com/problems/contains-duplicate/) | E | HashSet |
| ⬜ | 219 | [Contains Duplicate II](https://leetcode.com/problems/contains-duplicate-ii/) | E | Map of `value → last index` |
| ⬜ | 242 | [Valid Anagram](https://leetcode.com/problems/valid-anagram/) | E | Frequency count (`int[26]` is enough) |
| ⬜ | 383 | [Ransom Note](https://leetcode.com/problems/ransom-note/) | E | Frequency count |
| ⬜ | 771 | [Jewels and Stones](https://leetcode.com/problems/jewels-and-stones/) | E | Set lookup |
| ⬜ | 1207 | [Unique Number of Occurrences](https://leetcode.com/problems/unique-number-of-occurrences/) | E | Count map, then a set of the counts |
| ⬜ | 409 | [Longest Palindrome](https://leetcode.com/problems/longest-palindrome/) | E | Count map, use pairs plus one odd |
| ⬜ | 205 | [Isomorphic Strings](https://leetcode.com/problems/isomorphic-strings/) | E | Two-way mapping |
| ⬜ | 290 | [Word Pattern](https://leetcode.com/problems/word-pattern/) | E | Two-way mapping |
| ⬜ | 349 | [Intersection of Two Arrays](https://leetcode.com/problems/intersection-of-two-arrays/) | E | Set |
| ⬜ | 350 | [Intersection of Two Arrays II](https://leetcode.com/problems/intersection-of-two-arrays-ii/) | E | Count map |
| ⬜ | 1512 | [Number of Good Pairs](https://leetcode.com/problems/number-of-good-pairs/) | E | Count pairs as you go |

## 2. Grouping by a Canonical Key

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 49 | **[Group Anagrams](https://leetcode.com/problems/group-anagrams/)** | M | Key is the sorted string or a 26-count tuple |
| ⬜ | 249 🔒 | [Group Shifted Strings](https://leetcode.com/problems/group-shifted-strings/) | M | Key is the differences between consecutive characters (mod 26) |
| ⬜ | 36 | [Valid Sudoku](https://leetcode.com/problems/valid-sudoku/) | M | Sets for each row, column and box (`box = (r/3)*3 + c/3`) |
| ⬜ | 609 | [Find Duplicate File in System](https://leetcode.com/problems/find-duplicate-file-in-system/) | M | Map of `content → paths` |
| ⬜ | 2352 | [Equal Row and Column Pairs](https://leetcode.com/problems/equal-row-and-column-pairs/) | M | Hash each row as a tuple, compare with columns |

## 3. Prefix Sum plus Hash Map (very common at FAANG)

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 560 | **[Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/)** | M | `count[prefix - k]`, start with `{0: 1}` |
| ⬜ | 523 | [Continuous Subarray Sum](https://leetcode.com/problems/continuous-subarray-sum/) | M | Map of `prefix % k → first index`; length must be at least 2 |
| ⬜ | 974 | [Subarray Sums Divisible by K](https://leetcode.com/problems/subarray-sums-divisible-by-k/) | M | Count of each remainder; normalize negative remainders |
| ⬜ | 1590 | [Make Sum Divisible by P](https://leetcode.com/problems/make-sum-divisible-by-p/) | M | Map of `prefix % p → latest index`, look up `(prefix - total) % p` |
| ⬜ | 525 | **[Contiguous Array](https://leetcode.com/problems/contiguous-array/)** | M | Treat 0 as -1, store the first index of each prefix |
| ⬜ | 325 🔒 | [Maximum Size Subarray Sum Equals k](https://leetcode.com/problems/maximum-size-subarray-sum-equals-k/) | M | Earliest index for each prefix |
| ⬜ | 1248 | [Count Number of Nice Subarrays](https://leetcode.com/problems/count-number-of-nice-subarrays/) | M | Prefix count of odd numbers |
| ⬜ | 930 | [Binary Subarrays With Sum](https://leetcode.com/problems/binary-subarrays-with-sum/) | M | Same as 560 (or `atMost(k) - atMost(k-1)`) |
| ⬜ | 437 | [Path Sum III](https://leetcode.com/problems/path-sum-iii/) | M | Prefix sums on a tree; undo the map entry when backtracking |
| ⬜ | 1074 | [Number of Submatrices That Sum to Target](https://leetcode.com/problems/number-of-submatrices-that-sum-to-target/) | H | 2D version of 560: fix two rows, run 560 on column sums |

## 4. Sliding Window plus Hash Map

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 3 | **[Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/)** | M | Map of `char → last index`, jump `left` forward |
| ⬜ | 438 | [Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/) | M | Fixed window with counts |
| ⬜ | 567 | [Permutation in String](https://leetcode.com/problems/permutation-in-string/) | M | Same as 438 |
| ⬜ | 424 | [Longest Repeating Character Replacement](https://leetcode.com/problems/longest-repeating-character-replacement/) | M | Valid while `window length - max frequency <= k` |
| ⬜ | 340 🔒 | [Longest Substring with At Most K Distinct Characters](https://leetcode.com/problems/longest-substring-with-at-most-k-distinct-characters/) | M | Shrink when the map size exceeds k |
| ⬜ | 904 | [Fruit Into Baskets](https://leetcode.com/problems/fruit-into-baskets/) | M | 340 with k = 2 |
| ⬜ | 76 | **[Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/)** | H | Track a `need` map and a `formed` counter |
| ⬜ | 30 | [Substring with Concatenation of All Words](https://leetcode.com/problems/substring-with-concatenation-of-all-words/) | H | Word-level window (all words have equal length) |
| ⬜ | 992 | [Subarrays with K Different Integers](https://leetcode.com/problems/subarrays-with-k-different-integers/) | H | `atMost(K) - atMost(K-1)` |

## 5. Set-Based Problems and Cycle Detection

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 128 | **[Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/)** | M | Only start counting where `x-1` is not in the set, giving O(n) |
| ⬜ | 202 | [Happy Number](https://leetcode.com/problems/happy-number/) | E | Set for cycle detection (Floyd's also works) |
| ⬜ | 141 | [Linked List Cycle](https://leetcode.com/problems/linked-list-cycle/) | E | Set of visited nodes, then improve to Floyd's (O(1) space) |
| ⬜ | 142 | [Linked List Cycle II](https://leetcode.com/problems/linked-list-cycle-ii/) | M | Set version, then improve to Floyd's |
| ⬜ | 287 | [Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/) | M | Set (O(n) space), then Floyd's (O(1) space, array unmodified) |
| ⬜ | 220 | [Contains Duplicate III](https://leetcode.com/problems/contains-duplicate-iii/) | H | Bucket hashing with width `t+1`, or an ordered set |

## 6. Frequency plus Heap or Bucket Sort

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 347 | **[Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/)** | M | Count map plus bucket sort in O(n), or a min-heap of size k |
| ⬜ | 692 | [Top K Frequent Words](https://leetcode.com/problems/top-k-frequent-words/) | M | Count map plus a heap with a custom comparator (frequency, then lexicographic) |
| ⬜ | 451 | [Sort Characters By Frequency](https://leetcode.com/problems/sort-characters-by-frequency/) | M | Bucket sort |
| ⬜ | 387 | [First Unique Character in a String](https://leetcode.com/problems/first-unique-character-in-a-string/) | E | Count map, then a second pass |
| ⬜ | 621 | [Task Scheduler](https://leetcode.com/problems/task-scheduler/) | M | Use the max frequency and how many tasks share it |
| ⬜ | 767 | [Reorganize String](https://leetcode.com/problems/reorganize-string/) | M | Count map plus a max-heap |
| ⬜ | 1636 | [Sort Array by Increasing Frequency](https://leetcode.com/problems/sort-array-by-increasing-frequency/) | E | Count map plus custom sort (ties by value descending) |
| ⬜ | 954 | [Array of Doubled Pairs](https://leetcode.com/problems/array-of-doubled-pairs/) | M | Count map, process keys by increasing absolute value |
| ⬜ | 846 | [Hand of Straights](https://leetcode.com/problems/hand-of-straights/) | M | Count map, start groups from the smallest remaining key |

## 7. Design Problems (Amazon and Microsoft favorites)

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 146 | **[LRU Cache](https://leetcode.com/problems/lru-cache/)** | M | Hash map plus a doubly linked list |
| ⬜ | 460 | **[LFU Cache](https://leetcode.com/problems/lfu-cache/)** | H | `key → node`, `freq → list`, plus tracking the minimum frequency |
| ⬜ | 380 | **[Insert Delete GetRandom O(1)](https://leetcode.com/problems/insert-delete-getrandom-o1/)** | M | Map of `value → index` plus an array; swap with the last element on delete |
| ⬜ | 381 | [Insert Delete GetRandom O(1) - Duplicates allowed](https://leetcode.com/problems/insert-delete-getrandom-o1-duplicates-allowed/) | H | Map of `value → set of indices` |
| ⬜ | 705 | [Design HashSet](https://leetcode.com/problems/design-hashset/) | E | Chaining with buckets |
| ⬜ | 706 | [Design HashMap](https://leetcode.com/problems/design-hashmap/) | E | Chaining with buckets |
| ⬜ | 535 | [Encode and Decode TinyURL](https://leetcode.com/problems/encode-and-decode-tinyurl/) | M | Two maps (or one map plus a counter or random code) |
| ⬜ | 981 | [Time Based Key-Value Store](https://leetcode.com/problems/time-based-key-value-store/) | M | Map of `key → sorted (time, value)` plus binary search |
| ⬜ | 355 | [Design Twitter](https://leetcode.com/problems/design-twitter/) | M | Maps plus a heap merge |
| ⬜ | 1396 | [Design Underground System](https://leetcode.com/problems/design-underground-system/) | M | Two maps (check-ins, route totals) |
| ⬜ | 432 | [All O(1) Data Structure](https://leetcode.com/problems/all-oone-data-structure/) | H | Map plus a doubly linked list of count buckets |
| ⬜ | 359 🔒 | [Logger Rate Limiter](https://leetcode.com/problems/logger-rate-limiter/) | E | Map of `message → next allowed time`; rate-limiter warm-up |

## 8. Counting Pairs and Tuples

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 454 | [4Sum II](https://leetcode.com/problems/4sum-ii/) | M | Store the pair sums of A and B, then look up `-(C+D)` |
| ⬜ | 1010 | [Pairs of Songs With Total Durations Divisible by 60](https://leetcode.com/problems/pairs-of-songs-with-total-durations-divisible-by-60/) | M | Count of each remainder |
| ⬜ | 447 | [Number of Boomerangs](https://leetcode.com/problems/number-of-boomerangs/) | M | For each point, map of squared distances; add `c * (c - 1)` |
| ⬜ | 149 | **[Max Points on a Line](https://leetcode.com/problems/max-points-on-a-line/)** | H | Map of the slope reduced by gcd (avoid floating point) |
| ⬜ | 2001 | [Number of Pairs of Interchangeable Rectangles](https://leetcode.com/problems/number-of-pairs-of-interchangeable-rectangles/) | M | Map of gcd-reduced ratios |

## 9. String Hashing and Rabin-Karp

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 187 | [Repeated DNA Sequences](https://leetcode.com/problems/repeated-dna-sequences/) | M | Set of 10-character windows, or a rolling hash / 2-bit encoding |
| ⬜ | 28 | [Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) | E | Rabin-Karp (KMP is the usual deterministic alternative) |
| ⬜ | 1044 | **[Longest Duplicate Substring](https://leetcode.com/problems/longest-duplicate-substring/)** | H | Binary search on length plus a rolling hash |
| ⬜ | 718 | [Maximum Length of Repeated Subarray](https://leetcode.com/problems/maximum-length-of-repeated-subarray/) | M | DP, or binary search plus hashing |
| ⬜ | 214 | [Shortest Palindrome](https://leetcode.com/problems/shortest-palindrome/) | H | Rolling hash or KMP |
| ⬜ | 1316 | [Distinct Echo Substrings](https://leetcode.com/problems/distinct-echo-substrings/) | H | Rolling hash |

## 10. Graph and Clone Problems That Use a Map

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 133 | [Clone Graph](https://leetcode.com/problems/clone-graph/) | M | Map of `old → new` nodes |
| ⬜ | 138 | **[Copy List with Random Pointer](https://leetcode.com/problems/copy-list-with-random-pointer/)** | M | Map of `old → new` (O(n) space), or interleave the lists (O(1) space) |
| ⬜ | 399 | [Evaluate Division](https://leetcode.com/problems/evaluate-division/) | M | Graph stored as nested maps (BFS/DFS), or weighted union-find |
| ⬜ | 721 | [Accounts Merge](https://leetcode.com/problems/accounts-merge/) | M | Map of `email → id` plus union-find |
| ⬜ | 953 | [Verifying an Alien Dictionary](https://leetcode.com/problems/verifying-an-alien-dictionary/) | E | Map of `char → rank` |

## 11. Array-as-Hash and Alternatives to Hashing

Interviewers often follow up with "can you do it in O(1) extra space?" These problems train that answer. Hashing is the first solution, not always the final one.

| Done | # | Problem | Diff | Key Idea |
|---|---|---|---|---|
| ⬜ | 136 | [Single Number](https://leetcode.com/problems/single-number/) | E | Set or count map, then XOR for O(1) space |
| ⬜ | 169 | [Majority Element](https://leetcode.com/problems/majority-element/) | E | Count map, then Boyer-Moore voting for O(1) space |
| ⬜ | 448 | [Find All Numbers Disappeared in an Array](https://leetcode.com/problems/find-all-numbers-disappeared-in-an-array/) | E | Mark visited indices by negating values |
| ⬜ | 442 | [Find All Duplicates in an Array](https://leetcode.com/problems/find-all-duplicates-in-an-array/) | M | Same index-marking trick |
| ⬜ | 41 | **[First Missing Positive](https://leetcode.com/problems/first-missing-positive/)** | H | Use the array itself as the hash (cyclic placement or index marking) |
| ⬜ | 167 | [Two Sum II - Input Array Is Sorted](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/) | M | Two pointers beat a hash map when the input is sorted |
| ⬜ | 15 | [3Sum](https://leetcode.com/problems/3sum/) | M | Sort plus two pointers; hashing needs messy duplicate handling |
| ⬜ | 18 | [4Sum](https://leetcode.com/problems/4sum/) | M | Sort plus two pointers (hashing is secondary here) |

---

## Pattern Recognition Cheat Sheet

| If the problem says... | Think... |
|---|---|
| "two numbers / pair that sum to target" | Complement lookup in a map |
| "contains duplicate", "seen before", "unique" | HashSet |
| "count occurrences", "same characters", "anagram" | Frequency map or `int[26]` |
| "group together", "same structure" | Canonical key, then `map<key, vector>` |
| "subarray with sum k / divisible by k / equal 0s and 1s" | Prefix sum plus map of prefixes |
| "longest/shortest substring with a character condition" | Sliding window plus counts |
| "consecutive sequence" | HashSet, start only at sequence beginnings |
| "top K / most frequent" | Count map plus heap or bucket sort |
| "O(1) insert, delete, get / random" | Map plus array or linked list |
| "clone / copy with pointers" | Map of `old → new` |
| "sorted input" or "O(1) space" | Two pointers, binary search, or in-place marking instead |

---

## Company Focus (community-reported)

These lists come from candidate reports and are not official. LeetCode's company tags are Premium and change over time, so treat this table as a prioritization hint, not a guarantee.

| Company | Frequently Reported |
|---|---|
| **Microsoft** | LRU Cache, Group Anagrams, Two Sum, Copy List with Random Pointer, First Missing Positive, Longest Substring Without Repeating Characters, Valid Sudoku, Clone Graph |
| **Amazon** | LRU Cache, Top K Frequent Elements, Two Sum, Subarray Sum Equals K, Group Anagrams, Design Underground System, Reorganize String |
| **Google** | Longest Consecutive Sequence, Max Points on a Line, Longest Duplicate Substring, Subarrays with K Different Integers, 4Sum II |
| **Meta** | Subarray Sum Equals K, Minimum Window Substring, Insert Delete GetRandom O(1), Group Shifted Strings, Continuous Subarray Sum, Valid Anagram |
| **Apple / Netflix** | LRU Cache, LFU Cache, Top K Frequent Elements, Time Based Key-Value Store |

---

## Top 15 to Do First (in solving order)

Ordered by prerequisites: pure hashing first, then problems that need sliding window or linked lists. Do not start the "needs first" rows before covering that topic.

| Done | # | Problem | Needs first |
|---|---|---|---|
| ⬜ | 1 | Two Sum | none |
| ⬜ | 49 | Group Anagrams | none |
| ⬜ | 347 | Top K Frequent Elements | basic heap or bucket sort |
| ⬜ | 128 | Longest Consecutive Sequence | none |
| ⬜ | 560 | Subarray Sum Equals K | prefix sums |
| ⬜ | 525 | Contiguous Array | 560 |
| ⬜ | 454 | 4Sum II | none |
| ⬜ | 380 | Insert Delete GetRandom O(1) | none |
| ⬜ | 41 | First Missing Positive (Hard) | comfort with index marking |
| ⬜ | 3 | Longest Substring Without Repeating Characters | sliding window |
| ⬜ | 438 | Find All Anagrams in a String | sliding window |
| ⬜ | 76 | Minimum Window Substring (Hard) | sliding window, 438 |
| ⬜ | 138 | Copy List with Random Pointer | linked lists |
| ⬜ | 146 | LRU Cache | linked lists (doubly) |
| ⬜ | 460 | LFU Cache (Hard) | 146 |

---

## Templates to Memorize

### Prefix Sum + Hash Map (LC 560)

```cpp
int subarraySum(vector<int>& nums, int k) {
    unordered_map<int, int> cnt;   // prefix sum -> occurrences
    cnt[0] = 1;                    // empty prefix
    int pre = 0, ans = 0;
    for (int x : nums) {
        pre += x;
        auto it = cnt.find(pre - k);
        if (it != cnt.end()) ans += it->second;
        cnt[pre]++;
    }
    return ans;
}
```

```python
def subarray_sum(nums, k):
    cnt, pre, ans = {0: 1}, 0, 0
    for x in nums:
        pre += x
        ans += cnt.get(pre - k, 0)
        cnt[pre] = cnt.get(pre, 0) + 1
    return ans
```

### Prefix Remainder (LC 974, handles negative numbers)

```cpp
int subarraysDivByK(vector<int>& nums, int k) {
    vector<int> cnt(k, 0);
    cnt[0] = 1;
    int pre = 0, ans = 0;
    for (int x : nums) {
        pre = ((pre + x) % k + k) % k;   // C++ % can be negative, so normalize
        ans += cnt[pre];
        cnt[pre]++;
    }
    return ans;
}
```

### Longest Consecutive Sequence (LC 128)

```cpp
int longestConsecutive(const vector<int>& nums) {
    unordered_set<int> s(nums.begin(), nums.end());
    int best = 0;
    for (int x : s) {
        if (s.count(x - 1)) continue;          // not the start of a sequence
        int y = x;
        while (s.count(y + 1)) y++;
        best = max(best, y - x + 1);
    }
    return best;
}
```

```python
def longest_consecutive(nums):
    s = set(nums)
    best = 0
    for x in s:
        if x - 1 not in s:
            y = x
            while y + 1 in s:
                y += 1
            best = max(best, y - x + 1)
    return best
```

### Sliding Window with Counts (At Most K Distinct, LC 340)

```cpp
int longestKDistinct(const string& s, int k) {
    unordered_map<char, int> cnt;
    int l = 0, best = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        cnt[s[r]]++;
        while ((int)cnt.size() > k) {
            if (--cnt[s[l]] == 0) cnt.erase(s[l]);   // erase keys that reach 0
            l++;
        }
        best = max(best, r - l + 1);
    }
    return best;
}
```

```python
from collections import defaultdict

def longest_k_distinct(s, k):
    cnt, l, best = defaultdict(int), 0, 0
    for r, c in enumerate(s):
        cnt[c] += 1
        while len(cnt) > k:
            cnt[s[l]] -= 1
            if cnt[s[l]] == 0:
                del cnt[s[l]]
            l += 1
        best = max(best, r - l + 1)
    return best
```

### Map + Array with Swap-Delete (LC 380)

```cpp
class RandomizedSet {
    vector<int> vals;
    unordered_map<int, int> pos;   // value -> index in vals
public:
    bool insert(int v) {
        if (pos.count(v)) return false;
        pos[v] = vals.size();
        vals.push_back(v);
        return true;
    }
    bool remove(int v) {
        auto it = pos.find(v);
        if (it == pos.end()) return false;
        int idx = it->second, last = vals.back();
        vals[idx] = last;          // move last element into the gap
        pos[last] = idx;           // update its index first...
        vals.pop_back();
        pos.erase(v);              // ...then erase v (correct even if v == last)
        return true;
    }
    int getRandom() { return vals[rand() % vals.size()]; }
};
```

---

## Common Pitfalls

1. **`m[key]` inserts a missing key** in C++ (and `defaultdict` does the same in Python). Use `find` / `count` / `in` for read-only checks.
2. **Order is not preserved** in `unordered_map` / `unordered_set`. Use `map`, a sorted vector, or a second pass over the original array when order matters.
3. **Initialize the prefix map with `{0: 1}`** (counting) or `{0: -1}` (longest length). Forgetting it misses subarrays that start at index 0.
4. **Update the map after the lookup** in Two Sum and prefix problems, otherwise an element pairs with itself.
5. **Negative remainders:** C++ and Java `%` can return negative values. Normalize with `((x % k) + k) % k`. Python's `%` is already non-negative.
6. **Erase zero-count keys** in sliding windows that use `map.size()` as the distinct count.
7. **Use `long long`** for prefix sums or products that can overflow `int`.
8. **`pair`/`vector` keys:** `unordered_map<pair<int,int>, T>` does not compile in C++ without a custom hash. Encode the pair as one `long long`, use a custom hash, or use `map`.
9. **Float slopes and ratios:** never hash doubles for geometry. Reduce with gcd and hash the integer pair.
10. **Anti-hash inputs:** on competitive platforms, the default `int` hash can be attacked. Use a randomized hash there.
11. **Do not modify a container while range-iterating it.**

---

## Interview Follow-ups to Prepare For

- **How a hash map works inside:** hash function, bucket index, chaining vs. open addressing, load factor, rehashing, amortized O(1) insert, and the O(n) worst case.
- **Collision handling in real languages:** C++ `unordered_map` (libstdc++) uses separate chaining with a default max load factor of 1.0. Java `HashMap` converts a bucket to a red-black tree when it holds 8 or more entries and the table has at least 64 buckets. Python's `dict` uses open addressing and preserves insertion order (guaranteed since 3.7).
- **Iterator and reference stability:** in C++, a rehash invalidates iterators but not references or pointers to elements.
- **Picking a canonical key:** a sorted string, a count tuple, a gcd-reduced slope, a difference sequence.
- **Hash vs. sort vs. two pointers:** trade-offs between O(1) average time with O(n) space, O(n log n) with O(1) space, and when the input is already sorted.
- **Rolling hash (Rabin-Karp):** polynomial hash, modulus choice, collision probability, and how double hashing or a large modulus (for example 2^61 - 1) reduces it. Know that a match must be verified or accepted with a stated error probability.
- **Hash flooding and security:** why languages randomize hash seeds and how adversarial inputs degrade a table to O(n) per operation.
- **Thread-safe hash maps** (Microsoft and Amazon ask this in design rounds): coarse lock vs. striped locks, Java `ConcurrentHashMap` (CAS plus per-bucket locking), and in C++ a `shared_mutex` around `unordered_map` or a library such as TBB's `concurrent_hash_map`.
- **Hashing at system scale:** consistent hashing for sharding and load balancing, and Bloom filters for approximate membership.

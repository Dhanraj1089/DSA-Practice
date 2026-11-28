# DSA in C++

My data structures and algorithms practice, written in modern C++ (C++17).
Each topic has notes, reusable patterns, and solved problems with complexity analysis.

## Roadmap

| # | Topic | Status |
|---|-------|--------|
| 1 | Arrays and strings | ✅ |
| 2 | Prefix sum and suffix sum | ✅ |
| 3 | **Hashing** (`unordered_map`, `unordered_set`) | 🚧 In progress |
| 4 | Two pointers and sliding window | ⬜ |
| 5 | Binary search | ⬜ |
| 6 | Stack and queue (incl. monotonic stack) | ⬜ |
| 7 | Linked lists | ⬜ |
| 8 | Heaps / priority queue | ⬜ |
| 9 | Trees and BSTs | ⬜ |
| 10 | Graphs (BFS, DFS, topological sort, union-find) | ⬜ |
| 11 | Backtracking | ⬜ |
| 12 | Dynamic programming | ⬜ |
| 13 | Greedy, intervals, tries, bit manipulation | ⬜ |

## Repo structure

```
.
├── README.md
├── 01-arrays-strings/
├── 02-prefix-sum/
├── 03-hashing/
│   ├── notes.md
│   ├── frequency_count.cpp
│   ├── two_sum.cpp
│   └── ...
└── ...
```

Build and run any file:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o out 03-hashing/two_sum.cpp && ./out
```

---

# Hashing notes

## 1. What is hashing?

Hashing stores and retrieves data by **key** in **average O(1)** time, instead of scanning an array in O(n).

```
array = {10, 20, 10, 30, 20, 10}

key -> frequency
10  -> 3
20  -> 2
30  -> 1
```

### How it works internally

1. A **hash function** converts the key into an integer.
2. That integer is mapped to a **bucket** (roughly `hash(key) % bucket_count`).
3. Two keys landing in the same bucket is a **collision**. The GCC/libstdc++ implementation handles this with **separate chaining** (each bucket holds a linked list of nodes).
4. When the **load factor** (`size / bucket_count`) exceeds `max_load_factor()` (default `1.0`), the table **rehashes** into more buckets. That rehash is O(n) but happens rarely, so insertion stays O(1) amortized.

If many keys collide, a bucket degrades into a long chain and operations become O(n). That is the worst case.

## 2. Containers in C++

| Container | Underlying structure | Ordered? | Duplicates? | Typical op cost |
|-----------|---------------------|----------|-------------|-----------------|
| `unordered_map<K,V>` | Hash table | No | Unique keys | O(1) avg, O(n) worst |
| `unordered_set<K>` | Hash table | No | Unique keys | O(1) avg, O(n) worst |
| `map<K,V>` | Red-black tree | Yes (by key) | Unique keys | O(log n) |
| `set<K>` | Red-black tree | Yes | Unique keys | O(log n) |
| `unordered_multimap` / `multiset` | Hash table / tree | varies | Allowed | varies |

> **`map` and `set` are NOT hash-based.** They are balanced trees. Use them when you need sorted order, `lower_bound`, or deterministic iteration. Use the `unordered_` versions for speed when order does not matter.

Also consider a **plain array** as a hash table when the key range is small, for example `int freq[26]` for lowercase letters or `int freq[256]` for any `char`. It is faster than `unordered_map` and has no collisions.

## 3. Core operations

| Operation | Syntax | Notes |
|-----------|--------|-------|
| Insert / overwrite | `m[key] = value;` | Creates the key if absent |
| Insert only if absent | `m.emplace(key, value);` or `m.try_emplace(key, value);` | Does not overwrite |
| Increment | `m[key]++;` | New keys start at `0` (value-initialized) |
| Check existence | `m.count(key)` (returns 0 or 1) or `m.contains(key)` (C++20) | Does **not** insert |
| Find | `auto it = m.find(key); if (it != m.end()) {...}` | `it->first`, `it->second` |
| Erase | `m.erase(key);` | Returns number of elements removed |
| Size / empty / clear | `m.size()`, `m.empty()`, `m.clear()` | |
| Reserve buckets | `m.reserve(n);` | Avoids rehashing when size is known |

## 4. Gotchas

1. **`m[key]` inserts the key if it is missing**, even when you only read it. This silently grows the map and can change `size()`. For read-only checks use `find` or `count`.
2. **Iteration order is unspecified** for `unordered_*`. If a problem or your printed output needs sorted keys, use `map` or copy to a `vector` and sort.
3. **Iterate by reference**: `for (const auto& [key, value] : m)`. Writing `for (auto e : m)` copies every pair.
4. **Do not insert or erase while iterating** with a range-for; it can invalidate iterators. Erase via the iterator returned by `erase(it)`.
5. **Custom keys need a hash.** `unordered_map<pair<int,int>, int>` does not compile out of the box. Use a custom hash, encode the pair into one `long long`, or use `map<pair<int,int>, int>`.
6. **Anti-hash tests exist** on competitive platforms (for example Codeforces). The default hash for `int` in libstdc++ is the identity function, so adversarial inputs can force O(n) operations. Use a randomized hash (for example based on `splitmix64` plus a time-based seed) there.
7. **Do not name a variable `array`** or `map` while `using namespace std;` is active at global scope. It can clash with `std::array` / `std::map`.
8. **Integer overflow**: prefix sums and products often need `long long` as keys.

## 5. Complexity

| Operation | `unordered_map` / `unordered_set` | `map` / `set` |
|-----------|-----------------------------------|---------------|
| Insert | O(1) avg, O(n) worst | O(log n) |
| Search | O(1) avg, O(n) worst | O(log n) |
| Erase | O(1) avg, O(n) worst | O(log n) |
| Iterate all | O(n) | O(n) in sorted order |
| Space | O(n) | O(n) |

Average-case O(1) is what you quote in interviews, but be ready to mention the worst case and why it is rare (good hash function plus bounded load factor).

## 6. Patterns and templates

### Pattern 1: Frequency counting

```cpp
unordered_map<int, int> freq;
for (int x : nums) freq[x]++;
```

For sorted output use `map<int,int>` instead. Typical problems: Valid Anagram, Top K Frequent Elements, Majority Element.

### Pattern 2: Existence / duplicate check (`unordered_set`)

```cpp
bool containsDuplicate(const vector<int>& nums) {
    unordered_set<int> seen;
    for (int x : nums) {
        if (!seen.insert(x).second) return true; // insert fails if already present
    }
    return false;
}
```

### Pattern 3: Complement lookup (Two Sum)

Store what you have seen, and ask "have I already seen the number I need?"

```cpp
vector<int> twoSum(const vector<int>& nums, int target) {
    unordered_map<int, int> seen; // value -> index
    for (int i = 0; i < (int)nums.size(); i++) {
        auto it = seen.find(target - nums[i]);
        if (it != seen.end()) return {it->second, i};
        seen[nums[i]] = i;
    }
    return {};
}
```

Time O(n), space O(n). Check the complement **before** inserting the current element so an element is never paired with itself.

### Pattern 4: First non-repeating element (preserve order with two passes)

A hash map does not remember insertion order, so count first, then scan the original array.

```cpp
int firstNonRepeating(const vector<int>& nums) {
    unordered_map<int, int> freq;
    for (int x : nums) freq[x]++;
    for (int x : nums) if (freq[x] == 1) return x;
    return -1; // none found
}
```

### Pattern 5: Prefix sum + hash map (Subarray Sum Equals K)

If `prefix[j] - prefix[i] == k`, then the subarray `(i, j]` sums to `k`. Store how many times each prefix sum has occurred.

```cpp
int subarraySum(const vector<int>& nums, int k) {
    unordered_map<int, int> count; // prefix sum -> occurrences
    count[0] = 1;                  // empty prefix, handles subarrays starting at index 0
    int prefix = 0, answer = 0;
    for (int x : nums) {
        prefix += x;
        auto it = count.find(prefix - k);
        if (it != count.end()) answer += it->second;
        count[prefix]++;
    }
    return answer;
}
```

Time O(n), space O(n). Works with negative numbers, which is why sliding window does not apply here.

### Pattern 6: Hash set + sequence start (Longest Consecutive Sequence)

Only start counting from numbers that have no left neighbour, so each element is visited O(1) times overall.

```cpp
int longestConsecutive(const vector<int>& nums) {
    unordered_set<int> s(nums.begin(), nums.end());
    int best = 0;
    for (int x : s) {
        if (s.count(x - 1)) continue; // not the start of a sequence
        int cur = x, len = 1;
        while (s.count(cur + 1)) { cur++; len++; }
        best = max(best, len);
    }
    return best;
}
```

### Pattern 7: Group by signature (Group Anagrams)

```cpp
vector<vector<string>> groupAnagrams(vector<string>& strs) {
    unordered_map<string, vector<string>> groups;
    for (const string& s : strs) {
        string key = s;
        sort(key.begin(), key.end());   // signature: sorted characters
        groups[key].push_back(s);
    }
    vector<vector<string>> result;
    for (auto& [key, bucket] : groups) result.push_back(move(bucket));
    return result;
}
```

Time O(n · k log k) for n strings of length k. A 26-count signature gives O(n · k).

### Pattern 8: Sliding window + frequency map

Used when the window state is "which characters and how many" (for example Longest Substring Without Repeating Characters, Minimum Window Substring). Covered in the two-pointers/sliding-window section.

## 7. Practice problems

Solve in this order. Check off as completed and link your solution.

### Level 1: Fundamentals

| Done | Problem | Pattern |
|------|---------|---------|
| ⬜ | Count frequency of elements | Frequency map |
| ⬜ | Find duplicate elements | Frequency map / set |
| ⬜ | First non-repeating element | Two-pass frequency |
| ⬜ | [217. Contains Duplicate](https://leetcode.com/problems/contains-duplicate/) | Set |
| ⬜ | [387. First Unique Character in a String](https://leetcode.com/problems/first-unique-character-in-a-string/) | Frequency array |
| ⬜ | [383. Ransom Note](https://leetcode.com/problems/ransom-note/) | Frequency array |

### Level 2: Interview basics

| Done | Problem | Pattern |
|------|---------|---------|
| ⬜ | [1. Two Sum](https://leetcode.com/problems/two-sum/) | Complement lookup |
| ⬜ | [242. Valid Anagram](https://leetcode.com/problems/valid-anagram/) | Frequency |
| ⬜ | [349. Intersection of Two Arrays](https://leetcode.com/problems/intersection-of-two-arrays/) | Set |
| ⬜ | [350. Intersection of Two Arrays II](https://leetcode.com/problems/intersection-of-two-arrays-ii/) | Frequency |
| ⬜ | [219. Contains Duplicate II](https://leetcode.com/problems/contains-duplicate-ii/) | Map of last index |
| ⬜ | [205. Isomorphic Strings](https://leetcode.com/problems/isomorphic-strings/) | Two-way mapping |
| ⬜ | [169. Majority Element](https://leetcode.com/problems/majority-element/) | Frequency |

### Level 3: Core patterns

| Done | Problem | Pattern |
|------|---------|---------|
| ⬜ | [49. Group Anagrams](https://leetcode.com/problems/group-anagrams/) | Signature grouping |
| ⬜ | [128. Longest Consecutive Sequence](https://leetcode.com/problems/longest-consecutive-sequence/) | Set + sequence start |
| ⬜ | [560. Subarray Sum Equals K](https://leetcode.com/problems/subarray-sum-equals-k/) | Prefix sum + map |
| ⬜ | [347. Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) | Frequency + heap / bucket |
| ⬜ | [36. Valid Sudoku](https://leetcode.com/problems/valid-sudoku/) | Sets per row/col/box |
| ⬜ | [525. Contiguous Array](https://leetcode.com/problems/contiguous-array/) | Prefix balance + map |

### Level 4: Stretch

| Done | Problem | Pattern |
|------|---------|---------|
| ⬜ | [974. Subarray Sums Divisible by K](https://leetcode.com/problems/subarray-sums-divisible-by-k/) | Prefix remainder + map |
| ⬜ | [454. 4Sum II](https://leetcode.com/problems/4sum-ii/) | Meet in the middle |
| ⬜ | [380. Insert Delete GetRandom O(1)](https://leetcode.com/problems/insert-delete-getrandom-o1/) | Map + vector |
| ⬜ | [146. LRU Cache](https://leetcode.com/problems/lru-cache/) | Map + doubly linked list |

Connection to earlier topics: **560** combines the prefix-sum idea from [303. Range Sum Query - Immutable](https://leetcode.com/problems/range-sum-query-immutable/) with a hash map.

## 8. Quick self-check

**Q:** What does `frequency[number]++;` do?
**A:** It increases the count for that key by one. If the key is missing, it is first inserted with value `0`, then incremented to `1`.

**Q:** Why is `map` not a hashing container?
**A:** It is a red-black tree. Operations are O(log n) and keys stay sorted.

**Q:** Why can `m[key]` be dangerous in a read-only check?
**A:** It inserts the key when absent. Use `find` or `count`.

---

## Conventions

- Every solution file states the problem link, approach, time complexity, and space complexity in a header comment.
- Solutions compile with `g++ -std=c++17 -Wall -Wextra` without warnings.
- Prefer `const auto&` in range-for loops and `reserve()` when the size is known.

## License

MIT

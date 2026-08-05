# Heap Data Structure — Revision Notes & Cheat Sheet

This document serves as a high-yield quick reference guide for interviews, competitive programming, and exam revision.

---

## ⚡ Core Concepts & Formulas

### 1. Structure Property
- A **Binary Heap** is represented as a **Complete Binary Tree** (all levels are completely filled except possibly the last level, which is filled from left to right).
- This structure guarantees a height of $\lfloor\log_2 N\rfloor$, ensuring $\mathcal{O}(\log N)$ operations.

### 2. Math Formulas (0-Indexed Array)
For a node located at index $i$:
- $\text{Parent}(i) = \lfloor\frac{i - 1}{2}\rfloor$
- $\text{Left Child}(i) = 2i + 1$
- $\text{Right Child}(i) = 2i + 2$
- **First Leaf Node Index**: $\lfloor\frac{N}{2}\rfloor$ (nodes from index $\lfloor\frac{N}{2}\rfloor$ to $N - 1$ are leaf nodes). This is the starting point for building a heap in $\mathcal{O}(N)$ time.

---

## 📊 Time & Space Complexity

| Operation | Heap (Min/Max) | Unsorted Array | Sorted Array | Balanced BST |
| :--- | :---: | :---: | :---: | :---: |
| **Get Min/Max (Peek)** | $\mathcal{O}(1)$ | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $\mathcal{O}(\log N)$ |
| **Insert** | $\mathcal{O}(\log N)$ | $\mathcal{O}(1)$ | $\mathcal{O}(N)$ | $\mathcal{O}(\log N)$ |
| **Delete Min/Max** | $\mathcal{O}(\log N)$ | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $\mathcal{O}(\log N)$ |
| **Search (Arbitrary)** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | $\mathcal{O}(\log N)$ | $\mathcal{O}(\log N)$ |
| **Build Heap** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $\mathcal{O}(N)$ | $\mathcal{O}(N \log N)$ |

> [!NOTE]
> Building a heap of size $N$ bottom-up using `Heapify` starting from the first non-leaf node ($\lfloor\frac{N}{2}\rfloor - 1$) down to $0$ takes **$\mathcal{O}(N)$ time** (not $\mathcal{O}(N \log N)$) because the work done at lower levels of the tree (where there are more nodes) is very small.

---

## 🛠️ STL equivalents (`<queue>` & `<algorithm>`)

In C++, you rarely need to implement a heap from scratch. Instead, use the Standard Template Library (STL):

### 1. `std::priority_queue`
```cpp
#include <queue>

// 1. Max-Heap (Default)
std::priority_queue<int> max_heap;

// 2. Min-Heap
std::priority_queue<int, std::vector<int>, std::greater<int>> min_heap;

// 3. Custom Comparator (e.g., sort pairs by second element)
auto cmp = [](const pair<int, int>& a, const pair<int, int>& b) {
    return a.second > b.second; // Returns true if a has lower priority than b (Min-Heap style)
};
std::priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> custom_heap(cmp);
```

### 2. Heap Algorithms on Vector (`std::make_heap`, etc.)
```cpp
#include <algorithm>
#include <vector>

std::vector<int> v = {3, 1, 4, 1, 5, 9};

// Convert vector into a Max-Heap in-place - O(N)
std::make_heap(v.begin(), v.end()); 

// Insert element: push to vector, then bubble up in heap - O(log N)
v.push_back(6);
std::push_heap(v.begin(), v.end()); 

// Extract Max: swaps max to back of vector; must pop_back to remove - O(log N)
std::pop_heap(v.begin(), v.end());
int maxValue = v.back();
v.pop_back();
```

---

## 💡 Common Interview Patterns

### Pattern 1: Top $K$ Elements
- **Problem Goal**: Find the $K$ largest or smallest elements in a collection.
- **Rule of Thumb**:
  - To find the $K$ **largest** elements $\rightarrow$ Use a **Min-Heap** of size $K$.
  - To find the $K$ **smallest** elements $\rightarrow$ Use a **Max-Heap** of size $K$.
- **Why?** By keeping the heap size constrained to $K$, each insertion takes $\mathcal{O}(\log K)$ time. If the incoming element is larger than the root of the Min-Heap, pop the root and insert the new element. At the end, the Min-Heap will hold the top $K$ largest elements.
- **Time Complexity**: $\mathcal{O}(N \log K)$.

### Pattern 2: Merge $K$ Sorted Lists
- **Problem Goal**: Merge $K$ sorted streams/arrays into a single sorted list.
- **Approach**: Push the first element of each of the $K$ lists into a Min-Heap. Repeatedly extract the minimum element and insert the next element from the corresponding list.
- **Time Complexity**: $\mathcal{O}(N \log K)$ where $N$ is the total number of elements.

### Pattern 3: Two Heaps (Running Median)
- **Problem Goal**: Find the median of a dynamically growing stream of numbers.
- **Approach**:
  - Keep a **Max-Heap** (left side) to store the smaller half of the numbers.
  - Keep a **Min-Heap** (right side) to store the larger half of the numbers.
  - Balance the heaps so their sizes differ by at most 1.
  - Median is either the root of the larger heap, or the average of the roots of both heaps.

---

## ⚠️ Common Pitfalls & Mistakes

1. **Incorrect Division for Parent**:
   Remember that in integer arithmetic, `(i - 1) / 2` correctly floors. However, be cautious with negative indices if searching outside the bounds of the tree.
2. **Upward vs. Downward Heapify**:
   - **Heapify-up** (used in [`add`](file:///D:/dsa/heap/heap.cpp#L59)): Compares a node with its parent.
   - **Heapify-down** (used in [`Heapify`](file:///D:/dsa/heap/heap.cpp#L42) / [`popMin`](file:///D:/dsa/heap/heap.cpp#L82)): Compares a node with both its children. It is a bug to only compare with one child.
3. **Empty Heap Pops**:
   Ensure you check `currSize == 0` or `.empty()` before calling [`popMin()`](file:///D:/dsa/heap/heap.cpp#L82) to avoid undefined behavior or segmentation faults.
4. **Resizing Overhead**:
   If dynamic array capacity is used (e.g. `vector::push_back`), be mindful of occasional $\mathcal{O}(N)$ reallocations if the capacity is not reserved beforehand.

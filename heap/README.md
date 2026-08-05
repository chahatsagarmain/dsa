# Binary Heap

A **Binary Heap** is a complete binary tree that satisfies the **heap property**. It is a highly efficient, array-based data structure commonly used to implement priority queues.

There are two types of binary heaps:
1. **Min-Heap**: The value of the parent node is less than or equal to the values of its children. The root contains the minimum element.
2. **Max-Heap**: The value of the parent node is greater than or equal to the values of its children. The root contains the maximum element.

Our implementation in [`heap.cpp`](file:///D:/dsa/heap/heap.cpp) focuses on a **Min-Heap**.

---

## 📐 Tree Representation in an Array

A complete binary tree can be represented compactly using a contiguous array/vector without storing child pointers. For any element at index `i` (0-indexed):

- **Parent Index**: `(i - 1) / 2` (using integer division, equivalent to $\lfloor\frac{i - 1}{2}\rfloor$)
- **Left Child Index**: `2 * i + 1`
- **Right Child Index**: `2 * i + 2`

---

## 🛠️ Implementation Details

The C++ implementation is encapsulated within the [`MinHeap`](file:///D:/dsa/heap/heap.cpp#L22) class. Below is a detailed explanation of its core components and operations:

### 1. Structure & Helper Functions
The heap is stored in a `std::vector<int> heap` with a specified maximum capacity. Helper methods are provided to retrieve child indices:
- [`getLeft(i)`](file:///D:/dsa/heap/heap.cpp#L37): Computes and returns the left child index if valid, else returns `-1`.
- [`getRight(i)`](file:///D:/dsa/heap/heap.cpp#L32): Computes and returns the right child index if valid, else returns `-1`.

### 2. Heapify Down (`Heapify`)
The [`Heapify(i)`](file:///D:/dsa/heap/heap.cpp#L42) function restores the heap property recursively starting from index `i` down to the leaves. It compares node `i` with its left and right children, identifies the smallest element, swaps them if necessary, and continues heapifying down the tree.

```cpp
void Heapify(int i){
    int l = getLeft(i);
    int r = getRight(i);
    int smallest = i;

    if(l != -1 && heap[l] < heap[smallest]){
        smallest = l;
    }
    if(r != -1 && heap[r] < heap[smallest]){
        smallest = r;
    }
    if(smallest != i){
        swap(heap[i] , heap[smallest]);
        Heapify(smallest);
    }
}
```

### 3. Insertion (`add`)
To insert a new element:
1. Append the element to the end of the array to maintain the complete binary tree structure.
2. Bubble the element up (heapify-up) by comparing it with its parent and swapping if the parent is greater.
3. Repeat this process until the heap property is restored.

Implemented in [`add(num)`](file:///D:/dsa/heap/heap.cpp#L59):
```cpp
bool add(int num){
    if(this->capacity == this->currSize){
        return 0; // Heap is full
    }

    this->currSize++;
    heap.push_back(num);
    int idx = currSize - 1;

    while(idx > 0 && heap[(idx - 1) / 2] > heap[idx]){
        swap(heap[(idx - 1) / 2] , heap[idx]);
        idx = (idx - 1) / 2;
    }   
    
    return 1;
}
```

### 4. Extract Min (`popMin`)
To remove the minimum element (the root):
1. Swap the root element (`heap[0]`) with the last element of the heap.
2. Remove the last element (which is now the original minimum).
3. Decrement the heap size and call [`Heapify(0)`](file:///D:/dsa/heap/heap.cpp#L42) to restore the heap property from the root.

Implemented in [`popMin()`](file:///D:/dsa/heap/heap.cpp#L82):
```cpp
int popMin(){
    if(this->currSize == 0) return INT_MAX; 
    int root = heap[0];
    swap(heap[0] , heap[this->currSize - 1]);
    heap.pop_back();
    this->currSize--;

    if(currSize) Heapify(0);

    return root;
}
```

---

## 📈 Complexity Analysis

| Operation | Method | Time Complexity | Space Complexity | Description |
| :--- | :--- | :---: | :---: | :--- |
| **Peek Min** | [`getMin()`](file:///D:/dsa/heap/heap.cpp#L76) | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | Simply returns the root element at index 0. |
| **Insert** | [`add(num)`](file:///D:/dsa/heap/heap.cpp#L59) | $\mathcal{O}(\log N)$ | $\mathcal{O}(1)$ | Bubbling up through the tree height (worst-case is path to root). |
| **Extract Min** | [`popMin()`](file:///D:/dsa/heap/heap.cpp#L82) | $\mathcal{O}(\log N)$ | $\mathcal{O}(1)$ | Swapping with last and heapifying down (worst-case is path to leaf). |
| **Heapify** | [`Heapify(i)`](file:///D:/dsa/heap/heap.cpp#L42) | $\mathcal{O}(\log N)$ | $\mathcal{O}(\log N)$ recursion stack | Restores min-heap property downwards. |
| **Build Heap** | *Implicit* | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Bottom-up heap construction for $N$ elements. |

---

## 🧪 Compilation & Verification

The source code includes a `main` function demonstrating the functionality of the heap by adding elements `10` through `0` and extracting them to verify they are returned in sorted ascending order.

### How to Compile & Run
```bash
# Navigate to the heap directory
cd heap

# Compile the code
g++ -O3 heap.cpp -o heap

# Run the executable
./heap
```

### Expected Output
```text
0
1
2
3
4
5
6
7
8
9
10
```

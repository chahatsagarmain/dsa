# Disjoint Set Union (DSU) / Union-Find

Disjoint Set Union (DSU), also known as Union-Find, is a data structure that keeps track of a partition of a set into disjoint (non-overlapping) subsets. It supports two primary operations efficiently:
1. **Find (`getParent`)**: Determine which subset a particular element belongs to. This can be used for determining if two elements are in the same subset.
2. **Union (`unite`)**: Join two subsets into a single subset.

---

## 💡 Optimizations

To achieve near-constant time operations, this implementation employs two standard optimizations:

### 1. Path Compression (`getParent`)
When finding the representative parent of a node, we recursively set the parent of all nodes along the path directly to the representative. This flattens the tree structure so that future queries are extremely fast.

```cpp
int getParent(int node){
    if(parent[node] == node) return node;
    // Compress path by cache/assign parent directly
    return parent[node] = getParent(parent[node]);
}
```

### 2. Union by Size (`unite`)
When merging two sets, we always attach the tree of the smaller set under the root of the larger set. This keeps the height of the trees balanced.

```cpp
void unite(int u , int v){
    int pu = getParent(u) , pv = getParent(v);
    if(pu == pv) return;
    
    // Attach smaller size tree under larger size tree
    if(sizes[pu] >= sizes[pv]){
        sizes[pu] += sizes[pv];
        parent[pv] = parent[pu];
    }
    else{
        sizes[pv] += sizes[pu];
        parent[pu] = parent[pv];
    }
}
```

---

## 📈 Complexity Analysis

- **Time Complexity**: Amortized $\mathcal{O}(\alpha(N))$ for both `getParent` and `unite` operations, where $\alpha$ is the **Inverse Ackermann function** (which grows so slowly that for all practical values of $N$, $\alpha(N) \le 4$).
- **Space Complexity**: $\mathcal{O}(N)$ to store `parent` and `sizes` vectors.

---

## 🧪 Usage Example

A practical demonstration is implemented in the `main` function of `dsu.cpp`:

1. **Initialize** a DSU structure for 5 elements (indices `0` to `4`).
2. Check connectivity between disjoint nodes.
3. Perform union operations (`unite(0, 2)`, `unite(1, 3)`, and `unite(2, 3)`).
4. Verify transitive connectivity (e.g. `0` and `3` become connected because `0` is connected to `2` and `2` is connected to `3` which is connected to `1`).

### How to Compile & Run
```bash
# Compile the code
g++ -O3 dsu.cpp -o dsu

# Execute
./dsu
```

### Expected Output
```text
Initializing DSU with 5 elements (0 to 4)...
Is 0 and 2 connected? No
Is 1 and 3 connected? No

Uniting 0 and 2...
Is 0 and 2 connected now? Yes

Uniting 1 and 3...

Uniting 2 and 3...
Is 0 and 3 connected now? (should be Yes): Yes
Is 0 and 4 connected? (should be No): No
```

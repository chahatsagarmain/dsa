# Kruskal's Algorithm (Minimum Spanning Tree)

Kruskal's algorithm is a greedy algorithm used to find the Minimum Spanning Tree (MST) of a weighted, undirected graph. Unlike Prim's algorithm which grows the MST from a single starting node, Kruskal's algorithm processes all edges in the graph in ascending order of their weights, adding each edge to the MST if it does not form a cycle.

---

## 💡 Algorithm Logic & DSU Integration

1. **Edge Sorting**: 
   - Gather all edges in the graph as tuples of `{weight, u, v}`.
   - Sort the edges in non-decreasing order of their weights.

2. **Initialization**:
   - Initialize a Disjoint Set Union (DSU) structure of size $N$. Each node starts as its own subset/tree.
   - Maintain a running count of edges included in the MST: `edgeCount = 0`.
   - Maintain the total weight `sum = 0`.

3. **Greedy Loop**:
   For each sorted edge `{wt, u, v}`:
   - Check if `u` and `v` are already connected using `dsu.getParent(u) == dsu.getParent(v)`.
   - **Cycle Detection**:
     - If their representative parents are equal, adding this edge would create a cycle. Skip it.
     - If they are in different sets, add the edge to the MST:
       - Perform `dsu.unite(u, v)`.
       - Increment `edgeCount`.
       - Add the edge weight `wt` to `sum`.
   - **Optimization**: If `edgeCount == N - 1`, we have successfully connected all $N$ nodes in the tree. We can break early.

---

## 📈 Complexity Analysis

- **Time Complexity**: $\mathcal{O}(E \log E)$ or $\mathcal{O}(E \log V)$
  - Sorting $E$ edges takes $\mathcal{O}(E \log E)$ time.
  - Doing DSU find and union operations takes $\mathcal{O}(E \cdot \alpha(V))$ where $\alpha$ is the Inverse Ackermann function.
  - Thus, sorting is the dominant step, resulting in $\mathcal{O}(E \log E)$ time complexity.
- **Space Complexity**: $\mathcal{O}(V + E)$
  - Storing all edges in a vector takes $\mathcal{O}(E)$ space.
  - DSU parents and sizes vectors take $\mathcal{O}(V)$ space.

---

## 🧪 Sample Test Case

### Graph Visualization
```mermaid
flowchart LR
    0 ---|1| 1
    1 ---|2| 2
    2 ---|3| 3
    0 ---|4| 3
    0 ---|5| 2
```

### Input Format (`input.txt`)
- Line 1: Number of edges ($E$)
- Line 2: Number of nodes ($N$)
- Next $E$ lines: `u v wt`

```text
5
4
0 1 1
1 2 2
2 3 3
0 3 4
0 2 5
```

### Trace Step-by-Step

1. **Sort Edges**:
   - Sorted Edges = `[ {1, 0, 1}, {2, 1, 2}, {3, 2, 3}, {4, 0, 3}, {5, 0, 2} ]`
2. **Initialize DSU**: Parent = `[0, 1, 2, 3]`, `edgeCount = 0`, `sum = 0`.
3. **Process Edge `{1, 0, 1}`**:
   - `getParent(0) = 0`, `getParent(1) = 1`. Disjoint!
   - Unite `0` and `1` (Parent = `[0, 0, 2, 3]`).
   - `edgeCount = 1`, `sum = 1`.
4. **Process Edge `{2, 1, 2}`**:
   - `getParent(1) = 0`, `getParent(2) = 2`. Disjoint!
   - Unite `1` and `2` (Parent = `[0, 0, 0, 3]`).
   - `edgeCount = 2`, `sum = 1 + 2 = 3`.
5. **Process Edge `{3, 2, 3}`**:
   - `getParent(2) = 0`, `getParent(3) = 3`. Disjoint!
   - Unite `2` and `3` (Parent = `[0, 0, 0, 0]`).
   - `edgeCount = 3`, `sum = 3 + 3 = 6`.
   - Since `edgeCount == N - 1` (3 == 3), break early.
6. **Final MST Sum**: `6`

---

## 🛠️ How to Compile & Run

### Linux / macOS:
```bash
# Compile
g++ -O3 krushkal.cpp -o krushkal

# Run
./krushkal < input.txt
```

### Windows PowerShell:
```powershell
# Compile
g++ -O3 krushkal.cpp -o krushkal.exe

# Run
Get-Content input.txt | ./krushkal.exe
```

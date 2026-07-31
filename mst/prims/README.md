# Prim's Algorithm (Minimum Spanning Tree)

Prim's algorithm is a greedy algorithm used to find the Minimum Spanning Tree (MST) of a weighted, undirected, and connected graph. An MST is a subset of edges that connects all vertices together without any cycles, and with the minimum possible total edge weight.

---

## 💡 Algorithm Logic & Key Revision Notes

1. **Initialize**: 
   - Start from any arbitrary node (e.g., node `0`).
   - Push `{weight = 0, node = 0}` into a Min-Heap (priority queue).
   - Maintain a `vis` (visited) array of size $N$ initialized to `0`.
   - Maintain a running `sum = 0` for the MST weight.

2. **Greedy Loop**: 
   While the priority queue is not empty:
   - Extract/pop the element with the minimum weight: `(currWt, currNode)`.
   - **Crucial Check**: If `currNode` is already visited (`vis[currNode] == 1`), discard it and continue to the next iteration.
   - **Visit**: Mark `vis[currNode] = 1` and add `currWt` to the total `sum`.
   - **Relax Neighbors**: For each adjacent neighbor `next` of `currNode` with edge weight `wt`:
     - If the neighbor is not visited (`!vis[next]`), push `{wt, next}` into the priority queue.

> [!WARNING]
> **Common Bug (Marking Visited on Push)**:
> In Prim's algorithm, a vertex should **only** be marked as visited when it is **popped** from the priority queue (greedy selection), **not** when it is pushed.
> Marking a node as visited during push blocks the algorithm from considering future edges that might reach the same node with a smaller weight, resulting in an incorrect MST weight.

---

## 📈 Complexity Analysis

- **Time Complexity**: $\mathcal{O}(E \log E)$ or $\mathcal{O}(E \log V)$
  - Each edge is pushed and popped from the priority queue at most once.
  - Operations on the priority queue of size at most $E$ take $\mathcal{O}(\log E)$ time.
- **Space Complexity**: $\mathcal{O}(V + E)$
  - Adjacency list representation of the graph takes $\mathcal{O}(V + E)$ space.
  - Visited array and priority queue take $\mathcal{O}(V + E)$ space.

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
- Next $E$ lines: `node1 node2 weight`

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

1. **Initialize**: PQ = `[(0, 0)]` (weight, node), Visited = `{}`.
2. **Pop `(0, 0)`**:
   - `0` is not visited. Mark `vis[0] = 1`, `sum = 0`.
   - Push unvisited neighbors: `(1, 1)`, `(5, 2)`, `(4, 3)`.
   - PQ = `[(1, 1), (4, 3), (5, 2)]`.
3. **Pop `(1, 1)`**:
   - `1` is not visited. Mark `vis[1] = 1`, `sum = 0 + 1 = 1`.
   - Push unvisited neighbors of `1`: neighbor `2` with weight `2`.
   - PQ = `[(2, 2), (4, 3), (5, 2)]`.
4. **Pop `(2, 2)`**:
   - `2` is not visited. Mark `vis[2] = 1`, `sum = 1 + 2 = 3`.
   - Push unvisited neighbors of `2`: neighbor `3` with weight `3`.
   - PQ = `[(3, 3), (4, 3), (5, 2)]`.
5. **Pop `(3, 3)`**:
   - `3` is not visited. Mark `vis[3] = 1`, `sum = 3 + 3 = 6`.
   - Push neighbors: None (all are visited).
   - PQ = `[(4, 3), (5, 2)]`.
6. **Pop `(4, 3)`**: Already visited, skip.
7. **Pop `(5, 2)`**: Already visited, skip.
8. **End**: PQ is empty. Final MST weight `sum = 6`.

### Expected Output (`output.txt`)
```text
here
Enter number of edges
Enter number of nodes
Enter node1 , node2 , weight of node
Enter node1 , node2 , weight of node
Enter node1 , node2 , weight of node
Enter node1 , node2 , weight of node
Enter node1 , node2 , weight of node
6
```

---

## 🛠️ How to Compile & Run

### Using standard C++ compiler:
```bash
# Compile
g++ -O3 prims.cpp -o prims

# Run with redirected input
./prims < input.txt
```

### Windows PowerShell:
```powershell
# Compile
g++ -O3 prims.cpp -o prims.exe

# Run with redirected input
Get-Content input.txt | ./prims.exe
```

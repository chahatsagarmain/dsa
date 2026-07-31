#include <bits/stdc++.h>

using namespace std;

class DSU{
    public:
    vector<int> parent , sizes;
    DSU(int n){
        parent.assign(n , -1);
        sizes.assign(n , 1);
        for(int i = 0 ; i < n ; i++){
            parent[i] = i;
        }
    }

    int getParent(int node){
        if(parent[node] == node) return node;

        return parent[node] = getParent(parent[node]);
    }

    void unite(int u , int v){
        int pu = getParent(u) , pv = getParent(v);
        if(pu == pv) return;
        
        if(sizes[pu] >= sizes[pv]){
            sizes[pu] += sizes[pv];
            parent[pv] = parent[pu];
        }
        else{
            sizes[pv] += sizes[pu];
            parent[pu] = parent[pv];
        }
    }

};


int main(){
    // Create a DSU of 5 elements (0 to 4)
    cout << "Initializing DSU with 5 elements (0 to 4)..." << endl;
    DSU dsu(5);

    // Initially, all elements are in their own set
    cout << "Is 0 and 2 connected? " << (dsu.getParent(0) == dsu.getParent(2) ? "Yes" : "No") << endl;
    cout << "Is 1 and 3 connected? " << (dsu.getParent(1) == dsu.getParent(3) ? "Yes" : "No") << endl;

    // Connect 0 and 2
    cout << "\nUniting 0 and 2..." << endl;
    dsu.unite(0, 2);
    cout << "Is 0 and 2 connected now? " << (dsu.getParent(0) == dsu.getParent(2) ? "Yes" : "No") << endl;

    // Connect 1 and 3
    cout << "\nUniting 1 and 3..." << endl;
    dsu.unite(1, 3);

    // Connect 2 and 3 (this should transitively connect 0, 1, 2, 3)
    cout << "\nUniting 2 and 3..." << endl;
    dsu.unite(2, 3);

    cout << "Is 0 and 3 connected now? (should be Yes): " << (dsu.getParent(0) == dsu.getParent(3) ? "Yes" : "No") << endl;
    cout << "Is 0 and 4 connected? (should be No): " << (dsu.getParent(0) == dsu.getParent(4) ? "Yes" : "No") << endl;

    return 0;
}
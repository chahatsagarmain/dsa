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
        if(node == parent[node]) return node;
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

bool comp(vector<int> &a , vector<int> &b){
    return a[0] < b[0];
}


int main(){
    cout  <<  "Enter number of edges" << endl;
    int e;
    cin >> e;
    cout << "Enter number of nodes" << endl;
    int n;
    cin >> n;

    vector<vector<int>> edges;
    int edgeCount = 0;
    // {wt , u , v}
    for(int i = 0 ; i < e ; i++){
        int u , v , wt;
        cout << "Enter u , v , wt" << endl;
        cin >> u >> v >> wt;
        if(u >= n || v >= n){
            cout << "Invalid node index" << endl;
            return 1;
        }
        edges.push_back({wt, u, v});
    }

    // sort the edges so we process minimum weight edges first 
    sort(edges.begin() , edges.end() , comp);
    
    DSU dsu(n);

    // process all edges without creating a cycle
    int sum = 0;
    for(int i = 0 ; i < e ; i++){
        int wt = edges[i][0] , u = edges[i][1] , v = edges[i][2];
        int pu = dsu.getParent(u) , pv = dsu.getParent(v);
        if(pu == pv) continue;
        dsu.unite(u , v);
        edgeCount++;
        sum += wt; 
        if(edgeCount == n - 1){
            break;
        }
    }

    cout << sum << endl;

}
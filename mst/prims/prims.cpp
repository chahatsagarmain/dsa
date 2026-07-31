// Prims algorithm is used to create an mst from an graph 
// the graph should be strongly connected all the nodes should be one compoenent 

// so you use an priority_queye ( min heap ) to store the {wt , node}
// maintain visited for each node 
// for each node , you get the weight of the  lowest edge for the node 
// and finally return the sum 
// if you want to build the mst 
// store the parent too with {wt , node , parent}
// if the edge is taken then the parent is used to build mst 


#include <bits/stdc++.h>
using namespace std;

int main(){
    cout << "here" << endl;
    vector<vector<pair<int,int>>> g;
    cout << "Enter number of edges" << endl;
    int e , n;
    cin >> e;
    cout << "Enter number of nodes" << endl;
    cin >> n;
    g.resize(n);
    for(int i = 0 ; i < e ; i++){
        int u , v , wt;
        cout << "Enter node1 , node2 , weight of node" << endl;
        cin >> u >> v >> wt;
        if(u >= n || v >= n){
            cout << "Invalid input" << endl;
            return 1;
        }
        g[u].push_back({v , wt});
        g[v].push_back({u , wt});
    }

    priority_queue<pair<int,int> , vector<pair<int,int>> , greater<> > pq;
    pq.push({0 , 0});
    vector<int> vis(n , 0);
    int sum = 0;

    while(pq.size()){
        pair<int,int> top = pq.top();
        pq.pop();
        int currWt = top.first , currNode = top.second;

        if(vis[currNode]) continue;
    
        vis[currNode] = 1;
        sum += currWt;

        for(pair<int,int> next : g[currNode]){
            if(!vis[next.first]){
                pq.push({next.second , next.first});
            }
        }
    }


    cout << sum << endl;

}
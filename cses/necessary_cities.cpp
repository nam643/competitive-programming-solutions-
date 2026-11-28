#include <bits/stdc++.h>
using namespace std;
#define int long long

void dfs(int node,int parent, vector<int>& low, vector<int>& disc, vector<bool>& ap, vector<vector<int>>& adj, int & timer){
    disc[node] = low[node] = timer++;

    int children = 0;

    for(int neighbor : adj[node]){
        if(neighbor == parent) continue;

        if(disc[neighbor] == -1){
            children++;

            dfs(neighbor,node,low,disc,ap,adj,timer);

            low[node] = min(low[node], low[neighbor]);

            if(parent != -1 && low[neighbor] >= disc[node]) ap[node] = true;
        }
        else{
            low[node] = min(low[node], disc[neighbor]);
        }
    }

    if(parent == -1 && children > 1) ap[node] = true;
}

vector<int> articulate(vector<vector<int>>& adj, int n){
    vector<int> low(n+1,-1);
    vector<int> disc(n+1,-1);
    vector<bool> ap(n+1,false);

    int timer = 0;

    for(int i = 1;i<=n;i++){
        if(disc[i] == -1){
            dfs(i,-1,low,disc,ap,adj,timer);
        }
    }

    vector<int> ans;

    for(int i = 1;i<=n;i++){
        if(ap[i]) ans.push_back(i);
    }

    return ans;
}

int32_t main(){
    int n,m;cin>>n>>m;

    vector<vector<int>> adj(n+1);

    for(int i = 0;i<m;i++){
        int a,b;cin>>a>>b;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> arti = articulate(adj,n);
    cout<<arti.size()<<"\n";
    for(int i : arti) cout<<i<<" ";

    return 0;
}
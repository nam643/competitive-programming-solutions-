#include <bits/stdc++.h>
using namespace std;
#define int long long

void dfs(int u, int parent, vector<int>& low, vector<int>& disc, vector<vector<int>>& adj, vector<pair<int,int>>& bridges, int& timer){
    disc[u] = low[u] = timer++;

    for(int v : adj[u]){
        if(v == parent) continue;

        if(disc[v] == -1){
            dfs(v,u,low,disc,adj,bridges, timer);

            low[u] = min(low[u],low[v]);

            if(low[v] > disc[u]){
                bridges.push_back(make_pair(u,v));
            }
        }
        else{
            low[u] = min(low[u],disc[v]);
        }
    }
}

int32_t main(){
    int n,m;cin>>n>>m;

    vector<vector<int>> adj(n+1);
    vector<pair<int,int>> bridges;
    vector<int> low(n+1,-1);
    vector<int> disc(n+1,-1);
    int timer = 0;

    for(int i = 0;i<m;i++){
        int a,b;cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for(int i = 1;i<=n;i++){
        if(disc[i]==-1) dfs(i,-1,low,disc,adj,bridges,timer);
    }

    cout<<bridges.size()<<"\n";

    for(auto& [a,b] : bridges){
        cout<<a<<" "<<b<<"\n";
    }

    return 0;
}
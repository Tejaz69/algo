//globally:-
// int n; vector<vector<int>> adj(n); vector<bool> visited; 
// vector<int> tin,low; int timer;
void dfs(int v,int p=-1,vector<pair<int,int>>& bridges){
    visited[v]=true;
    tin[v]=low[v]=timer++;
    bool parent_skipped=false;
    for(int to:adj[v]){
        if(to==p and not parent_skipped){
            parent_skipped=true;continue;
        }
        if(visited[to]){
            low[v]=min(low[v],tin[to]);
        }
        else{
            dfs(to,v,bridges);
            low[v]=min(low[v],low[to]);
            if(low[to]>tin[v]){
                bridges.pb({to,v});
            }
        }
    }
}
vector<pair<int,int>>  find_bridges(){
    timer=0;
    visited.assign(n,false);
    tin.assign(n,-1);
    low.assign(n,-1);
    vector<pair<int,int>> bridges;
    for(int i=0;i<n;i++){
        if(not visited[i]){
            dfs(i,-1,bridges);
        }
    }
    return bridges;
}

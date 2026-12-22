// each clause {a,b} means (a OR b), 2*x -> x, 2*x+1 -> !x
vector<bool> two_sat(vector<pair<int,int>>& clauses,int n){
    vector<pair<int,int>> edges;
    for(auto& [a,b]:clauses){
        edges.pb({a^1,b});
        edges.pb({b^1,a});
    }
    vector<vector<int>> scc=kosaraju(edges,2*n);
    vector<int> comp(2*n);
    for(int i=0;i<(int)scc.size();i++){
        for(auto u:scc[i]){
            comp[u]=i;
        }
    }
    vector<bool> ans(n);
    for(int i=0;i<n;i++){
        if(comp[2*i]==comp[2*i+1]) return {};
        ans[i]=comp[2*i]>comp[2*i+1];
    }
    return ans;
}

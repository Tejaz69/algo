// check if eulerian path exists(0 or 2 nodes with odd degree)
// check the order of circuit(reverse/not) 
// also if there exist a odd degree node, start from it (or the one with out-in=1)
// adj -> {node,edge's number} 
V<int> hier(V<V<P<int,int>>> adj,int start,V<bool>& used){
    V<int> circuit;
    stack<int> st;
    st.push(start);
    while(not st.empty()){
        int v=st.top();
        bool found=false;
        while(not adj[v].empty()){
            auto [x,idx]=adj[v].back();
            adj[v].ppb();
            if(used[idx]) continue;
            used[idx]=true;
            st.push(x);
            found=true;
            break;
        }
        if(not found){
            circuit.pb(v);
            st.pop();
        }
    }
    return circuit;
}

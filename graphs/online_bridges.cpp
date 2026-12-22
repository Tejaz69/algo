struct online{
    vector<int> par,ecc,cc,sz,vis;
    int bridges=0,timer=0;
    online(int n) : par(n,-1),ecc(n),cc(n),sz(n,1),vis(n,0) {
        iota(ecc.begin(),ecc.end(),0);
        iota(cc.begin(),cc.end(),0);
    }
    int find2(int v){
        if(v==-1) return -1;
        return (ecc[v]==v)?v:ecc[v]=find2(ecc[v]);
    }
    int findcc(int v){
        v=find2(v);
        return (cc[v]==v)?v:cc[v]=findcc(cc[v]);
    }
    void makeroot(int v){
        int root=v,child=-1;
        while(v!=-1){
            int p=find2(par[v]);
            par[v]=child;
            cc[v]=root;
            child=v;
            v=p;
        }
        sz[root]=sz[child];
    }
    void mergepath(int a,int b){
        ++timer;
        vector<int> pa,pb;
        int lca=-1;
        auto step=[&](int& v,vector<int>& path){
            if(v==-1 || lca!=-1) return;
            v=find2(v);
            path.push_back(v);
            if(vis[v]==timer){
                lca=v;
                return;
            }
            vis[v]=timer;
            v=par[v];
        };
        while(lca==-1){
            step(a,pa);
            step(b,pb);
        }
        for(auto* path:{&pa,&pb}){
            for(int v:*path){
                ecc[v]=lca;
                if(v==lca) break;
                --bridges;
            }
        }
    }
    void addEdge(int a,int b){
        a=find2(a),b=find2(b);
        if(a==b) return;
        int ca=findcc(a),cb=findcc(b);
        if(ca!=cb){
            ++bridges;
            if(sz[ca]>sz[cb]){
                swap(a,b);
                swap(ca,cb);
            }
            makeroot(a);
            par[a]=cc[a]=b;
            sz[cb]+=sz[a];
        }
        else{
            mergepath(a,b);
        }
    }
};

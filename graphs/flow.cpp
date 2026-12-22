struct maxflow{
        struct edge{ int to; int cap; }; // to->child, cap-> capacity
        vector<edge> e; // e[v^1] is the reverse edge of edge v
        vector<vector<int>> adj;
        vector<int> vis,par,level,it;
        int timer=0;
        maxflow(int n) : adj(n),vis(n),par(n),level(n),it(n) { }
        void addedge(int u,int v,int c){
            adj[u].push_back(e.size());
            adj[v].push_back(e.size());
            e.push_back({v,c});
            e.push_back({u,0});
        }
        void push(int id,int f){
            e[id].cap-=f;
            e[id^1].cap+=f;
        }
        /*
            ford-fuckerson, any path dfs , O(E * F) , F is max flow, E is edges 
        */
        int dfs(int u,int t,int f,int lim){
            if(u==t) return f;
            vis[u]=timer;
            for(auto& id:adj[u]){
                auto [v,c]=e[id];
                if(c<lim || vis[v]==timer) continue;
                if(int d=dfs(v,t,min(f,c),lim)){
                    push(id,d);
                    return d;
                }
            }
            return 0;
        }
        int augmentall(int s,int t,int lim){
            int flow=0;
            while(1){
                ++timer;
                int d=dfs(s,t,inf,lim);
                if(!d) return flow;
                flow+=d;
            }
        }
        int fordfuckerson(int s,int t){
            return augmentall(s,t,1);
        }
        /*
            edmond's karp , bfs, O(V * E * E) , E is edges, V is vertex
        */
        int edmondskarp(int s,int t){
            int flow=0;
            while(1){
                fill(par.begin(),par.end(),-1); // par[v] is edge used to reach v
                queue<int> q;
                q.push(s);
                while(!q.empty() && par[t]==-1){
                    int u=q.front();q.pop();
                    for(auto& id:adj[u]){
                        auto [v,c]=e[id];
                        if(c>0 && v!=s && par[v]==-1){
                            par[v]=id;
                            q.push(v);
                        }
                    }
                }
                if(par[t]==-1){
                    return flow;
                }
                int f=inf;
                for(int v=t;v!=s;v=e[par[v]^1].to){
                    f=min(f,e[par[v]].cap);
                }
                for(int v=t;v!=s;v=e[par[v]^1].to){
                    push(par[v],f);
                }
                flow+=f;
            }
        }
        /*
            capacity scaling, big edge's first , paths with bottleneck >= delta , O(E * E * log(c)) , c = max capacity
        */
        int scaling(int s,int t){
            int mx=0,flow=0;
            for(auto& x:e) mx=max(mx,x.cap);
            for(int lim=(mx?(1ll<<__lg(mx)):0);lim>0;lim>>=1){
                flow+=augmentall(s,t,lim);
            }
            return flow;
        }
        /*
            bfs level graph + blocking flow,  O(V * V * E)
        */
        bool bfs(int s,int t){
            fill(level.begin(),level.end(),-1);
            level[s]=0;
            queue<int> q;
            q.push(s);
            while(!q.empty()){
                int u=q.front();q.pop();
                for(auto& id:adj[u]){
                    auto [v,c]=e[id];
                    if(c>0 && level[v]<0){
                        level[v]=level[u]+1;
                        q.push(v);
                    }
                }
            }
            return (level[t]>=0);
        }
        int blocking(int u,int t,int f){
            if(u==t) return f;
            for(int& i=it[u];i<(int)adj[u].size();i++){
                int id=adj[u][i];
                auto [v,c]=e[id];
                if(c<=0 || level[v]!=level[u]+1) continue;
                if(int d=blocking(v,t,min(f,c))){
                    push(id,d);
                    return d;
                }
            }
            return 0;
        }
        int dinic(int s,int t){
            int flow=0;
            while(bfs(s,t)){
                fill(it.begin(),it.end(),0);
                while(int d=blocking(s,t,inf)){
                    flow+=d;
                }
            }   
            return flow;
        }
        

};

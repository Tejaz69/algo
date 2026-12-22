    struct lazy_tree{
        int n;
        V<int> t,lazy,a;
        lazy_tree(V<int> arr){
            a=arr;
            n=a.size();
            t.resize(4*n);
            lazy.resize(4*n,0);
            build(1,0,n-1);
        }
        void build(int v,int tl,int tr){
            if(tl==tr){
                t[v]=a[tl];
            }
            else{
                int tm=(tl+tr)/2;
                build(v*2,tl,tm);
                build(v*2+1,tm+1,tr);
                t[v]=max(t[2*v],t[2*v+1]);
            }
        }
        void push(int v){
            if(lazy[v]!=0){
                for(int child:{v*2,v*2+1}){
                    t[child]+=lazy[v];
                    lazy[child]+=lazy[v];
                }
                lazy[v]=0;
            }
        }
        void update(int v,int tl,int tr,int l,int r,int addend){
            if(l>r) return;
            if(l==tl and r==tr){
                t[v]+=addend;
                lazy[v]+=addend;
            }
            else{
                push(v);
                int tm=(tl+tr)/2;
                update(v*2,tl,tm,l,min(r,tm),addend);
                update(v*2+1,tm+1,tr,max(l,tm+1),r,addend);
                t[v]=max(t[2*v],t[2*v+1]);
            }
        }
        void update(int l,int r,int addend){
            update(1,0,n-1,l,r,addend);
        }
        int query(int v,int tl,int tr,int l,int r){
            if(l>r) return -inf;
            if(l==tl and r==tr) return t[v];
            push(v);
            int tm=(tl+tr)/2;
            return max(query(v*2,tl,tm,l,min(r,tm)),query(v*2+1,tm+1,tr,max(l,tm+1),r));
        }
        int query(int l,int r){
            return query(1,0,n-1,l,r);
        }
    };

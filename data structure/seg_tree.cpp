struct segtree{
    int n;
    vector<int> t,a;
    segtree(vector<int> arr) {
        a=arr;
        n=a.size();
        t.resize(4*n);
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
            t[v]=min(t[2*v],t[2*v+1]); //
        }
    }
    int sum(int v,int tl,int tr,int l,int r){
        if(l>r) return inf; //
        if(l==tl and r==tr) return t[v];
        int tm=(tl+tr)/2;
        return min(sum(v*2,tl,tm,l,min(r,tm)),sum(v*2+1,tm+1,tr,max(l,tm+1),r)); //
    }
    int sum(int l,int r){
        return sum(1,0,n-1,l,r);
    }
    void update(int v,int tl,int tr,int pos,int new_val){
        if(tl==tr){
            t[v]=new_val;
        }
        else{
            int tm=(tl+tr)/2;
            if(pos<=tm){
                update(v*2,tl,tm,pos,new_val);
            }
            else{
                update(v*2+1,tm+1,tr,pos,new_val);
            }
             t[v]=min(t[2*v],t[2*v+1]); //
        }
    }
    void update(int pos,int val){
        a[pos]=val; 
        update(1,0,n-1,pos,val);
    }
};

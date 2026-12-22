struct fenwick{
    int n,lg;
    vector<int> f;
    fenwick(int n){
        this->n=n;
        lg=__lg(n); // lg is such that (1<<lg)<=n
        f.assign(n,0);  
    }
    fenwick(const vector<int>& a):fenwick(a.size()){
        for(int i=0;i<a.size();i++){
            f[i]+=a[i];
            int r=i|(i+1);
            if(r<n) f[r]+=f[i];
        }
    }
    int sum(int r){
        int ans=0;
        while(r>=0){
            ans+=f[r];
            r-=((r+1)&(-(r+1)));
        }
        return ans;
    }
    int sum(int l,int r){
       if(l>0) return sum(r)-sum(l-1);
       else return sum(r);
    }
    void edit(int ind,int diff){
        while(ind<n){
            f[ind]+=diff;
            ind+=((ind+1)&(-(ind+1)));
        }
    }
    int lower_bound(int k){ // returns first index for which the prefix sum becomes >= k, all values non-negative
        int pos=0;
        for(int i=lg;i>=0;i--){
            int nx=pos+(1<<i);
            if(nx<=n && f[nx-1]<k){
                pos=nx;
                k-=f[nx-1];
            }
        }
        return pos;
    }
};  

struct lazysum2{
    int n;
    vector<int> d;
    lazysum2(int nn) : n(nn),d(nn+3,0) {}
    void update(int l,int r,int a,int d1,int d2){  // make sure l,r are valid
        if(l>r) return;
        int len=r-l+1;
        auto P=[&](int k){ return a+k*d1+k*(k-1)/2*d2; };
        int p0=P(0),p1=P(1),p2=P(2);             
        int q0=P(len),q1=P(len+1),q2=P(len+2);   
        d[l]+=p0;
        d[l+1]+=p1-3*p0;
        d[l+2]+=p2-3*p1+3*p0;
        d[r+1]-=q0;
        d[r+2]-=q1-3*q0;
        d[r+3]-=q2-3*q1+3*q0;
    }
    vector<int> build(){
        vector<int> d1(n+3),d2(n+3),a(n);
        for(int i=0;i<n;i++) d1[i]=d[i]+(i?d1[i-1]:0);
        for(int i=0;i<n;i++) d2[i]=d1[i]+(i?d2[i-1]:0);
        for(int i=0;i<n;i++) a[i]=d2[i]+(i?a[i-1]:0);
        return a;
    }
};

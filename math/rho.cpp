int rho(int n){
    if(n%2==0) return 2;
    for(int c=1; ;c++){
        auto f=[&](int x) -> int { return ((__int128_t)x*x+c)%n; };
        int x=2,y=2,d=1;
        while(d==1){
            x=f(x);
            y=f(f(y));
            d=gcd(x>y?x-y:y-x,n);
        }
        if(d!=n) return d;
    }
}

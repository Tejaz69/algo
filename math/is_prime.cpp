bool is_prime(int n){
    for(int i=2;i*i<=n;i++){
        if(n%i==0){
            return false;
        }
    }
    return true;
}
bool check_composite(int n,int a,int d,int s){
    a%=n;   
    if(a==0) return false;
    int x=binpow(a,d,n);
    if(x==1 || x==n-1) return false;
    for(int r=1;r<s;r++){
        x=(x*x)%n;
        if(x==n-1) return false;
    }
    return true;
}
bool millerrabin(int n){
    if(n<2) return false;
    int s=0;
    int d=n-1;
    while((d&1)==0){
        d>>=1;
        s++;
    }
    for(auto& a: {2,325,9375,28178,450775,9780504,1795265022}){
        if(check_composite(n,a,d,s)){
            return false;
        }
    }
    return true;
}

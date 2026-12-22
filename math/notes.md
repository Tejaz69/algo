f(n+1)*f(n-1)-f(n)*f(n) = (-1)^n
f(n+k)=f(k)f(n+1)+f(k-1)f(n)
f(2*n)=f(n)*(f(n+1)+f(n-1))
f(n*k) is a multiple of f(n)
gcd(f(n),f(m))=f(gcd(n,m))
phi(a*b)=phi(a)*phi(b)*gcd(a,b)/phi(gcd(a,b))
if gcd(a,b)==1 -> phi(a,b)=phi(a)*phi(b)
n= summation over all factor's of n phi(d) (d|n)
x^n == x^(phi(m) + |n mod phi(m)|) mod m
x = a1 (mod m1), x=a2 (mod m2) , then find n1,n2: n1m1+n2m2=1, then x=a1n2m2+a2n1m1 
vector<int> vals= all_values;
sort(vals.begin(),vals.end());
vals.erase(unique(vals.begin(),vals.end()),vals.end());
auto id=[&](int v){ return lower_bound(vals.begin(),vals.end(),v)-vals.begin();} 
int msb(int n){ return n?63-__builtin_clzll(n):-1; } // most significant bit
int nob(int n){ return __builtin_popcountll(n); }      // no of bits
int lsb(int n){ return n?__builtin_ctzll(n):-1; }       // least significant bit
int max2(int n){ return n&(-n); }                   // max power of 2 which divides the number
j=((j-1)&i); (basically used to enumerate through all the subset bit's)
logic is that make lsb 0 then as lsb is 0 now other lower bits on in i would turn on as they should, complexity is 3^n

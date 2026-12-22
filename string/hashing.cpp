struct strhash{
    static const long long MOD=(1ll<<61)-1;
    static long long base;
    vector<long long> h,p;
    static long long mul(long long a,long long b){
        __int128 t=(__int128)a*b;
        long long r=(t&MOD)+(t>>61);
        return r>=MOD?r-MOD:r;
    }
    strhash(const string& s) : h(s.size()+1),p(s.size()+1) {
        p[0]=1;
        for(int i=0;i<s.size();i++){
            p[i+1]=mul(p[i],base);
            h[i+1]=(mul(h[i],base)+s[i])%MOD;
        }
    }
    long long get(int l,int r) const{
        return (h[r]-mul(h[l],p[r-l])+MOD)%MOD;
    }
};
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
long long strhash::base=rng()%(strhash::MOD/2)+strhash::MOD/2-1;

// need to import fenwick too
struct fenwickrange{
    int n;
    fenwick b1,b2;
    fenwickrange(int n) : n(n),b1(n),b2(n) { }
    void add(int l,int r,int v){
        b1.edit(l,v);
        b1.edit(r+1,-v);
        b2.edit(l,v*l);
        b2.edit(r+1,-v*(r+1));
    }
    int pre(int x){
        return (x+1)*b1.sum(x)-b2.sum(x);
    }
    int sum(int l,int r){
        return pre(r)-pre(l-1);
    }
    int point(int i){
        return b1.sum(i);
    }
};

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template<class T,class Cmp=std::less<T>>
using Oset=tree<T,null_type,Cmp,rb_tree_tag,tree_order_statistics_node_update>;
template<class T,class Cmp=std::less_equal<T>>
using OMset=tree<T,null_type,Cmp,rb_tree_tag,tree_order_statistics_node_update>;
// use coordinate compression and have to know all the possible value's
// use id's instead of actual value
// have to import fenwick too
struct ordered_Mset{ // to change to set just change how count was working , like instead of +1 just do =1
    fenwick bit;
    int cnt=0;
    ordered_set(int n) : bit(n) {}
    void insert(int x){
        bit.edit(x,1);cnt++;
    }
    void erase(int x){ // call only when x is present
        bit.edit(x,-1);cnt--;
    }
    bool contains(int x){
        return (bit.sum(x,x)>0);
    }
    int order_of_key(int x){ // count of elements < x
        return (x?bit.sum(x-1):0);
    }
    int find_by_order(int k){ // kth smallest, 0-based
        return bit.lower_bound(k+1);
    }
    int lower_bound(int x){  // first >=x
        int c=order_of_key(x);
        return (c==cnt?-1:find_by_order(c)); // if not found then -1
    }
    int pred(int x){ // last < x
        int c=order_of_key(x);
        return c==0?-1:find_by_order(c-1);
    }
    int succ(int x){
        int c=bit.sum(x);
        return (c==cnt?-1:find_by_order(c));
    }
};  

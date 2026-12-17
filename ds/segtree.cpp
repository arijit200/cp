// 1 based indexing;
// vector<int> A must be 1 based ...
// __F = should be associative(sum,mult,min,max,xor,and,or,gcd,lcm) or any other custom associative func.
//_Func_Default_Val = default value to be returned/initialized for the tree array
//this is [ql,qr] impl. both ql and qr inclusive.
#include<iostream>
#include<vector>
#include<functional>
using namespace std;


#define int long long

template<typename tree_node_type,typename arr_type>
struct segtree
{
    int N;
    vector<tree_node_type>tree;
    function<tree_node_type(tree_node_type,tree_node_type)>func;
    tree_node_type func_default_val;

    void init(int __SZ,function<tree_node_type(tree_node_type,tree_node_type)>__F,tree_node_type _Func_Default_Val)
    {
        int N=1LL;
        while(N<__SZ)N<<=1LL;
        func=__F;
        func_default_val=_Func_Default_Val;
        tree.resize(N<<1LL,func_default_val);
    }

    //pass the vector__ A and the user defined funcion __F
    void init(vector<arr_type>&__A,function<tree_node_type(tree_node_type,tree_node_type)>__F,tree_node_type _Func_Default_Val)
    {
       int __SZ=__A.size()-1; // As __A is 1 indexed,0th index is dummy value.
       N=1LL;
       while(N<__SZ)N<<=1LL;
       func=__F;
       func_default_val=_Func_Default_Val;
       tree.resize(N<<1LL,func_default_val);
       __build(1,1,N,__A);
    }

    void __build(int node,int range_left,int range_right,vector<arr_type>&_arr)
    {
       if(range_left==range_right)
       {
           if(range_left<_arr.size())
           {
                tree[node]=_arr[range_left];
           }
           
           return;
       }
       int range_mid=(range_left+range_right)/2;
       __build(2*node,range_left,range_mid,_arr);
       __build(2*node+1,range_mid+1,range_right,_arr);
       tree[node]=func(tree[2*node],tree[2*node+1]);
    }

    void __point_update(int node,int update_index,arr_type update_value,int range_left,int range_right)
    {
        if(update_index==range_left&&update_index==range_right)
        {
            tree[node]=update_value;
            return;
        }
       int range_mid=(range_left+range_right)/2;
       if(update_index<=range_mid)
            __point_update(2*node,update_index,update_value,range_left,range_mid);
       else
            __point_update(2*node+1,update_index,update_value,range_mid+1,range_right);
       tree[node]=func(tree[2*node],tree[2*node+1]);
    }
    
    void __range_update(int node,int update_left,int update_right,arr_type update_value,int range_left,int range_right)
    {
        //needs lazy propagation.
    }

    void update(int update_index,arr_type update_value)
    {
        __point_update(1,update_index,update_value,1,N);               
    }
    
    void update(int update_left,int update_right,arr_type update_value)
    {
        __range_update(1,update_left,update_right,update_value,1,N);
    }

    
    //helper.
    tree_node_type __range_query(int node, int query_left,int query_right,int range_left,int range_right)
    {
        if(range_right<query_left||query_right<range_left) return func_default_val;
        if(query_left<=range_left&&range_right<=query_right) return tree[node];
        int range_mid=(range_left+range_right)/2;
        tree_node_type val_left=__range_query(2*node,query_left,query_right,range_left,range_mid);
        tree_node_type val_right=__range_query(2*node+1,query_left,query_right,range_mid+1,range_right);
        return func(val_left,val_right);
    }
    
    tree_node_type query(int query_index)
    {
        //point query.
        return __range_query(1,query_index,query_index,1,N);
    }
    
    tree_node_type query(int query_left,int query_right)
    {
        //range query.
        return __range_query(1,query_left,query_right,1,N);
    }
};


int32_t main()
{
    //0 prepended to make vector A, 1 based.
    vector<int>A={0,1,2,3,4,5,6,7,8,9,10};
    segtree<int,int> sgt;
    sgt.init(A,[](int a,int b){return a+b;},0LL);
    cout<<sgt.query(2,4)<<'\n';
    sgt.update(2,20);
    cout<<sgt.query(2,4)<<'\n';
    return 0;
}

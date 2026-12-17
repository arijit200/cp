#include<iostream>
#include<functional>
#include<cassert>
using namespace std;

// 1 based indexing.
template<typename T>
struct fentree
{
    int N;
    vector<T>fen;
    function<void(T&,T)>_func;
    T _func_default_val;
    // _A should be 1 index based.
    // the fen arr is also 1 indexed based
    fentree(vector<T>&_A,function<void(T&,T)>_F,T _F_Def_Val)
    {
        N=_A.size();
        fen.resize(N,_F_Def_Val);
        _func=_F;
        _func_default_val=_F_Def_Val;
        __build(_A);
    }
    void __build(vector<T>&_A)
    {
        for(int i=1;i<=N;i++)
        {
            _func(fen[i],_A[i]);
            int par=i+(i&(-i));
            if(par<=N)
                _func(fen[par],fen[i]);
        }
    }
    // delta -> net value change to i-th index.
    // the fenwick tree propagates delta change.
    void update(int i,T delta)
    {   
        assert(1<=i&&i<=N);
        for(int p=i;p<=N;p+=(p&(-p)))
            _func(fen[p],delta);
    }
    
    T query(int i)
    {
        assert(1<=i&&i<=N);
        T ans=_func_default_val;
        for(int p=i;p>=1;p-=(p&(-p)))
            _func(ans,fen[p]);

        return ans;
    }

};

void fsum(int& left,int right)
{
    left+=right;
}
int main()
{
    vector<int>A={0,1,2,3,4,5,6,7,8,9,10};
    fentree<int>ft(A,fsum,0);
    cout<<ft.query(5)<<'\n';

    // update the 3rd index val to 10.
    // currently 3rd index -> holds value = 3.
    // to change its value to 10 , delta must be 10-3=7.
    // basically the reverse operation of fsum, ie. fsub.
    ft.update(3,7);
    cout<<ft.query(5)<<'\n';
    return 0;
}

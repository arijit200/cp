// SPARSE TABLE
// dont change anything, its perfect
// works only for idempotent functions
// min, max, gcd, lcm
struct ST{
    int N;
    int LOGN=20;
    vector<vector<int>> st;
    // insert your function here
    function<int(int,int)>f=[](int l,int r){return min(l,r);};

    ST(int _n):N(_n){
        st=vector<vector<int>>(LOGN+1,vector<int>(N+1));
    }

    void build(const vector<int>& A){
        for(int i=0;i<N;i++)st[0][i]=A[i];
        for(int k=1;k<=LOGN;k++){
            for(int i=0; i+(1<<k)-1<N;i++){
                st[k][i]=f(st[k-1][i],st[k-1][i+(1<<(k-1))]);
            }
        }
    }
    
    int query(int l,int r){ // [l,r] , l,r are inclusive.( 0 based indexing )
        int len=r-l+1;
        int bits=31-__builtin_clz(len);
        return f(st[bits][l],st[bits][r-(1<<bits)+1]);
    }
};

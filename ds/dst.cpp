template<typename T>
struct DST{
    int n;
    vector<vector<T>>dat;
    function<T(T,T)> f;
    //id is the default val for fn( eg for min its 1e9)
    DST(const vector<T>&A, function<T(T,T)>fn, T id){
        n=A.size();
        f=fn;
        dat.push_back(A);
        for(int i=2;i<n;i<<=1){
            dat.push_back(vector<T>(n,id));

            for(int j=i;j<n;j+=i<<1){
                dat.back()[j-1]=dat[0][j-1];
                for(int k=2;k<=i;k++)
                    dat.back()[j-k]=f(dat.back()[j-k+1],dat[0][j-k]);

                dat.back()[j]=dat[0][j];
                for(int k=2;k<=i&&j+k<=n;k++)
                    dat.back()[j+k-1]=f(dat.back()[j+k-2],dat[0][j+k-1]);
            }
        }
    }

    T query(int l, int r){
        l=max(0,l);
        r=min(n,r);
        --r;
        if(l==r)return dat[0][l];
        //int k=31-__builtin_clz(l^r);
        int k=63-__builtin_clzll(l^r);
        return f(dat[k][l],dat[k][r]);
    }
};


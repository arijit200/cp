template<typename T>
struct combo{
    int N;
    vector<T>fact;
    vector<T>ifact;
    combo(int _n=0){
        N=_n+1;
        fact=vector<T>(N);
        ifact=vector<T>(N);
        compute();
    }
    void compute(){
        fact[0]=1;
        ifact[0]=1;
        for(int i=1;i<N;i++)fact[i]=i*fact[i-1],ifact[i]=1/fact[i];
    }
    T npr(int n,int r){
        if(n<0||r<0||n<r)return 0;
        if(r==0)return 1;
        return fact[n]*ifact[n-r];
    }
    T ncr(int n,int r){
        if(n<0||r<0||n<r)return 0;
        if(n==r||r==0)return 1;
        return fact[n]*ifact[n-r]*ifact[r];
    }
    T nhr(int n,int r){
        return nCr(n+r-1,r);
    }
};


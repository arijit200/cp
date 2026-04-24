template<int MOD>
struct modint{
    int _v;
    modint(int x=0){
        x=x%MOD;
        if(x<0)x+=MOD;
        _v=x;
    }
    int val()const{return _v;}
    modint& operator+=(const modint& a){
        _v+=a.val();
        _v%=MOD;
        if(_v<0)_v+=MOD;
        return *this;
    }
    modint& operator-=(const modint& a){
        _v-=a.val();
        _v%=MOD;
        if(_v<0)_v+=MOD;
        return *this;
    }
    modint& operator*=(const modint& a){
        _v*=a.val();
        _v%=MOD;
        return *this;
    }
    modint& operator/=(const modint& a){
        return *this=(*this)*a.inv();
    }
    modint pow(int b) const{
        modint res=1;
        modint a=*this;
        while(b>0){
            if(b&1) res*=a;
            a*=a;
            b>>=1;
        }
        return res;
    }
    modint inv() const{
        return pow(MOD-2);
    }
    /*
    friend ostream& operator<<(ostream&os, const modint& a){
        os<<a.val();
        return os;
    }
    */
    friend modint operator+(const modint& a,const modint& b){
        return modint(a)+=b;
    }
    friend modint operator-(const modint& a,const modint& b){
        return modint(a)-=b;
    }
    friend modint operator*(const modint& a,const modint& b){
        return modint(a)*=b;
    }
    friend modint operator/(const modint& a,const modint& b){
        return modint(a)/=b;
    }
    friend bool operator==(const modint& a,const modint& b){
        return a._v==b._v;
    }
    friend bool operator!=(const modint& a,const modint& b){
        return a._v!=b._v;
    }
};
using mint=modint<998244353>;
using mint=modint<1000000007>;

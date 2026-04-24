// factors
vector<array<int,2>> factors(int n){
    vector<array<int,2>> ans;
    for(int i=2;i*i<=n;i++){
        if(n%i==0){
            int c=0;
            while(n%i==0){
                n/=i;
                c++;
            }
            ans.push_back({i,c});
        }
    }
    if(n>1)ans.push_back({n,1});
    return ans;
}

// divisors
vector<int> divisors(int n){
    vector<int> ans;
    for(int i = 1; i*i <= n; i++){
        if(n % i == 0){
            ans.push_back(i);
            if(i != n/i) ans.push_back(n/i);
        }
    }
    sort(ans.begin(), ans.end());
    return ans;
}

// extended euclid theorem
int exgcd(int a, int b, int& x, int& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int d = exgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}


// primes
void primes(vector<bool>& is_prime){
    int MAXN=is_prime.size();
    is_prime[0]=is_prime[1] = false;
    for (int i=2;i*i<MAXN;i++) {
        if (is_prime[i]) {
            for (int j=i*i;j<MAXN;j+=i)
                is_prime[j]=false;
        }
    }
}



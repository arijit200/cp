struct SA{
    int n;
    string ss;
    vector<int>sa,eq;

    void count_sort(vector<int>&sa,vector<int>&eq){
        int n=sa.size();
        vector<int>cnt(n);
        for(auto x:eq)cnt[x]++;

        vector<int>sa_new(n);
        vector<int>pos(n);
        pos[0]=0;
        for(int i=1;i<n;i++)pos[i]=pos[i-1]+cnt[i-1];

        for(auto x:sa){
            int i=eq[x];
            sa_new[pos[i]]=x;
            pos[i]++;
        }
        sa=sa_new;
    }

    int operator[](int i){return sa[i];}
    int size(){return sa.size();}
    
    SA(string& str){
        ss=str;
        ss+="$";
        n=ss.size();
        sa.resize(n);
        eq.resize(n);
        {
            // k=0;
            vector<pair<char,int>>A(n);
            for(int i=0;i<n;i++)A[i]={ss[i],i};
            sort(A.begin(),A.end());
            for(int i=0;i<n;i++)sa[i]=A[i].second;

            eq[sa[0]]=0;
            for(int i=1;i<n;i++){
                if(A[i].first==A[i-1].first)eq[sa[i]]=eq[sa[i-1]];
                else eq[sa[i]]=eq[sa[i-1]]+1;
            }
        }

        int k=0;
        while((1LL<<k)<n){
            // k->k+1;
            for(int i=0;i<n;i++)sa[i]=(sa[i]-(1LL<<k)+n)%n;
            count_sort(sa,eq);
            vector<int>eq_new(n);
            eq_new[sa[0]]=0;
            for(int i=1;i<n;i++){
                pair<int,int>prev={eq[sa[i-1]],eq[(sa[i-1]+(1LL<<k))%n]};
                pair<int,int>now={eq[sa[i]],eq[(sa[i]+(1LL<<k))%n]};
                if(prev==now)eq_new[sa[i]]=eq_new[sa[i-1]];
                else eq_new[sa[i]]=eq_new[sa[i-1]]+1;
            }
            eq=eq_new;
            k++;
        }
    }
    int lower_bound(string& t){
        int l=-1,r=sa.size()-1;
        while(r-l>1){
            int m=(l+r)>>1;
            if(ss.compare(sa[m],t.size(),t)>=0)r=m;
            else l=m;
        }
        return r;
    }
    int upper_bound(string& t){
        int l=-1,r=sa.size()-1;
        while(r-l>1){
            int m=(l+r)>>1;
            if(ss.compare(sa[m],t.size(),t)<=0)l=m;
            else r=m;
        }
        return r;
    }
    bool contains(string& t){
        int i=lower_bound(t);
        return i<sa.size()&&ss.compare(sa[i],t.size(),t)==0;
    }
};

struct LCP{
    vector<int>l;
    LCP(SA& s){
        int n=s.sa.size();
        l.resize(n);
        int k=0;
        for(int i=0;i<n-1;i++){
            int pi=s.eq[i];
            int j=s.sa[pi-1];
            while(s.ss[i+k]==s.ss[j+k])k++;
            l[pi]=k;
            k=max(0LL,k-1);
        }
    }
    int operator[](int i){return l[i];}
    int size(){return l.size();}
};

// freq of a substring t in a string.
int count_substring(LCP& lcp, SA& s, string& t){
    bool ok=s.contains(t);
    if(!ok)return 0;
    int i=s.lower_bound(t);
    int c=1;
    for(int j=i+1;j<lcp.size();j++){
        if(lcp[j]>=t.size())c++;
        else break;
    }
    return c;
}

#include "bits/stdc++.h"
using namespace std;

#define nl '\n'
#define int long long

/* https://codeforces.com/edu/course/2/lesson/2/1 */
/* Time Complexity: O(nlog^2n) */
/* implement a faster one in O(n) time Suffix Array using SA-IS */
/* https://activities.tjhsst.edu/sct/lectures/1819/2018_12_07_Suffix_Arrays.pdf */
/*
   final optimisation:
   in radix sort we were sorting the 1st and 2nd halves for iteration k of length 2^k
   but this becomes the second part for the next kth iteration of length 2^(k+1);
   so we don;t need to sort both parts for this iteration as its second part was sorted in the previous iteration.
   so it finally becomes counting sort only once.

   the final code is in sa.cpp
 */

void radix_sort(vector<array<int,3>>&A){
    int n=A.size();
    for(int k:{1,0}){
        vector<int>cnt(n);
        for(int i=0;i<n;i++)cnt[A[i][k]]++;
        vector<array<int,3>>B(n);
        vector<int>pos(n);
        pos[0]=0;
        for(int i=1;i<n;i++)pos[i]=pos[i-1]+cnt[i-1];
        for(int i=0;i<n;i++){
            int x=A[i][k];
            B[pos[x]]=A[i];
            pos[x]++;
        }
        A=B;
    }
}

vector<int> suffix_array(string str){
    str+="$";
    int n=str.size();
    vector<int>sa(n),eq(n);
    {
        // k=0;
        vector<pair<char,int>>A(n);
        for(int i=0;i<n;i++)A[i]={str[i],i};
        sort(A.begin(),A.end());
        for(int i=0;i<n;i++)sa[i]=A[i].second;
        
        eq[sa[0]]=0;
        for(int i=1;i<n;i++){
            if(A[i].first==A[i-1].first)eq[sa[i]]=eq[sa[i-1]];
            else eq[sa[i]]=eq[sa[i-1]]+1;
        }
    }

    int k=0;
    while((1<<k)<n){
        // k->k+1;
        vector<array<int,3>>A(n);
        for(int i=0;i<n;i++)A[i]={eq[i],eq[(i+(1<<k))%n],i};

        radix_sort(A); //-> O(nlogn)
        //sort(A.begin(),A.end()); //-> O(nlog^2n);

        for(int i=0;i<n;i++)sa[i]=A[i][2];
        
        eq[sa[0]]=0;
        for(int i=1;i<n;i++){
            if(A[i][0]==A[i-1][0]&&A[i][1]==A[i-1][1])eq[sa[i]]=eq[sa[i-1]];
            else eq[sa[i]]=eq[sa[i-1]]+1;
        }
        k++;
    }
    return sa;
}

void solve() {
    string s;cin>>s;
    vector<int>A=suffix_array(s);
    for(int i=1;i<=s.size();i++)cout<<A[i]<<" ";
    cout<<nl;
}

int32_t main(){
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 

    int T=1;

    while(T--)solve();
    return 0;
}

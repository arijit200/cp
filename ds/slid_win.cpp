/*
    Sliding window for mixed numbers, positive, zero and negative.
    classic sliding window fails for this category of numbers.

    N  := number of elements
    S := sum to match.

    At every index, the prefixsum is calculated, and tries to match if
    prefixSum - S has already occured or not.
    then those postions are added to the position array.
*/
vector<int>A(N);
for(int i=0;i<N;i++)cin>>A[i];
map<int,vector<int>>mp;
vector<array<int,2> >P;
int sum=0;
mp[0].push_back(-1); // initial sum value, setup.
for(int i=0;i<N;i++)
{
    sum+=A[i];
    if (mp.count(sum-S)) {
        for (int j:mp[sum-S]) {
            P.push_back({j+1,i});
        }
    }
    mp[sum].push_back(i);
}
dbg(P);
struct DSU{
    int N;
    int component;
    vector<int>parent,sz;
    DSU(int _n):N(_n),component(_n),parent(_n),sz(_n,1){
        for(int i=0;i<N;i++)parent[i]=i;
    }
    int find_parent(int x){
        if(parent[x]==x)return x;
        return parent[x]=find_parent(parent[x]);
    }
    void unite(int x,int y){
        x=find_parent(x);
        y=find_parent(y);
        if(x!=y){
            if(sz[x]<sz[y])swap(x,y);
            parent[y]=x;
            sz[x]+=sz[y];
            --component;
        }
    }
    int size(int x){return sz[find_parent(x)];}
    int count(){return component;}
};

// 1 based indexing
struct Tree{
    int N;
    int timer=0;
    vector<int>d,tin,tout;
    vector<vector<int>>adj;
    vector<vector<int>>lift;
    bool dfs_done=false;

    Tree(int _n){
        N=_n;
        adj.resize(N+1);
        lift.resize(N+1);
        d.resize(N+1,0);
        tin.resize(N+1,0);
        tout.resize(N+1,0);
        for(int i=1;i<=N;i++)adj[i].clear();
        for(int i=0;i<=N;i++)lift[i].resize(20,0);
        init_done=true;
    }

    void add_edge(int a,int b){
        assert(1<=a&&a<=N);
        assert(1<=b&&b<=N);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    void build(){
        for(int j=1;j<20;j++){
            for(int i=1;i<=N;i++){
                lift[i][j]=lift[lift[i][j-1]][j-1];
            }
        }
    }
    /* parent of x is lift[x][0] */
    void _dfs(int u,int par){
        lift[u][0]=par;
        tin[u]=++timer;
        for(auto v:adj[u])if(v!=par){
            d[v]=d[u]+1;
            lift[v][0]=u;
            _dfs(v,u);
        }
        tout[u]=timer;
    }
    void dfs(int root=1){
        timer=0;
        d[root]=0;
        _dfs(root,0);
        build();
        dfs_done=true;
    }
    int jump(int x,int depth){
        for(int i=0;i<20;i++)if((depth>>i)&1)x=lift[x][i];
        return x;
    }
    int lca(int x,int y){
        if(d[x]<d[y])swap(x,y);
        int dd=d[x]-d[y];
        for(int i=0;i<20;i++)if((dd>>i)&1)x=lift[x][i];
        if(x==y)return x;
        for(int i=19;i>=0;i--)if(lift[x][i]!=lift[y][i]){
            x=lift[x][i];
            y=lift[y][i];
        }
        return lift[x][0];
    }
    int dist(int x,int y){
        return d[x]+d[y]-2*d[lca(x,y)];
    }
    bool anc(int p,int c){
        return tin[p]<=tin[c]&&tout[p]>=tout[c];
    }
};

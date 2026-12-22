struct fenwick2d{
    int n,m;
    vector<vector<int>> f;
    fenwick2d(int n,int m) : n(n),m(m),f(n,vector<int>(m)) { }
    fenwick2d(const vector<vector<int>>& a) : fenwick2d(a.size(),a[0].size()){
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                f[i][j]+=a[i][j];
                int r=j|(j+1);
                if(r<m) f[i][r]+=f[i][j];
            }
        }
        for(int i=0;i<n;i++){
            int r=i|(i+1);
            if(r<n) for(int j=0;j<m;j++) f[r][j]+=f[i][j];
        }
    }
    void edit(int x,int y,int diff){
        for(int i=x;i<n;i+=((i+1)&(-(i+1)))){
            for(int j=y;j<m;j+=((j+1)&(-(j+1)))){
                f[i][j]+=diff;
            }
        }
    }
    int sum(int x,int y){
        int ans=0;
        for(int i=x;i>=0;i-=((i+1)&(-(i+1)))){
            for(int j=y;j>=0;j-=((j+1)&(-(j+1)))){
                ans+=f[i][j];
            }
        }
        return ans;
    }
    int sum(int x1,int y1,int x2,int y2){
        return sum(x2,y2)-sum(x1-1,y2)-sum(x2,y1-1)+sum(x1-1,y1-1);
    }
};


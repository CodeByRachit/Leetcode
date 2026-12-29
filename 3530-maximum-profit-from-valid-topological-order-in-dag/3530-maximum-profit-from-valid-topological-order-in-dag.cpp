class Solution {
public:
    int n;
    vector<vector<int>>adj;
    vector<int>inDegree;
    vector<int>dp;
    int f(int mask,vector<int>&score){
        if(mask==(1<<n)-1) return 0;
        if(dp[mask]!=-1) return dp[mask];
        int pos=__builtin_popcount(mask)+1;
        int maxi=INT_MIN;
        for(int i=0;i<n;i++){
            if(mask & (1<<i)) continue;
            if(inDegree[i]!=0) continue;
            for(auto it:adj[i]) inDegree[it]--;
            maxi=max(maxi,pos*(score[i])+f(mask | (1<<i),score));
            for(auto it:adj[i]) inDegree[it]++;
        }
        return dp[mask]=maxi;
    }
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        this->n=n;
        adj.resize(n);
        inDegree.assign(n,0);
        for(auto &it:edges){
            adj[it[0]].push_back(it[1]);
            inDegree[it[1]]++;
        }
        dp.assign(1<<n,-1);
        return f(0,score);
    }
};
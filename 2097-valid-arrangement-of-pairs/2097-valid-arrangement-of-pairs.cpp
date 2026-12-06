class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>>adj;
        unordered_map<int, int>diff;
        for(auto u:pairs) {
            adj[u[0]].push_back(u[1]);
            diff[u[1]]--;
            diff[u[0]]++;
        }
        stack<int>s;
        vector<int>path;
        for(auto [node, d]: diff) {
            if(d == 1) {
                s.push(node);
                break;
            }
        }
        if(s.empty()) {
            s.push(pairs[0][0]);
        }
        while(!s.empty()) {
            int cur = s.top();
            if(adj[cur].empty()) {
                path.push_back(cur);
                s.pop();
                continue;
            }
            s.push(adj[cur].back());
            adj[cur].pop_back();
        }
        reverse(path.begin(), path.end());
        vector<vector<int>>ans;
        for(int i=1;i<path.size();i++) {
            ans.push_back({path[i-1], path[i]});
        }
        return ans;
    }
};
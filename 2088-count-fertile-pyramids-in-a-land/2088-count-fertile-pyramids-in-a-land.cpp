class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        vector<vector<int>> dp(grid.size(), vector<int>(grid[0].size(), -1));
        int ans = 0;
        int m = grid.size(), n = grid[0].size();
        for (int j = 0; j < n; j++) if (grid[m-1][j]) dp[m-1][j] = 0;
        for (int i = m-2; i >= 0; i--){
            for (int j = 0; j < n; j++){
                if (grid[i][j]) {
                    dp[i][j] = 0;
                    if (j == 0 || j == n-1) continue;
                    if (grid[i+1][j-1] && grid[i+1][j] && grid[i+1][j+1]){
                        dp[i][j] = 1 + min({dp[i+1][j-1], dp[i+1][j], dp[i+1][j+1]});
                    }
                    if (dp[i][j] > 0) {
                        ans += dp[i][j];
                    }
                }
            }
        }
        dp = vector<vector<int>> (m, vector<int>(n, -1));
        for (int j = 0; j < n; j++) if (grid[0][j]) dp[0][j] = 0;
        for (int i = 1; i < m; i++){
            for (int j = 0; j < n; j++){
                if (grid[i][j]) {
                    dp[i][j] = 0;
                    if (j == 0 || j == n-1) continue;
                    if (grid[i-1][j-1] && grid[i-1][j] && grid[i-1][j+1]){
                        dp[i][j] = 1 + min({dp[i-1][j-1], dp[i-1][j], dp[i-1][j+1]});
                    }
                    if (dp[i][j] > 0) {
                        ans += dp[i][j];
                    }
                }
            }
        }
        return ans;
    }
};
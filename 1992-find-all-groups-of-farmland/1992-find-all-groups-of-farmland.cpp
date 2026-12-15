class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};
        vector<vector<int>> ans;
        queue<pair<int, int>> q;
        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                if(land[i][j] == 0) continue;
                int endRow = i, endCol = j;
                q.push({i, j});
                land[i][j] = 0;
                while(!q.empty()) {
                    auto [row, col] = q.front();
                    q.pop();
                    endRow = max(endRow, row);
                    endCol = max(endCol, col);
                    for(int dir = 0; dir < 4; dir++) {
                        int r = row + dr[dir];
                        int c = col + dc[dir];
                        if(r >= 0 && c >= 0 && r < m && c < n &&
                           land[r][c] == 1) {
                            land[r][c] = 0;
                            q.push({r, c});
                        }
                    }
                }
                ans.push_back({i, j, endRow, endCol});
            }
        }
        return ans;
    }
};
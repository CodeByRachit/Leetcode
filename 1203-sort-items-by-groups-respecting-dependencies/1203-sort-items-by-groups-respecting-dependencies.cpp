class Solution {
public:
    vector<int> kahn(int V, vector<vector<int>> &adj)
    {
        vector<int> res;
        vector<int> indegree(V, 0);
        for(int i = 0; i < V; i++)
        {
            for(auto &id : adj[i])
            {
                indegree[id]++;
            }
        }
        queue<int> q;
        for(int i = 0; i < V; i++)
        {
            if(indegree[i] == 0)
                q.push(i);
        }
        while(!q.empty())
        {
            int u = q.front();
            res.push_back(u);
            q.pop();
            for(int &v : adj[u])
            {
                indegree[v]--;
                if(indegree[v] == 0)
                    q.push(v);
            }
        }
        return res;
    }
    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {
        int totalGroups = m;
        for(int i = 0; i < n; i++)
        {
            if(group[i] == -1)
                group[i] = totalGroups++;
        }
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);
        for(int i = 0; i < n; i++)
        {
            for(int prev : beforeItems[i])
            {
                if(group[i] == group[prev])
                {
                    itemGraph[prev].push_back(i);
                }
                else
                {
                    groupGraph[group[prev]].push_back(group[i]);
                }
            }
        }
        vector<int> groupOrder = kahn(totalGroups, groupGraph);
        if(totalGroups != groupOrder.size())
            return {};
        vector<int> itemOrder = kahn(n, itemGraph);
        if(n != itemOrder.size())
            return {};
        vector<vector<int>> itemsByGroup(totalGroups);
        for(int i = 0; i < n; i++)
        {
            itemsByGroup[group[itemOrder[i]]].push_back(itemOrder[i]);
        }
        vector<int> res(n);
        int x = 0;
        for(int i = 0; i < totalGroups; i++)
        {
            for(auto &e : itemsByGroup[groupOrder[i]])
            {
                res[x++] = e;
            }
        }
        return res;
    }
};
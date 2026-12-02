class DSU{
    public:
    vector<int> sizes;
    vector<int> parent;
    DSU(int n){
        sizes = vector<int>(n, 1);
        for(int i = 0;i < n;i++)
            parent.push_back(i);
    }
    int findParent(int n){
        if(n == parent[n])
            return n;
        return parent[n] = findParent(parent[n]);
    }
    void unite(int u, int v){
        int ultu = findParent(u);
        int ultv = findParent(v);
        if(ultu == ultv) return;
        if(sizes[ultu] < sizes[ultv]){
            sizes[ultv] += sizes[ultu];
            parent[ultu] = ultv;
        }
        else{
            sizes[ultu] += sizes[ultv];
            parent[ultv] = ultu;
        }
    }
};
class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);
        for(vector<int> &p: pairs){
            dsu.unite(p[0], p[1]);
        }
        map<int, priority_queue<char, vector<char>, greater<>>> mappa;
        for(int i = 0;i < n;i++){
            int p = dsu.findParent(i);
            mappa[p].push(s[i]);
        }
        string res;
        for(int i = 0;i < n;i++){
            int p = dsu.findParent(i);
            res.push_back(mappa[p].top());
            mappa[p].pop();
        }
        return res;
    }
};
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n1 = s.size();
        int n2 = sub.size();
        unordered_map<char,unordered_set<char>>mp;
        for(int i=0;i<mappings.size();i++){
            mp[mappings[i][0]].insert(mappings[i][1]);
        }
        for(int i=0;i<n1;i++){
            int i2 = i;
            int j = 0;
            while(i2<n1 && j<n2 && (s[i2] == sub[j] || (mp.find(sub[j])!=mp.end() && mp[sub[j]].find(s[i2])!=mp[sub[j]].end()))){
                i2++;
                j++;
                if(j == n2){
                    return true;
                }
            }
        }
        return false;
    }
};
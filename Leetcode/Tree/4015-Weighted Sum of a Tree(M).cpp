long long ans = 0;
int height;
class Solution {
public:
    long long weightedSum(vector<int>& parent, vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> g(n);
        for(int i = 0; i < n; i++) {
            if(parent[i] != -1) {
                g[parent[i]].push_back(i);
            }
        }     
        height = dfs1(g, -1, 0);  
        ans = 0;
        dfs2(g, nums, -1, 0, 1);
        return ans; 
    }

    int dfs1(vector<vector<int>>& g, int pa, int u) {
        int h = 0;
        for(int v : g[u]) {
            if(pa == v) continue;
            h = max(h, dfs1(g, u, v));
        }
        return h + 1;
    }

    void dfs2(vector<vector<int>>& g, vector<int>& nums, int pa, int u, int d) {
        ans += (nums[u] + 0ll) * (height - d + 1);
        for(int v : g[u]) {
            if(pa == v) continue;
            dfs2(g, nums, u, v, d + 1);
        }
    }
};

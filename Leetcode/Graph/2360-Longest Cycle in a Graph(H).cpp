int ans = 0;
class Solution {
public:
    int longestCycle(vector<int>& edges) {
        int n = edges.size();
        vector<bool> vis(n);
        ans = -1;
        map<int, int> stk;
        for(int i = 0; i < n; i++) {
            if(!vis[i]) {
                stk.clear();
                vis[i] = true;
                dfs(edges, vis, stk, i);
            }
        }
        return ans;
    }

    void dfs(vector<int>& g, vector<bool>& vis, map<int, int>& stk, int u) {
        int v = g[u];
        if(v == -1) return;
        if(!vis[v]) {
            vis[v] = true;
            stk[v] = stk[u] + 1;
            dfs(g, vis, stk, v);
        } else {
            if(stk.find(v) != stk.end() && stk[v] < stk[u]) {
                ans = max(ans, stk[u] - stk[v] + 1);
            }
        }
    }
};

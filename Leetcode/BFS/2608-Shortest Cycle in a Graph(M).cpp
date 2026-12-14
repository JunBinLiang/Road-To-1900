class Solution {
public:
    int findShortestCycle(int n, vector<vector<int>>& edges) {
        vector<vector<int>> g(n);
        for(auto& e : edges) {
            g[e[0]].push_back(e[1]);
            g[e[1]].push_back(e[0]);
        }

        int ans = 1e9;
        for(int i = 0; i < n; i++) {
            queue<int> q;
            vector<int> d(n, -1);
            d[i] = 1;
            q.push(i);
            vector<int> p(n, -1);
            while(q.size() > 0) {
                int u = q.front();
                q.pop();
                for(int v : g[u]) {
                    if(d[v] == -1) {
                        d[v] = d[u] + 1;
                        p[v] = u;
                        q.push(v);
                    } else {
                        if(p[u] != v) {
                            ans = min(ans, d[u] + d[v] - 1);
                        }
                    }
                }
            }
        }
        return ans == 1e9 ? -1 : ans;
    }
};

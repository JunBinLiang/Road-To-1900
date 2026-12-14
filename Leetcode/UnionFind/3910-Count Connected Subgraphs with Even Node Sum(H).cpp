int find(vector<int>& p, int u) {
    if(p[u] == u) {
        return u;
    }
    return p[u] = find(p, p[u]);
}

class Solution {
public:
    int evenSumSubgraphs(vector<int>& a, vector<vector<int>>& edges) {
        int n = a.size();
        int ans = 0;
        for(int st = 1; st < (1 << n); st++) {
            set<int> nodes;
            int sum = 0;
            for(int i = 0; i < n; i++) {
                if(st & (1 << i)) {
                    nodes.insert(i);
                    sum += a[i];
                }
            }
            if(sum % 2 == 1) continue;
            bool ok = true;
            vector<int> p(n);
            for(int i = 0; i < n; i++) p[i] = i;
            for(auto& e : edges) {
                int u = e[0], v = e[1];
                if(nodes.find(u) == nodes.end() || nodes.find(v) == nodes.end()) {
                    continue;
                }
                int r1 = find(p, u), r2 = find(p, v);
                if(r1 != r2) p[r1] = r2;
            }
            if(!ok) continue;
            int r = -1;
            for(auto node : nodes) {
                int root = find(p, node);
                if(r == -1) r = root;
                else if(r != root) ok = false;
            }
            if(ok) {
                ans++;
            }
        }
        return ans;
    }
};

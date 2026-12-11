int f(vector<int>& p, int u) {
    if(p[u] == u) {
        return u;
    }
    return p[u] = f(p, p[u]);
}

class Solution {
public:
    int minOperations(vector<int>& a) {
        map<int, int> mp;
        int id = 0;
        for(int i = 0; i < a.size(); i++) {
            if(mp.find(a[i]) == mp.end()) {
                mp[a[i]] = id++;
            }
        }

        for(int& x : a) {
            x = mp[x];
        }

        vector<int> p(id);
        for(int i = 0; i < p.size(); i++) {
            p[i] = i;
        }

        set<int> s(a.begin(), a.end());
        int l = 0, r = a.size() - 1;
        while(l <= r) {
            if(a[l] != a[r]) {
                int r1 = f(p, a[l]), r2 = f(p, a[r]);
                if(r1 != r2) {
                    p[r1] = r2;
                }
            }
            l++;
            r--;
        }

        map<int, set<int>> g;
        for(int x : a) {
            int r = f(p, x);
            g[r].insert(x);
        }

        int ans = 0;
        for(auto it = g.begin(); it != g.end(); it++) {
            ans += (it -> second).size() - 1;
        }
        return ans;
    }
};

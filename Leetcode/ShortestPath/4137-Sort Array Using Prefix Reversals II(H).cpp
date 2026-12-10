class Solution {
public:
    map<vector<int>, int> mp;
    map<int, vector<int>> rmp;
    int sortArray(vector<int>& a, vector<int>& pre, vector<int>& cost) {
        vector<int> b(a.begin(), a.end());
        std::sort(b.begin(), b.end());
        int id = 0;
        do {
            mp[b] = id;
            rmp[id] = b;
            id++;
        } while (next_permutation(b.begin(), b.end()));

        vector<int> dis(id + 10, 2e9);
        vector<bool> st(id + 10);
        dis[mp[a]] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, mp[a]});

        while(pq.size()) {
            auto p = pq.top(); pq.pop();
            int u = p.second;
            if(st[u]) continue;
            st[u] = true;
            vector<int> cur = rmp[u];
            for(int i = 0; i < pre.size(); i++) {
                int v = rev(cur, pre[i]);
                int w = cost[i];
                if(dis[u] + w < dis[v]) {
                    dis[v] = dis[u] + w;
                    pq.push({dis[v], v});
                }
            }
        }
        sort(a.begin(), a.end());
        if(dis[mp[a]] < 2e9) {
            return dis[mp[a]];
        }
        return -1;
    }

    int rev(vector<int>& a, int p) {
        vector<int> b(a.begin(), a.end());
        int l = 0, r = p - 1;
        while(l <= r) {
            swap(b[l], b[r]);
            l++;
            r--;
        }
        return mp[b];
    }
};

class Solution {
public:
    vector<long long> earliestActivationTimes(int n, vector<vector<int>>& edges, vector<int>& requiredSignals) {
        vector<vector<pair<int, int>>> g(n);
        for(auto& e : edges) {
            g[e[0]].push_back({e[1], e[2]});
        }

        //process edge in time order
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        for(auto& e : g[0]) {
            int v = e.first, w = e.second;
            pq.push({w, v});
        }

        vector<long long> ans(n, -1);
        ans[0] = 0; 
        requiredSignals[0] = 0;

        while(pq.size() > 0) {
            pair<long long, int> p = pq.top();
            pq.pop();
            long long t = p.first;
            int u = p.second;
            requiredSignals[u]--;
            if(requiredSignals[u] == 0) { //active
                ans[u] = t;
                for(auto& e : g[u]) {
                    int v = e.first; 
                    long long newt = t + e.second;
                    pq.push({newt, v});
                }
            }
        }
        return ans;
    }
};

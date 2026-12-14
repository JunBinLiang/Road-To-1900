class Solution {
public:
    int maxPerformance(int n, vector<int>& speed, vector<int>& efficiency, int k) {
        vector<pair<int, int>> a;
        for(int i = 0; i < n; i++) {
            a.push_back({efficiency[i], speed[i]});
        }
        sort(a.begin(), a.end());
        long long ans = 0;
        reverse(a.begin(), a.end());
        priority_queue<int, vector<int>, greater<int>> pq;
        long long s = 0;
        for(int i = 0; i < n; i++) {
            s += a[i].second;
            pq.push(a[i].second);
            if(pq.size() > k) {
                s -= pq.top();
                pq.pop();
            }
            ans = max(ans, s * a[i].first);
        }
        return ans % (1000000007);
    }
};

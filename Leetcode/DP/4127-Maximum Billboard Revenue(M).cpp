class Solution {
public:
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        int n = positions.size();
        vector<vector<long long>> dp(n, vector<long long>(3)), maxdp(n, vector<long long>(3));
        for(int i = 0; i < n; i++) {
            int p1 = find(positions, 0, i - 1, positions[i], gap);
            int p2 = find(positions, 0, i - 1, positions[i], gap * 2);

            if(p1 == -1) {
                dp[i][0] = max(dp[i][0], revenue[i] + 0ll);
            } else {
                dp[i][0] = max(dp[i][0], maxdp[p1][0] + revenue[i]);
                dp[i][2] = max(dp[i][2], maxdp[p1][2] + revenue[i]);
            }


            if(p2 == -1) {
                dp[i][1] = max(dp[i][1], (revenue[i] + 0ll) * boost);
            } else {
                dp[i][1] = max(dp[i][1], maxdp[p2][0] + (revenue[i] + 0ll) * boost);
                dp[i][2] = max(dp[i][2], maxdp[p2][1] + revenue[i]);
            }
            
            maxdp[i][0] = dp[i][0];
            maxdp[i][1] = dp[i][1];
            maxdp[i][2] = dp[i][2];
            if(i) {
                maxdp[i][0] = max(maxdp[i][0], maxdp[i - 1][0]);
                maxdp[i][1] = max(maxdp[i][1], maxdp[i - 1][1]);
                maxdp[i][2] = max(maxdp[i][2], maxdp[i - 1][2]);
            }
        }
        
        long long ans = 0;
        for(int i = 0; i < n; i++) {
            ans = max(ans, dp[i][0]);
            ans = max(ans, dp[i][1]);
            ans = max(ans, dp[i][2]);
        }
        return ans; 
    }

    int find(vector<int>& positions, int l, int r, int cur, int gap) {
        int ans = -1;
        while(l <= r) {
            int mid = l + (r - l) / 2;
            if(positions[mid] + gap <= cur) {
                ans = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return ans;
    }
};

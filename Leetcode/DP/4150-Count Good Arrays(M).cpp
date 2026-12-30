const int MOD = 1e9 + 7;
class Solution {
public:
    int countGoodArrays(vector<int>& a) {
        int n = a.size();
        int mx = *max_element(a.begin(), a.end());
        vector<vector<int>> dp(n, vector<int>(mx + 1));

        for(int i = 0; i < n; i++) {
            int x = a[i];
            if(i == 0) {
                for(int j = 1; j <= x; j++) {
                    dp[0][j] = 1;
                }
                continue;
            }
            for(int j = 1; j <= x; j++) {
                if(j + 1 < dp[0].size()) {
                    dp[i][j] += dp[i - 1][j + 1];
                    dp[i][j] %= MOD;
                }
                dp[i][j] += dp[i - 1][j - 1];
                dp[i][j] %= MOD;
                dp[i][j] += dp[i - 1][j];
                dp[i][j] %= MOD;
            }
        }

        int ans = 0;
        for(int i = 0; i <= mx; i++) {
            ans += dp.back()[i];
            ans %= MOD;
        }
        return ans;
    }
};

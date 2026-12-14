long long get(vector<long long>& pdp, int l, int r) {
    if(r < 0) return 1;
    long long ans = 0;
    if(l < 0) ans++;
    ans += pdp[r];
    if(l > 0) ans -= pdp[l - 1];
    if(ans < 0) ans += (1e9 + 7);
    return ans;
}

class Solution {
public:
    int countPartitions(vector<int>& a, int k) {
        const int MOD = 1e9 + 7;
        int n = a.size();
        vector<long long> dp(n), pdp(n);
        deque<pair<int, int>> mnq, mxq;
        for(int r = 0, l = 0; r < n; r++) {
            while(mxq.size() > 0 && a[r] >= mxq.back().first) mxq.pop_back();
            mxq.push_back({a[r], r});
            
            while(mnq.size() > 0 && a[r] <= mnq.back().first) mnq.pop_back();
            mnq.push_back({a[r], r});

            // adjust
            while(true) {
                while(mxq.size() > 0 && mxq.front().second < l) {
                    mxq.pop_front();
                }
                while(mnq.size() > 0 && mnq.front().second < l) {
                    mnq.pop_front();
                }

                if(mxq.front().first - mnq.front().first > k) {
                    if(mxq.front().second < mnq.front().second) {
                        l = mxq.front().second + 1;
                        mxq.pop_front();
                    } else {
                        l = mnq.front().second + 1;
                        mnq.pop_front();
                    }
                } else {
                    break;
                }
            }

            dp[r] = get(pdp, l - 1, r - 1);
            pdp[r] = dp[r];
            if(r) pdp[r] += pdp[r - 1];
            pdp[r] %= MOD;
        }
        return dp.back();
    }
};

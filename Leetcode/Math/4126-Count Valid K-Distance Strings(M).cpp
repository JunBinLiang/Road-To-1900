class Solution {
public:
    int countValidStrings(int n, int k) {
        long long ans = 1;
        const int MOD = 1e9 + 7;
        for(int i = 1; i <= n; i++) {
            if(i > k) {
                ans *= 25;
            } else {
                ans *= 26;
            }
            ans %= MOD;
        }
        return ans;
    }
};

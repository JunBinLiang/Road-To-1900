class Solution {
public:
    long long countPairs(vector<int>& a, int d) {
        long long ans = 0;
        for(int& x : a) {
            x = digit(x);
        }
        map<int, int> mp;
        for(int i = d; i < a.size(); i++) {
            mp[a[i - d]]++;
            ans += mp[a[i]];
        }
        return ans;
    }

    int digit(int x) {
        int ans = 0;
        while(x) {
            int d = x % 10;
            x /= 10;
            ans += d;
        }
        return ans;
    }
};

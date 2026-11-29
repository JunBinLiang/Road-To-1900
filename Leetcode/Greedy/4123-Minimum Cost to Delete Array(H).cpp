class Solution {
public:
    long long minCost(vector<int>& a) {
        int n = a.size();
        vector<int> neg, pos;
        for(int i = 1; i < n - 1; i++) {
            if(a[i] < 0) {
                neg.push_back(a[i]);
            } else {
                pos.push_back(a[i]);
            }
        }
        sort(neg.begin(), neg.end());
        reverse(neg.begin(), neg.end());
        sort(pos.begin(), pos.end());
        long long ans = a[0] + a.back();
        if(neg.size() % 2 == 0) {
            for(long long x : neg) {
                ans += x;
            }
        } else {
            if(pos.size() == 0) {
                for(int i = 1; i < neg.size(); i++) {
                    ans += neg[i];
                }
            } else {
                if(abs(neg[0]) > pos[0]) {
                    ans += pos[0];
                    for(int x : neg) ans += x;
                } else {
                    for(int i = 1; i < neg.size(); i++) {
                        ans += neg[i];
                    }
                }
            }
        }
        return ans;
    }
};

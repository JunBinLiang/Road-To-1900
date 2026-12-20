class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries) {
        int n = s.size();
        vector<vector<int>> a(26, vector<int>(26, -1));
        vector<int> L(n), R(n);
        for(int l = 0; l < 26; l++) {
            for(int r = l; r < 26; r++) {
                vector<int> cnt(26);
                int uni = 0;
                for(int i = 0; i < n; i++) {
                    int c = s[i] - 'a';
                    if(c < l || c > r) {

                    } else {
                        if(cnt[c] == 0) {
                            cnt[c] = 1;
                            uni++;
                        }
                    }
                    L[i] = uni;
                } 

                uni = 0;
                cnt = vector<int>(26);
                for(int i = n - 1; i >= 0; i--) {
                    int c = s[i] - 'a';
                    if(c < l || c > r) {

                    } else {
                        if(cnt[c] == 0) {
                            cnt[c] = 1;
                            uni++;
                        }
                    }
                    R[i] = uni;
                } 

                for(int i = 0; i < n - 1; i++) {
                    if(L[i] == R[i + 1]) {
                        a[l][r] = i;
                        break;
                    }
                }
            }
        }


        vector<int> ans;
        for(auto& q : queries) {
            int l = q[0] - 'a', r = q[1] - 'a';
            ans.push_back(a[l][r]);
        }
        return ans;
    }
};

class Solution {
public:
    int longestBalanced(string s) {
        int n = s.size();
        int ans = 0;
        int ps = 0;
        map<int, int> mp;
        for(int i = 0; i < n; i++) {
            if(s[i] == '0') ps--;
            else ps++;
            if(ps == 0) ans = max(ans, i + 1);
            if(mp.find(ps) == mp.end()) {
                mp[ps] = i;
            } else {
                ans = max(ans, i - mp[ps]);
            }
        }

        //with changes, find subarray sum = 2 or sum = -2
        string rev = s;
        reverse(rev.begin(), rev.end());
        ans = max(ans, f(s));
        ans = max(ans, f(rev));
        return ans;
    }

    int f(string& s) {
        int n = s.size();
        int zero = -1, one = -1;
        for(int i = 0; i < n; i++) {
            if(s[i] == '0') {
                if(zero == -1) zero = i;
            } else {
                if(one == -1) one = i;
            }
        }

        int ps = 0;
        int ans = 0;
        unordered_map<int, int> mp1, mp2;
        for(int i = 0; i < n; i++) {
            if(s[i] == '0') ps--;
            else ps++;

            int comp1 = ps - 2; // 2
            int comp2 = ps + 2; // -2
            
            if(mp1.find(comp1) != mp1.end()) {
                ans = max(ans, i - mp1[comp1]);
            }
            if(mp2.find(comp2) != mp2.end()) {
                ans = max(ans, i - mp2[comp2]);
            }
            if(zero != -1 && i >= zero && mp1.find(ps) == mp1.end()) mp1[ps] = i;
            if(one != -1 && i >= one && mp2.find(ps) == mp2.end()) mp2[ps] = i;
        }

        return ans;
    }
};

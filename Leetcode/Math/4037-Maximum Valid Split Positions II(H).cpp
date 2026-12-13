class Solution {
public:
    int maxValidSplits(vector<int>& a) {
        int n = a.size();
        vector<int> pf(n), sf(n);
        for(int i = 0; i < n; i++) {
            pf[i] = a[i];
            if(i > 0) pf[i] = __gcd(pf[i], pf[i - 1]);
        }
        for(int i = n - 1; i >= 0; i--) {
            sf[i] = a[i];
            if(i + 1 < n) sf[i] = __gcd(sf[i], sf[i + 1]);
        }

        int ans = 0;
        for(int i = 0; i < n - 1; i++) { //no removal
            if(pf[i] == sf[i + 1]) {
                ans++;
            }
        }

        vector<int> p;
        for(int i = 0; i < n; i++) {
            int j = i;
            while(j < n && pf[j] == pf[i]) {
                j++;
            }
            int l = i, r = j - 1;
            p.push_back(i);
            i = j - 1;
        }

        for(int i = n - 1; i >= 0; i--) {
            int j = i;
            while(j >= 0 && sf[j] == sf[i]) {
                j--;
            }
            p.push_back(i);
            i = j + 1;
        }

        for(int po : p) {
            //remove po
            vector<int> b;
            for(int i = 0; i < a.size(); i++) {
                if(i == po) continue;
                b.push_back(a[i]);
            }

            n = b.size();
            vector<int> pf1(n), sf1(n);
            for(int i = 0; i < n; i++) {
                pf1[i] = b[i];
                if(i > 0) pf1[i] = __gcd(pf1[i], pf1[i - 1]);
            }
            for(int i = n - 1; i >= 0; i--) {
                sf1[i] = b[i];
                if(i + 1 < n) sf1[i] = __gcd(sf1[i], sf1[i + 1]);
            }

            int cnt = 0;
            for(int i = 0; i < n - 1; i++) { //no removal
                if(pf1[i] == sf1[i + 1]) {
                    cnt++;
                }
            }
            ans = max(ans, cnt);
        }
        return ans;
    }
};

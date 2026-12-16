class Solution {
public:
    long long maxValue(vector<int>& a) {
        int n = a.size();
        long long ans = 0, s = 0;
        for(int i = 0; i < n; i++) {
            if(i % 2 == 0) s += a[i];
            else s -= a[i];
        }
        ans = s;

        long long ps = 0;
        long long emn = 1e16, omn = 1e16;
        vector<long long> p;
        for(int i = 0; i < n; i++) {
            if(i % 2 == 0) {
                ps -= 2 * a[i];
            } else {
                ps += 2 * a[i];
            }

            if(i % 2 == 1) {
                ans = max(ans, s + ps);
            }

            if(i % 2 == 0) {
                ans = max(ans, s + (ps - emn));
            } else {
                ans = max(ans, s + (ps - omn));
            }

            p.push_back(ps);
            if(i - 1 >= 0) {
                if((i - 1) % 2 == 0) emn = min(emn, p[i - 1]);
                else omn = min(omn, p[i - 1]);
            }
        }

        return ans;
    }
};

class Solution {
public:
    long long minCost(vector<int>& a) {
        int n = a.size();
        long long ans = 1e16;
        
        vector<int> L(n, -1), R(n, -1);
        vector<int> stk;
        for(int i = 0; i < n; i++) {
            while(stk.size() > 0 && a[i] != a[stk.back()]) {
                int index = stk.back(); 
                stk.pop_back();
                R[index] = i;
            }
            stk.push_back(i);
        }

        stk.clear();
        for(int i = n - 1; i >= 0; i--) {
            while(stk.size() > 0 && a[i] != a[stk.back()]) {
                int index = stk.back(); 
                stk.pop_back();
                L[index] = i;
            }
            stk.push_back(i);
        }

        for(int i = 1; i < n - 1; i++) {
            //make all equal to this elements
            int l = L[i], r = R[i];
            long long c1 = 0, c2 = 0;
            if(l != -1) {
                c1 = (a[i] + 0ll) * i;
            }
            if(r != -1) {
                int index = r - 1;
                c2 = (n - index - 1ll) * a[i];
            }
            ans = min(ans, c1 + c2);
        }
        return ans;
    }
};

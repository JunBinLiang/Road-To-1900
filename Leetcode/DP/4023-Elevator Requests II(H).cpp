const int N = 1550;
long long dp[N][N][2];

class Solution {
public:
    long long elevatorRequests(int n, int start, vector<int>& a) {
        n = a.size();
        for(int i = 0; i <= n; i++) {
            for(int j = 0; j <= n; j++) {
                dp[i][j][0] = dp[i][j][1] = -1;
            }
        }
        sort(a.begin(), a.end());
        int l = -1, r = -1;
        for(int i = 0; i < n; i++) {
            if(a[i] == start) {
                return dfs(a, i, i, 0);
            }
            if(a[i] < start) {
                l = i;
            } else if(a[i] > start) {
                if(r == -1) {
                    r = i;
                }
            }
        }

        long long ans = 1e18;
        if(l != -1) {
            ans = min(ans, (n + 0ll) * abs(a[l] - start) + dfs(a, l, l, 0));
        }
        if(r != -1) {
            ans = min(ans, (n + 0ll) * abs(a[r] - start) + dfs(a, r, r, 0));
        }
        return ans;
    }

    long long dfs(vector<int>& a, int l, int r, int d) {
        if(l == 0 && r == a.size() - 1) {
            return 0;
        }
        if(dp[l][r][d] != -1) {
            return dp[l][r][d];
        }

        long long ans = 1e18;
        
        int cur = -1; //current location
        if(d == 0) cur = a[l];
        else cur = a[r];
        int nonvisit = (a.size() - (r - l +            //cout << "gg1 " << l << " " << r << " " << d <<"  " <<  dis * nonvisit << endl;
            ans = min(ans, dis * nonvisit + dfs(a, l - 1, r, 0));
        }

        if(r != a.size() - 1) { // move to right
            long long dis = abs(a[r + 1] - cur);
            ans = min(ans, dis * nonvisit + dfs(a, l, r + 1, 1));
        }

        return dp[l][r][d] = ans;
    }
};

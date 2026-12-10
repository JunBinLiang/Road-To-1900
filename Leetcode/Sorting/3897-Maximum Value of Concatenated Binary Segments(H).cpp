const int MOD = 1e9 + 7;

bool comp(pair<int, int>& p1, pair<int, int>& p2) {
    if(p1.first == p2.first) {
        return p1.second < p2.second;
    }
    return p1.first > p2.first;
}

class Solution {
public:
    int maxValue(vector<int>& a, vector<int>& b) {
        int n = a.size();
        vector<pair<int, int>> vec;
        int one = 0;
        for(int i = 0; i < n; i++) {
            if(b[i] == 0) {
                one += a[i];
                continue;
            }
            vec.push_back({a[i], b[i]});
        }   
        sort(vec.begin(), vec.end(), comp);
        

        long long ans = 0;
        for(int i = 0; i < one; i++) {
            ans *= 2;
            ans += 1;
            ans %= MOD;
        }

        for(auto& p : vec) {
            int zero = p.second;
            int one = p.first;
            for(int i = 0; i < one; i++) {
                ans *= 2;
                ans += 1;
                ans %= MOD;
            }
            for(int i = 0; i < zero; i++) {
                ans *= 2;
                ans %= MOD;
            }
        }
        return ans;
    }
};

//1110  11100  11  110

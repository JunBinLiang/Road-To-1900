const int N = 3010;
queue<int> p1[N];
vector<int> p[N];

class Solution {
public:
    int longestSubarray(vector<int>& a, int k) {
         for(int i = 0; i <= k; i++) {
            while(p1[i].size() > 0) p1[i].pop();
            p[i].clear();
        } 

        int ans = 0;
        int n = a.size();
        //without
        int ps = 0;
        unordered_map<int, int> mp;
        for(int i = 0; i < n; i++) {
            ps += a[i];
            ps %= k;
            if(ps < 0) ps += k;
            p[ps].push_back(i);
            
            if(ps == 0) {
                ans = max(ans, i + 1);
            }
            if(mp.find(ps) == mp.end()) {
                mp[ps] = i;
            } else {
                ans = max(ans, i - mp[ps]);
            }
        }

        //modification
       
        for(int i = 0; i < n; i++) {
            int x = a[i];
            int dec = 2 * x - k; // how much it will decrease if we change
            dec %= k;
            if(dec < 0) dec += k;
            p1[dec].push(i);
        }

        p[0].push_back(-1);
        sort(p[0].begin(), p[0].end());
        unordered_map<int, vector<pair<int, int>>> query;
        for(int i = 0; i < k; i++) {
            if(p[i].size() == 0) continue;
            for(int j = 0; j < k; j++) {
                if(p[j].size() == 0) continue;
                int l = p[i][0], r = p[j].back(); 
                int len = r - l;
                int s = j - i;
                s %= k;
                if(s < 0) s += k;
                if(p1[s].size() > 0) {
                    query[l].push_back({r, s});
                }
            }
        }

        vector<int> allL;
        for(auto it = query.begin(); it != query.end(); it++) {
            allL.push_back(it -> first);
        }
        sort(allL.begin(), allL.end());
 
 
        for(int& l : allL) {
            vector<pair<int, int>>& vec = query[l];
            for(auto& p : vec) {
                int r = p.first, s = p.second;
                while(p1[s].size() > 0 && p1[s].front() <= l) p1[s].pop();
                if(p1[s].size() > 0) {
                    int first = p1[s].front();
                    if(first <= r) {
                        ans = max(ans, r - l);
                    }
                }
            }
        }

        return ans;
    }
};

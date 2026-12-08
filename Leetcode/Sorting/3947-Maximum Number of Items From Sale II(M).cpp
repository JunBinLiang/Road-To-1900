//return false if replace p1 first
struct Comp {
    bool operator()(const pair<int, int>& p1, const pair<int, int>& p2) {
        if(p1.second > 0 && p2.second > 0) {
            return p1.first > p2.first;
        } else if(p1.second > 0) {
            if(p2.first * 2 <= p1.first) {
                return true;
            }
            return false;
        } else if(p2.second > 0) {
            if(p1.first * 2 <= p2.first) {
                return false;
            }
            return true;

        } else {
            return p1.first > p2.first;
        }
    }
};

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& a, int k) {
        int n = a.size();
        vector<int> cnt(n + 1);
        for(auto& item : a) {
            cnt[item[0]]++;
        }

        vector<int> p(n + 1);
        for(int i = 1; i <= n; i++) {
            if(cnt[i] == 0) continue;
            for(int j = i; j <= n; j += i) {
                p[i] += cnt[j];
            }
            p[i]--;
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, Comp> pq;
        for(auto& item : a) {
            pq.push({item[1], p[item[0]]});
        }

        int ans = 0;
        while(k > 0 && pq.size() > 0) {
            pair<int, int> p = pq.top();
            pq.pop();
            int c = p.second, w = p.first;
            if(c == 0) {
                ans += (k / w);
                break;
            }
            if((w + 0ll) * c <= k) {
                k -= w * c;
                ans += 2 * c;
                pq.push({w, 0});
            } else {
                int take = k / w;
                ans += take * 2;
                k -= take * w;
            }
        }

        return ans;
    }
};

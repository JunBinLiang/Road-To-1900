bool comp(pair<int, int>& p1, pair<int, int>& p2) {
    if(p1.second == p2.second) {
        return p1.first < p2.first;
    }
    return p1.second < p2.second;
}

struct Q {
    int l, r, i;
    bool operator< (Q& other) {
        return r < other.r;
    }
};

struct In {
    int l, r, R;
    bool operator< (In& other) {
        return R < other.R;
    }
};

namespace SegmentTreeRangeAdd {
    struct Node { //Segment Tree for range update
        int l, r, add; long long s;
    } tr[100010 * 4];
    void build(int u) {
        if(tr[u].l == tr[u].r) return;
        int left = u * 2 + 1, right = u * 2 + 2;
        int l = tr[u].l, r = tr[u].r;
        int mid = l + (r - l) / 2;
        tr[left] = {l, mid, 0, 0};
        tr[right] = {mid + 1, r, 0, 0};
        build(left); build(right);
    }   

    void pushdown(int u) {
        if(tr[u].l == tr[u].r || tr[u].add == 0) return;
        int left = u * 2 + 1, right = u * 2 + 2;
        tr[left].s += ((tr[left].r - tr[left].l + 1ll) * tr[u].add);
        tr[right].s += ((tr[right].r - tr[right].l + 1ll) * tr[u].add);
        tr[right].add += tr[u].add;
        tr[left].add += tr[u].add;
        tr[u].add = 0;
    }

    void pushup(int u) {
        int left = u * 2 + 1, right = u * 2 + 2;
        tr[u].s = tr[left].s + tr[right].s;
    }

    void update(int u, int s, int e, int val) { 
        int l = tr[u].l, r = tr[u].r;
        if(l == s && r == e) {
            tr[u].add += val;
            tr[u].s += ((tr[u].r - tr[u].l + 1ll) * val); 
            return;
        }

        int mid = l + (r - l) / 2;
        int left = u * 2 + 1, right = u * 2 + 2;
        pushdown(u);

        if(e <= mid) {
            update(left, s, e, val);
        } else if(s >= mid + 1) {
            update(right, s, e, val);
        } else {
            update(left, s, mid, val);
            update(right, mid + 1, e, val);
        }
        pushup(u);
    }

    long long query(int u, int s, int e) { // query sum from [0 : l]
        int l = tr[u].l, r = tr[u].r;
        if(l == s && r == e){
            return tr[u].s;
        }
        pushdown(u);
        int mid = l + (r - l) / 2;
        int left = u * 2 + 1, right = u * 2 + 2;
        if(e <= mid){
            return query(left, s, e);
        } else if(s >= mid + 1) {
            return query(right, s, e);
        } else {
            return query(left, s, mid) + query(right, mid + 1, e);
        }
    }
}
using namespace SegmentTreeRangeAdd;

vector<In> all;
class Solution {
public:
    vector<long long> countSubarrays(vector<int>& a, vector<vector<int>>& queries) {
        int n = a.size();
        vector<pair<int, int>> andGroup, gcdGroup;
        all.clear();
        for(int i = 0; i < n; i++) {
            vector<pair<int, int>> newAndGroup, newGcdGroup;
            
            for(auto& p : andGroup) {
                p.second = p.second & a[i];
                int l = p.first;
            }
            for(auto& p : gcdGroup) {
                p.second = __gcd(p.second, a[i]);
                int l = p.first;
            }

            andGroup.push_back({i, a[i]});
            gcdGroup.push_back({i, a[i]});
            andGroup = process(andGroup);
            gcdGroup = process(gcdGroup);
            merge(i, andGroup, gcdGroup);
        }

        vector<Q> q;
        vector<long long> ans(queries.size());
        for(int i = 0; i < queries.size(); i++) {
            q.push_back({queries[i][0], queries[i][1], i});
        }
        
        tr[0] = {0, n};
        build(0);
        sort(q.begin(), q.end());
        sort(all.begin(), all.end());
        int j = 0;
        for(int i = 0; i < q.size(); i++) {
            int l = q[i].l, r = q[i].r, index = q[i].i;
            while(j < all.size() && all[j].R <= r) {
                update(0, all[j].l, all[j].r, 1);
                j++;
            }
            ans[index] = query(0, l, r);
        }
        return ans;
    }

    vector<pair<int, int>> process(vector<pair<int, int>>& a) {
        sort(a.begin(), a.end(), comp);
        vector<pair<int, int>> ans;
        for(int i = 0; i < a.size(); i++) {
            int j = i;
            int L = a[i].first;
            while(j < a.size() && a[j].second == a[i].second) {
                L = min(L, a[j].first);
                j++;
            }
            ans.push_back({L, a[i].second});
            i = j - 1;
        }
        return ans;
    }

    void merge(int end, vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
        unordered_map<int, pair<int, int>> mp;
        for(int i = 0; i < a.size(); i++) {
            int L = a[i].first;
            int R = end;
            if(i + 1 < a.size()) R = a[i + 1].first - 1;
            mp[a[i].second] = {L, R};
        }

        for(int i = 0; i < b.size(); i++) {
            int L = b[i].first;
            int R = end;
            if(i + 1 < b.size()) R = b[i + 1].first - 1;
            int g = b[i].second;
            if(mp.find(g) != mp.end()) {
                //find intersection
                pair<int, int> inter = cross(mp[g], {L, R});
                if(inter.first != -1) {
                    all.push_back({inter.first, inter.second, end});
                }
            }
        }
    }

    pair<int, int> cross(pair<int, int> p1, pair<int, int> p2) {
        if(p1.first > p2.first) swap(p1, p2);
        if(p1.second < p2.first) return {-1, -1};
        return {max(p1.first, p2.first), min(p1.second, p2.second)};
    }
};

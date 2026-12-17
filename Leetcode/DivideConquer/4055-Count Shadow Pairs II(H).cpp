     const int FENWICK_SIZE = 100000 + 100;
    struct Fenwick {
        int tree[FENWICK_SIZE];
        int sz;
        void init(int n) {
            sz = n;
            for(int i = 0; i <= n + 1; i++) tree[i] = 0;
        }

        void update(int i, int val) {
            i++;
            while(i < sz){
            tree[i] += val;
            i += (i & -i);
            }
        }

        int pre(int i) {
            int sum = 0;
            while(i > 0){
            sum += tree[i];
            i -= ( i & -i);
            }
            return sum;
        }
        int query(int i, int j) {
            return pre(j + 1) - pre(i);
        }
    } tr;


int ans = 0, id = 1;
class Solution {
public:
    int shadowPairs(vector<int>& a) {
        int n = a.size();
        vector<int> b(a.begin(), a.end());
        sort(b.begin(), b.end());
        id = 1;
        map<int, int> rk;
        for(int x : b) {
            if(rk.find(x) == rk.end()) {
                rk[x] = id++;
            }
        }

        for(int& x : a) {
            x = rk[x];
        }

        tr.init(id + 5);
        //
        ans = 0;
        divide(a, 0, a.size() - 1);
        return ans;

    }

    vector<int> divide(vector<int>& nums, int l, int r) {
        if(l == r) {
            return {nums[l]};
        }
        int mid = l + (r - l) / 2;
        vector<int> L = divide(nums, l, mid);
        vector<int> R = divide(nums, mid + 1, r);
        vector<int> a(L.size(), id + 2), b(R.size());
        vector<pair<int, int>> LL, RR;
       
        set<int> s;
        for(int i = L.size() - 1; i >= 0; i--) {
            auto it = s.upper_bound(L[i]);
            if(it != s.end()) {
                a[i] = *it;
            }
            s.insert(L[i]);
            LL.push_back({L[i], a[i]});
        }

        s.clear();
        for(int i = 0; i < R.size(); i++) {
            auto it = s.upper_bound(R[i] - 1);
            if(it != s.begin()) {
                it--;
                b[i] = *it;
            }
            s.insert(R[i]);
            RR.push_back({R[i], b[i]});
        }

        sort(LL.begin(), LL.end());
        sort(RR.begin(), RR.end());

    
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        int idx1 = 0;
        int cnt = 0;
        for(int i = 0; i < R.size(); i++) {
            int lrange = RR[i].second, rrange = RR[i].first - 1;
            while(idx1 < L.size() && LL[idx1].first < RR[i].first) {
                pair<int, int> p = {LL[idx1].second, LL[idx1].first};
                tr.update(p.second, 1);
                pq.push(p);
                idx1++;
            }
            while(pq.size() > 0 && RR[i].first > pq.top().first) {
                pair<int, int> p = pq.top();
                pq.pop();
                tr.update(p.second, -1);
            }
            cnt += tr.query(lrange, rrange);
        }
        ans += cnt;

        while(pq.size() > 0) {
            pair<int, int> p = pq.top();
            pq.pop();
            tr.update(p.second, -1);
        }

        //merge back
        for(int x : R) {
            L.push_back(x);
        }
        return L;
    }
};

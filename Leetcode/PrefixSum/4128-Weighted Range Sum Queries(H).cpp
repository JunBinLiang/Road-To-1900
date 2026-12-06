namespace Fenwick {
    const int FENWICK_SIZE = 100000 + 100;
    struct Fenwick {
        long long tree[FENWICK_SIZE];
        int sz;
        void init(int n) {
            sz = n;
            for(int i = 0; i <= n + 1; i++) tree[i] = 0;
        }

        void update(int i, long long val) {
            i++;
            while(i < sz){
                tree[i] += val;
                i += (i & -i);
            }
        }

        long long pre(int i) {
            long long sum = 0;
            while(i > 0){
                sum += tree[i];
                i -= ( i & -i);
            }
            return sum;
        }
        long long query(int i, int j) {
            return pre(j + 1) - pre(i);
        }
    } tr1, tr2;
}
using namespace Fenwick;

class Solution {
public:
    vector<long long> rangeWeightedSum(vector<int>& a, vector<vector<int>>& queries) {
        int n = a.size();
        tr1.init(n + 1);
        tr2.init(n + 1);
        for(int i = 0; i < n; i++) {
            tr1.update(i, (i + 1ll) * a[i]);
            tr2.update(i, a[i]);
        }

        vector<long long> ans;
        for(auto& q : queries) {
            int op = q[0];
            if(op == 1) {
                int index = q[1], val = q[2];
                long long old1 = tr1.query(index, index);
                long long old2 = tr2.query(index, index);
                tr1.update(index, -old1);
                tr2.update(index, -old2);
                tr1.update(index, (index + 1ll) * val);
                tr2.update(index, val);
            } else {
                int l = q[1], r = q[2];
                long long tot = tr1.query(l, r);
                tot -= ((l + 0ll) * (tr2.query(l, r)));
                ans.push_back(tot);
            }
        }
        return ans;
    }
};

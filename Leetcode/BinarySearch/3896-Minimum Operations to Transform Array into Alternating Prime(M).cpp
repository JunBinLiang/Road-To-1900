const int N = 1e5 + 10;
bool done = false;
bool isp[N];
vector<int> p, np;
void init() {
    if(done) {
        return;
    }
    done = true;
    memset(isp, 0, sizeof isp);
    np.push_back(1);
    for(int i = 2; i < N; i++) {
        if(isp[i]) {
            np.push_back(i);
            continue;
        }
        p.push_back(i);
        for(int j = i; j < N; j += i) {
            isp[j] = true;
        }
    }
}

class Solution {
public:
    int minOperations(vector<int>& a) {
        init();
        int ans = 0;
        for(int i = 0; i < a.size(); i++) {
            int x = a[i];
            if(i % 2 == 0) {
                ans += find(p, x) - x;
            } else {   
                ans += find(np, x) - x;
            }
        }
        return ans;
    }

    int find(vector<int>& a, int x) {
        int l = 0, r = a.size() - 1;
        int ans = -1;
        while(l <= r) {
            int mid = l + (r - l) / 2;
            if(a[mid] >= x) {
                ans = a[mid];
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }
};

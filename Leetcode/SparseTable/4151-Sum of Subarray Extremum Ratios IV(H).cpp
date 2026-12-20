vector<vector<int>> st1, st2;
int find1(int l, int r, int val) {
    int index = l;
    for(int i = 19; i >= 0; i--) {
        if((index + (1 << i) - 1) > r) {
            continue;
        } else {
            if(st1[index][i] > val) {
                // do nothing
            } else {
                index += (1 << i);
            }
        }
    }
    return index;
}

int find2(int l, int r, int val) {
    int index = r;
    for(int i = 19; i >= 0; i--) {
        if((index - (1 << i) + 1) < l) {
            continue;
        } else {
            if(st2[index][i] > val) {
                // do nothing
            } else {
                index -= (1 << i);
            }
        }
    }
    return index;
}

class Solution {
public:
    long long extremumRatioSum(vector<int>& a) {
        int n = a.size();
        long long ans = 0;
        vector<int> L(n, -1), R(n, n);
        vector<int> stk;
        for(int i = 0; i < n; i++) {
            while(stk.size() > 0 && a[i] < a[stk.back()]) {
                int index = stk.back();
                stk.pop_back();
                R[index] = i;
            }
            stk.push_back(i);
        }

        stk.clear();
        for(int i = n - 1; i >= 0; i--) {
            while(stk.size() > 0 && a[i] < a[stk.back()]) {
                int index = stk.back();
                stk.pop_back();
                L[index] = i;
            }
            stk.push_back(i);
        }

        st1 = vector<vector<int>>(n, vector<int>(20));
        st2 = vector<vector<int>>(n, vector<int>(20));
        for(int i = 0; i < n; i++) {
            st1[i][0] = a[i];
            st2[i][0] = a[i];
        }
        for(int j = 1; j < 20; j++) {
            for(int i = 0; i < n; i++) {
                if((i + (1 << (j - 1))) < n) {
                    st1[i][j] = max(st1[i][j - 1], st1[i + (1 << (j - 1))][j - 1]);
                }
            }
        }

        for(int j = 1; j < 20; j++) {
            for(int i = n - 1; i >= 0; i--) {
                if((i - (1 << (j - 1))) >= 0) {
                    st2[i][j] = max(st2[i][j - 1], st2[i - (1 << (j - 1))][j - 1]);
                }
            }
        }

        for(int i = 0; i < n; i++) {
            int l = L[i] + 1, r = R[i] - 1;
            ans++;
            int curl = i, curr = i;
            while(true) {
                if(curl == l && curr == r) {
                    break;
                }
                if(curl == l) {
                    int sz = i - curl + 1;
                    int val = a[curr + 1] / a[i];
                    int lrange = a[i] * val, rrange = a[i] * (val + 1) - 1; 
                    int index = find1(curr + 1, r, rrange);
                    ans += (index - curr - 1ll) * (sz) * val;
                    curr = index - 1;
                } else if(curr == r) {
                    int sz = curr - i + 1;
                    int val = a[curl - 1] / a[i];
                    int lrange = a[i] * val, rrange = a[i] * (val + 1) - 1; 
                    int index = find2(l, curl - 1, rrange);
                    ans += (curl - index - 1ll) * (sz) * val;
                    curl = index + 1;
                } else {
                    int val1 = a[curl - 1] / a[i];
                    int val2 = a[curr + 1] / a[i];
                    int val = min(val1, val2);
                    int lrange = a[i] * val, rrange = a[i] * (val + 1) - 1; 
                    if(val1 < val2) { //search left
                        int sz = curr - i + 1;
                        int index = find2(l, curl - 1, rrange);
                        ans += (curl - index - 1ll) * (sz) * val;
                        curl = index + 1;
                    } else { // search right
                        int sz = i - curl + 1;
                        int index = find1(curr + 1, r, rrange);
                        ans += (index - curr - 1ll) * (sz) * val;
                        curr = index - 1;
                    }
                }
            }
        }
        return ans;
    }
};

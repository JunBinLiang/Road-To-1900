class Solution {
public:
    vector<int> rearrangeArray(vector<int>& a, long long k) {
        long long s = 0;
        for(int x : a) {
            s += x;
        }
        if(s == k) {
            return {};
        }
        if(s < k) {
            return a;
        }

        int n = a.size();
        sort(a.begin(), a.end());
        s = 0;
        for(int i = 0; i < n; i++) {
            s += a[i];
            if(s == k) {
                if(a[i] != a[n - 1]) {
                    swap(a[i], a[n - 1]);
                    return a;
                }

                int index = -1;
                for(int j = 0; j < i; j++) {
                    if(a[j] < a[i]) {
                        index = j;
                    }
                }
                if(index == -1) {
                    return {};
                }
                swap(a[index], a[n - 1]);
                return a;
            }
        }
        return a;
    }
};

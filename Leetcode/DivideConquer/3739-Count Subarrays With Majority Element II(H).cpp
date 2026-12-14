long long ans = 0;
class Solution {
public:
    long long countMajoritySubarrays(vector<int>& nums, int target) {
        int sum = 0;
        ans = 0;
        vector<pair<int, int>> a;
        for(int i = 0; i < nums.size(); i++) {
            if(nums[i] == target) {
                sum++;
            } else {
                sum--;
            }
            a.push_back({sum, i});
            if(sum > 0) ans++;
        }

        //subarray sum > 0
        // p[j] - p[i] > 0 && j > i
        divide(a, 0, nums.size() - 1);
        return ans;
    }

    vector<pair<int, int>> divide(vector<pair<int, int>>& a, int l, int r) {
        if(l == r) {
            return {a[l]};
        }
        int mid = l + (r - l) / 2;
        vector<pair<int, int>> L = divide(a, l, mid);
        vector<pair<int, int>> R = divide(a, mid + 1, r);
        int i = 0, j = 0;
        vector<pair<int, int>> b;
        int sz = 0;
        while(i < L.size() && j < R.size()) {
            if(L[i].first < R[j].first) {
                b.push_back(L[i++]);
                sz++;
            } else if(R[j].first < L[i].first) {
                b.push_back(R[j++]);
                ans += sz;
            } else {
                b.push_back(R[j++]);
                ans += sz;
            }
        }
        while(i < L.size()) {
            sz++;
            b.push_back(L[i++]);
        }
        while(j < R.size()) {
            b.push_back(R[j++]);
            ans += sz;
        }
        return b;
    }


};

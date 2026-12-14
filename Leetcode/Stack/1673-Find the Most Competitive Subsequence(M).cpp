class Solution {
public:
    vector<int> mostCompetitive(vector<int>& a, int k) {
        vector<int> stk;
        int n = a.size();
        for(int i = 0; i < n; i++) {
            while(stk.size() > 0 && a[i] < stk.back() && (stk.size() + (n - i - 1)) >= k) {
                stk.pop_back();
            }
            stk.push_back(a[i]);
        }
        while(stk.size() > k) stk.pop_back();
        return stk;
    }
};

class Solution {
public:
    int countGroups(vector<int>& position, vector<int>& speed, int distance) {
        int n = position.size();
        vector<int> a;
        for(int i = 0; i < n; i++) {
            int j = i + 1;
            while(j < n && position[j] - position[j - 1] <= distance) {
                j++;
            }
            a.push_back(speed[j - 1]);
            i = j - 1;
        }

        vector<int> stk;
        for(int i = 0; i < a.size(); i++) {
            while(stk.size() > 0 && a[i] < stk.back()) {
                stk.pop_back();
            }
            stk.push_back(a[i]);
        }
        return stk.size();
    }
};

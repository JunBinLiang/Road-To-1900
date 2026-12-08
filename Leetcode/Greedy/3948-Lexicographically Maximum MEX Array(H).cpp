class Solution {
public:
    vector<int> maximumMEX(vector<int>& a) {
        int n = a.size();
        unordered_map<int, queue<int>> mp;
        for(int i = 0; i < n; i++) {
            mp[a[i]].push(i);
        }

        vector<int> ans;
        for(int i = 0; i < n; i++) {
            int curIndex = i;
            int mex = 0;
            while(mp[mex].size() > 0) {
                queue<int>& q = mp[mex];
                if(q.front() > curIndex) {
                    curIndex = q.front();
                } else {
                    // before the index
                }
                while(q.size() > 0 && q.front() <= curIndex) {
                    q.pop();
                }
                mex++;
            }

            for(int j = 0; j < mex; j++) {
                while(mp[j].size() > 0 && mp[j].front() <= curIndex) {
                    mp[j].pop();
                }
            }
            i = curIndex;
            ans.push_back(mex);
        }
        return ans;
    }
};

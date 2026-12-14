class Solution {
public:
    bool isTransformable(string s, string t) {
        int n = s.size();
        vector<queue<int>> pos(10);
        for(int i = 0; i < n; i++) {
            pos[s[i] - '0'].push(i);
        }

        for(int i = 0; i < n; i++) {
            //find the smallest position t
            int d = t[i] - '0';
            if(pos[d].size() == 0) return false;
            int p = pos[d].front(); 
            pos[d].pop();
            for(int j = 0; j < d; j++) {
                if(pos[j].size() > 0 && pos[j].front() < p) { // can not move
                    return false;
                }
            }
        }
        return true;
    }
};

class Solution {
public:
    int findMirrorException(vector<int>& a) {
        set<int> s(a.begin(), a.end());
        for(int x : a) {
            int y = rev(x);
            if(s.find(y) == s.end()) {
                return x;
            }
        }
        return -1;
    }

    int rev(int n) {
        int ans = 0;
        while(n) {
            int d = n % 10;
            n /= 10;
            ans = ans * 10 + d;
        }
        return ans;
    }
};

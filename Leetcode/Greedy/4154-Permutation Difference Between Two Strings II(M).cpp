class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        long long ans = 0;
        map<char, vector<int>> mp1, mp2;
        for(int i = 0; i < s.size(); i++) {
            mp1[s[i]].push_back(i);
            mp2[t[i]].push_back(i);
        }

        for(auto it = mp1.begin(); it != mp1.end(); it++) {
            vector<int> v1 = it -> second;
            vector<int> v2 = mp2[it -> first];
            for(int j = 0; j < v1.size(); j++) {
                ans += abs(v1[j] - v2[j]);
            }
        }
        
        return ans;
    }
};

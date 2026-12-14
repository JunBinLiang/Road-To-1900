bool comp(vector<int>& a, vector<int> & b) {
    return a[1] < b[1];
}
class Solution {
public:
    int scheduleCourse(vector<vector<int>>& a) {
        sort(a.begin(), a.end(), comp);
        priority_queue<int> pq;
        int s = 0;
        for(auto& p : a) {
            if(s + p[0] <= p[1]) {
                s += p[0];
                pq.push(p[0]);
            } else {
                if(pq.size() > 0 && p[0] < pq.top()) {
                    s -= pq.top();
                    pq.pop();
                    s += p[0];
                    pq.push(p[0]);
                }
            }
        }
        return pq.size();
    }
};

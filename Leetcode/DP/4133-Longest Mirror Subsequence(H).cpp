bool ldp[52][52][2010], rdp[52][52][2010];
class Solution {
public:
    int longestMirrorSubsequence(vector<int>& a) {
        int n = a.size();
        for(int i = 0; i <= n; i++) {
            for(int j = 0; j <= n; j++) {
                for(int k = 0; k < 2010; k++) {
                    ldp[i][j][k] = rdp[i][j][k] = false;
                }
            }
        }
        
        const int SHIFT = 1000;
        for(int i = 0; i < n; i++) {
            int x = a[i];
            ldp[i][1][SHIFT + x] = true;
            if(i) {
                for(int cnt = 1; cnt <= i; cnt++) {
                    for(int j = 1; j < 2010; j++) {
                        if(ldp[i - 1][cnt][j]) {
                            ldp[i][cnt + 1][j + x] = true;
                        }
                    }
                }

                for(int cnt = 1; cnt <= i; cnt++) {
                    for(int j = 1; j < 2010; j++) {
                        ldp[i][cnt][j] |= ldp[i - 1][cnt][j];
                    }
                }
            }
        } 

        for(int i = n - 1; i >= 0; i--) {
            int x = a[i];
            rdp[i][1][SHIFT + x] = true;
            if(i + 1 < n) {
                for(int cnt = 1; cnt <= (n - i + 1); cnt++) {
                    for(int j = 1; j < 2010; j++) {
                        if(rdp[i + 1][cnt][j]) {
                            rdp[i][cnt + 1][j + x] = true;
                        }
                    }
                }

                for(int cnt = 1; cnt <= (n - i + 1); cnt++) {
                    for(int j = 1; j < 2010; j++) {
                        rdp[i][cnt][j] |= rdp[i + 1][cnt][j];
                    }
                }
            }
        }   

        int ans = 1;
        for(int i = 0; i < n - 1; i++) {
            for(int s = 1; s < 2010; s++) {
                for(int cnt = 1; cnt <= i + 1; cnt++) {
                    if(ldp[i][cnt][s] && rdp[i + 1][cnt][s]) {
                        ans = max(ans, cnt * 2);
                    }
                }
            }
        }

        for(int mid = 1; mid < n - 1; mid++) {
            for(int s = 1; s < 2010; s++) {
                for(int cnt = 1; cnt <= mid + 1; cnt++) {
                    if(ldp[mid - 1][cnt][s] && rdp[mid + 1][cnt][s]) {
                        ans = max(ans, cnt * 2 + 1);
                    }
                }
            }
        }
        return ans;
    }

    
};

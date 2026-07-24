class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        const int MAXX = 2048;

        vector<vector<bool>> dp(4, vector<bool>(MAXX, false));
        dp[0][0] = true;

        for (int val : nums) {
            for (int cnt = 2; cnt >= 0; cnt--) {
                for (int x = 0; x < MAXX; x++) {
                    if (dp[cnt][x]) {
                        dp[cnt + 1][x ^ val] = true;
                    }
                }
            }
        }

        vector<bool> seen(MAXX, false);

        // Triplets with repeated indices produce existing values.
        for (int val : nums)
            seen[val] = true;

        // Triplets with three distinct indices.
        for (int x = 0; x < MAXX; x++) {
            if (dp[3][x])
                seen[x] = true;
        }

        int ans = 0;
        for (bool v : seen)
            if (v) ans++;

        return ans;
    }
};
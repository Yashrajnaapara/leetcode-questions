
class Solution {
public:
    int minimumChanges(string s, int k) {
        int n = s.size();
        const int INF = 1e9;

        // Precompute substring costs
        vector<vector<int>> cost(n, vector<int>(n, INF));

        for (int len = 2; len <= n; len++) {

            // Find all valid divisors
            for (int d = 1; d < len; d++) {

                if (len % d != 0) continue;

                // Calculate changes for every starting index
                for (int l = 0; l + len <= n; l++) {

                    int changes = 0;

                    // Check each group
                    for (int r = 0; r < d; r++) {

                        int left = l + r;
                        int right = l + len - d + r;

                        while (left < right) {
                            if (s[left] != s[right]) {
                                changes++;
                            }

                            left += d;
                            right -= d;
                        }
                    }

                    cost[l][l + len - 1] =
                        min(cost[l][l + len - 1], changes);
                }
            }
        }

        // DP
        vector<vector<int>> dp(
            n + 1, vector<int>(k + 1, INF)
        );

        dp[0][0] = 0;

        for (int parts = 1; parts <= k; parts++) {

            for (int i = 2 * parts; i <= n; i++) {

                for (int t = 2 * (parts - 1); t <= i - 2; t++) {

                    if (dp[t][parts - 1] == INF)
                        continue;

                    dp[i][parts] = min(
                        dp[i][parts],
                        dp[t][parts - 1] + cost[t][i - 1]
                    );
                }
            }
        }

        return dp[n][k];
    }
};

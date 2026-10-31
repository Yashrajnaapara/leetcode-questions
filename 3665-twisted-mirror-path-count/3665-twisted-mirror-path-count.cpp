class Solution {
public:
    int uniquePaths(vector<vector<int>>& grid) {
        const long long MOD = 1e9 + 7;

        int m = grid.size();
        int n = grid[0].size();

        // dp[i][j][0] = ways reaching (i,j) while moving RIGHT
        // dp[i][j][1] = ways reaching (i,j) while moving DOWN
        vector<vector<array<long long, 2>>> dp(
            m, vector<array<long long, 2>>(n, {0, 0})
        );

        // First move from (0,0)
        if (n > 1)
            dp[0][1][0] = 1;

        if (m > 1)
            dp[1][0][1] = 1;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (i == 0 && j == 0)
                    continue;

                long long right = dp[i][j][0];
                long long down = dp[i][j][1];

                if (grid[i][j] == 0) {

                    // Normal cell:
                    // Can move either RIGHT or DOWN.

                    long long ways = (right + down) % MOD;

                    if (j + 1 < n) {
                        dp[i][j + 1][0] =
                            (dp[i][j + 1][0] + ways) % MOD;
                    }

                    if (i + 1 < m) {
                        dp[i + 1][j][1] =
                            (dp[i + 1][j][1] + ways) % MOD;
                    }

                } else {

                    // Mirror cell

                    // Entered from LEFT (moving RIGHT)
                    // => turn DOWN
                    if (i + 1 < m) {
                        dp[i + 1][j][1] =
                            (dp[i + 1][j][1] + right) % MOD;
                    }

                    // Entered from ABOVE (moving DOWN)
                    // => turn RIGHT
                    if (j + 1 < n) {
                        dp[i][j + 1][0] =
                            (dp[i][j + 1][0] + down) % MOD;
                    }
                }
            }
        }

        return (dp[m - 1][n - 1][0] +
                dp[m - 1][n - 1][1]) % MOD;
    }
};

class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();

        multiset<int> lo, hi;
        long long sl = 0, sh = 0;

        vector<long long> cost(n - x + 1);

        // Maintain lower and upper halves.
        auto balance = [&]() {
            while (lo.size() > hi.size() + 1) {
                int v = *lo.rbegin();
                lo.erase(prev(lo.end()));
                sl -= v;

                hi.insert(v);
                sh += v;
            }

            while (lo.size() < hi.size()) {
                int v = *hi.begin();
                hi.erase(hi.begin());
                sh -= v;

                lo.insert(v);
                sl += v;
            }
        };

        auto add = [&](int v) {
            if (lo.empty() || v <= *lo.rbegin()) {
                lo.insert(v);
                sl += v;
            } else {
                hi.insert(v);
                sh += v;
            }

            balance();
        };

        auto remove = [&](int v) {
            auto it = lo.find(v);

            if (it != lo.end()) {
                lo.erase(it);
                sl -= v;
            } else {
                it = hi.find(v);
                hi.erase(it);
                sh -= v;
            }

            balance();
        };

        // Step 1: Calculate cost for every window.
        for (int i = 0; i < n; i++) {
            add(nums[i]);

            if (i >= x) {
                remove(nums[i - x]);
            }

            if (i >= x - 1) {
                long long median = *lo.rbegin();

                cost[i - x + 1] =
                    median * lo.size() - sl +
                    sh - median * hi.size();
            }
        }

        // Step 2: DP.
        const long long INF = LLONG_MAX / 4;

        vector<vector<long long>> dp(
            n + 1, vector<long long>(k + 1, INF)
        );

        dp[0][0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= k; j++) {

                // Option 1: Skip current element.
                dp[i][j] = dp[i - 1][j];

                // Option 2: Select a window of size x.
                if (j > 0 && i >= x &&
                    dp[i - x][j - 1] != INF) {

                    dp[i][j] = min(
                        dp[i][j],
                        dp[i - x][j - 1] + cost[i - x]
                    );
                }
            }
        }

        return dp[n][k];
    }
};

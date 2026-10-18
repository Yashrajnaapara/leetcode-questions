class Solution {
    static const int MOD = 1'000'000'007;
    vector<vector<long long>> comb;

    long long dfs(const vector<int>& nums) {
        int n = nums.size();

        // Empty, single-node, or two-node subtree
        if (n <= 2) return 1;

        vector<int> left, right;

        // First element is the BST root
        for (int i = 1; i < n; i++) {
            if (nums[i] < nums[0]) {
                left.push_back(nums[i]);
            } else {
                right.push_back(nums[i]);
            }
        }

        int L = left.size();
        int R = right.size();

        // Choose positions for left-subtree elements
        long long ways = comb[L + R][L];

        ways = ways * dfs(left) % MOD;
        ways = ways * dfs(right) % MOD;

        return ways;
    }

public:
    int numOfWays(vector<int>& nums) {
        int n = nums.size();

        // Precompute binomial coefficients
        comb.assign(n + 1, vector<long long>(n + 1, 0));

        for (int i = 0; i <= n; i++) {
            comb[i][0] = comb[i][i] = 1;

            for (int j = 1; j < i; j++) {
                comb[i][j] =
                    (comb[i - 1][j - 1] +
                     comb[i - 1][j]) % MOD;
            }
        }

        // Subtract 1 to exclude the original ordering
        return (dfs(nums) - 1 + MOD) % MOD;
    }
};
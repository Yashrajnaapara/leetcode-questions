class Solution {
public:
    vector<int> validSequence(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();

        // exact[i] = maximum prefix length of word2
        // that can be matched exactly using word1[i...]
        vector<int> exact(n + 1, 0);

        // Build exact suffix information.
        // exact[i] tells us how many characters from the
        // remaining word2 can be matched exactly.
        for (int i = n - 1; i >= 0; i--) {
            exact[i] = exact[i + 1];

            if (exact[i + 1] < m &&
                word1[i] == word2[m - 1 - exact[i + 1]]) {
                exact[i]++;
            }
        }

        // dp[i] = maximum number of characters of word2
        // that can be matched using word1[i...]
        // with at most one mismatch.
        vector<int> dp(n + 1, 0);

        for (int i = n - 1; i >= 0; i--) {
            // Don't use word1[i]
            dp[i] = dp[i + 1];

            // Use word1[i] as an exact match
            if (dp[i + 1] < m &&
                word1[i] == word2[m - 1 - dp[i + 1]]) {
                dp[i] = max(dp[i], dp[i + 1] + 1);
            }

            // Use word1[i] as the one allowed mismatch
            if (exact[i + 1] < m) {
                dp[i] = max(dp[i], exact[i + 1] + 1);
            }
        }

        vector<int> ans;

        int j = 0;
        bool mismatchUsed = false;

        for (int i = 0; i < n && j < m; i++) {

            int remaining = m - j - 1;

            // Case 1: exact match
            if (word1[i] == word2[j]) {

                bool possible;

                if (mismatchUsed) {
                    // No mismatch left.
                    possible = exact[i + 1] >= remaining;
                } else {
                    // We may still use one mismatch later.
                    possible = dp[i + 1] >= remaining;
                }

                if (possible) {
                    ans.push_back(i);
                    j++;
                }
            }

            // Case 2: mismatch
            else if (!mismatchUsed) {

                // Use this index as the one mismatch.
                // Everything after it must match exactly.
                if (exact[i + 1] >= remaining) {
                    ans.push_back(i);
                    j++;
                    mismatchUsed = true;
                }
            }
        }

        if (j != m)
            return {};

        return ans;
    }
};
class Solution {
public:
    int maxActiveSectionsAfterTrade(string s) {
        string t = "1" + s + "1";
        int m = t.size();

        int originalOnes = 0;
        for (char c : s)
            if (c == '1') originalOnes++;

        vector<pair<char, int>> blocks;

        // Run-length encoding
        for (int i = 0; i < m;) {
            int j = i;
            while (j < m && t[j] == t[i]) j++;
            blocks.push_back({t[i], j - i});
            i = j;
        }

        int ans = originalOnes;

        // Check every removable 1-block
        for (int i = 1; i + 1 < (int)blocks.size(); i++) {
            if (blocks[i].first == '1' &&
                blocks[i - 1].first == '0' &&
                blocks[i + 1].first == '0') {

                int leftZero = blocks[i - 1].second;
                int rightZero = blocks[i + 1].second;

                ans = max(ans, originalOnes + leftZero + rightZero);
            }
        }

        return ans;
    }
};
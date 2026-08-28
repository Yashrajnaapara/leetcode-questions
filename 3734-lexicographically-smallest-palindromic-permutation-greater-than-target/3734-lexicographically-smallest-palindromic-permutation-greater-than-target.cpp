class Solution {
public:
    string lexPalindromicPermutation(string s, string target) {
        int n = s.size();
        vector<int> cnt(26, 0);
        for (char ch : s) cnt[ch - 'a']++;

        int numOdd = 0;
        char midChar = 0;
        for (int c = 0; c < 26; c++) {
            if (cnt[c] % 2 == 1) { numOdd++; midChar = 'a' + c; }
        }
        bool nOdd = (n % 2 == 1);
        if (nOdd && numOdd != 1) return "";
        if (!nOdd && numOdd != 0) return "";

        int h = n / 2;
        vector<int> half(26, 0);
        for (int c = 0; c < 26; c++) half[c] = cnt[c] / 2;

        string targetHalf = target.substr(0, h);

        // ---- Case B: P == targetHalf exactly ----
        {
            vector<int> tcnt(26, 0);
            for (char ch : targetHalf) tcnt[ch - 'a']++;
            bool match = true;
            for (int c = 0; c < 26; c++) if (tcnt[c] != half[c]) { match = false; break; }
            if (match) {
                string F = targetHalf;
                if (nOdd) F.push_back(midChar);
                string rev = targetHalf;
                reverse(rev.begin(), rev.end());
                F += rev;
                if (F > target) return F;
            }
        }

        // ---- Case A: diverge at some position i ----
        vector<vector<int>> remainAt(h + 1, vector<int>(26, 0));
        remainAt[0] = half;
        int maxFeasible = h;
        bool feasible = true;
        for (int i = 0; i < h; i++) {
            remainAt[i + 1] = remainAt[i];
            if (feasible) {
                int idx = targetHalf[i] - 'a';
                if (remainAt[i][idx] > 0) {
                    remainAt[i + 1][idx]--;
                } else {
                    feasible = false;
                    maxFeasible = i;
                }
            }
        }

        int startI = min(h - 1, maxFeasible);
        for (int i = startI; i >= 0; i--) {
            vector<int>& rem = remainAt[i];
            int tch = targetHalf[i] - 'a';
            int chosen = -1;
            for (int c = tch + 1; c < 26; c++) {
                if (rem[c] > 0) { chosen = c; break; }
            }
            if (chosen != -1) {
                string P = targetHalf.substr(0, i);
                P.push_back(char('a' + chosen));
                vector<int> rem2 = rem;
                rem2[chosen]--;
                for (int c = 0; c < 26; c++)
                    for (int k = 0; k < rem2[c]; k++) P.push_back(char('a' + c));

                string F = P;
                if (nOdd) F.push_back(midChar);
                string rev = P;
                reverse(rev.begin(), rev.end());
                F += rev;
                return F;
            }
        }

        return "";
    }
};
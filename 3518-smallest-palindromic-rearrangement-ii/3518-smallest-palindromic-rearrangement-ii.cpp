class Solution {
public:
    const long long MAX = 1000001;

    string smallestPalindrome(string s, int k) {
        vector<int> cnt(26, 0);
        for (char c : s)
            cnt[c - 'a']++;

        if (!isPalindromePossible(cnt))
            return "";

        vector<int> halfCnt(26, 0);
        char mid = '\0';

        for (int i = 0; i < 26; i++) {
            halfCnt[i] = cnt[i] / 2;
            if (cnt[i] % 2)
                mid = char('a' + i);
        }

        long long totalPerm = countArrangements(halfCnt);

        if (k > totalPerm)
            return "";

        string left = generateLeftHalf(halfCnt, k);

        string right = left;
        reverse(right.begin(), right.end());

        if (mid)
            return left + string(1, mid) + right;

        return left + right;
    }

private:
    bool isPalindromePossible(vector<int>& cnt) {
        int odd = 0;
        for (int x : cnt)
            if (x & 1)
                odd++;
        return odd <= 1;
    }

    string generateLeftHalf(vector<int>& halfCnt, int k) {
        int halfLen = 0;
        for (int x : halfCnt)
            halfLen += x;

        string left;

        for (int pos = 0; pos < halfLen; pos++) {
            for (int i = 0; i < 26; i++) {
                if (halfCnt[i] == 0)
                    continue;

                halfCnt[i]--;

                long long ways = countArrangements(halfCnt);

                if (ways >= k) {
                    left.push_back(char('a' + i));
                    break;
                } else {
                    k -= ways;
                    halfCnt[i]++;
                }
            }
        }

        return left;
    }

    long long countArrangements(vector<int>& cnt) {
        int total = 0;
        for (int x : cnt)
            total += x;

        long long res = 1;

        for (int freq : cnt) {
            res *= nCk(total, freq);

            if (res >= MAX)
                return MAX;

            total -= freq;
        }

        return res;
    }

    long long nCk(int n, int k) {
        if (k > n)
            return 0;

        k = min(k, n - k);

        long long res = 1;

        for (int i = 1; i <= k; i++) {
            res = res * (n - i + 1) / i;

            if (res >= MAX)
                return MAX;
        }

        return res;
    }
};
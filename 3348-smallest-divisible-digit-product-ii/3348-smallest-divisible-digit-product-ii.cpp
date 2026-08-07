class Solution {
public:
    const int INF = 1e9;

    struct State {
        int a, b, c, d;
    };

    int A, B, C, D;

    vector<State> factor = {
        {0, 0, 0, 0}, // 0
        {0, 0, 0, 0}, // 1
        {1, 0, 0, 0}, // 2
        {0, 1, 0, 0}, // 3
        {2, 0, 0, 0}, // 4
        {0, 0, 1, 0}, // 5
        {1, 1, 0, 0}, // 6
        {0, 0, 0, 1}, // 7
        {3, 0, 0, 0}, // 8
        {0, 2, 0, 0}  // 9
    };

    vector<int> dp;

    int getId(int a, int b, int c, int d) {
        return (((a * (B + 1) + b) * (C + 1) + c) * (D + 1) + d);
    }

    State useDigit(State need, int digit) {
        need.a = max(0, need.a - factor[digit].a);
        need.b = max(0, need.b - factor[digit].b);
        need.c = max(0, need.c - factor[digit].c);
        need.d = max(0, need.d - factor[digit].d);

        return need;
    }

    void buildDP() {

        int totalStates = (A + 1) * (B + 1) * (C + 1) * (D + 1);

        dp.assign(totalStates, INF);

        dp[getId(0, 0, 0, 0)] = 0;

        /*
            dp[a][b][c][d] =
            minimum number of digits needed to
            satisfy at least a,b,c,d factors.
        */

        for (int a = 0; a <= A; a++) {
            for (int b = 0; b <= B; b++) {
                for (int c = 0; c <= C; c++) {
                    for (int d = 0; d <= D; d++) {

                        if (a == 0 && b == 0 && c == 0 && d == 0)
                            continue;

                        int curId = getId(a, b, c, d);

                        for (int digit = 2; digit <= 9; digit++) {

                            int na = max(0, a - factor[digit].a);

                            int nb = max(0, b - factor[digit].b);

                            int nc = max(0, c - factor[digit].c);

                            int nd = max(0, d - factor[digit].d);

                            int prevId = getId(na, nb, nc, nd);

                            if (dp[prevId] != INF) {
                                dp[curId] = min(dp[curId], dp[prevId] + 1);
                            }
                        }
                    }
                }
            }
        }
    }

    /*
        Construct lexicographically smallest string
        of EXACTLY len digits that satisfies need.
    */
    string buildSuffix(State need, int len) {

        if (dp[getId(need.a, need.b, need.c, need.d)] > len) {
            return "";
        }

        string ans;

        for (int pos = 0; pos < len; pos++) {

            int remaining = len - pos - 1;

            for (int digit = 1; digit <= 9; digit++) {

                State next = useDigit(need, digit);

                int required = dp[getId(next.a, next.b, next.c, next.d)];

                if (required <= remaining) {

                    ans.push_back('0' + digit);
                    need = next;

                    break;
                }
            }
        }

        return ans;
    }

    bool isValid(string& num, State need) {

        for (char ch : num) {

            int digit = ch - '0';

            if (digit == 0)
                return false;

            need = useDigit(need, digit);
        }

        return need.a == 0 && need.b == 0 && need.c == 0 && need.d == 0;
    }

    string smallestNumber(string num, long long t) {

        // ------------------------------------------
        // 1. Factorize t
        // ------------------------------------------

        A = B = C = D = 0;

        while (t % 2 == 0) {
            A++;
            t /= 2;
        }

        while (t % 3 == 0) {
            B++;
            t /= 3;
        }

        while (t % 5 == 0) {
            C++;
            t /= 5;
        }

        while (t % 7 == 0) {
            D++;
            t /= 7;
        }

        // If another prime factor exists,
        // no digit 1..9 can provide it.
        if (t != 1)
            return "-1";

        // ------------------------------------------
        // 2. Build DP
        // ------------------------------------------

        buildDP();

        State required = {A, B, C, D};

        int minimumDigits = dp[getId(A, B, C, D)];

        if (minimumDigits == INF)
            return "-1";

        // ------------------------------------------
        // 3. num itself
        // ------------------------------------------

        if (isValid(num, required))
            return num;

        int n = num.size();

        /*
            prefixNeed[i] =
            factors still required after
            taking num[0 ... i-1].
        */

        vector<State> prefixNeed(n + 1);

        prefixNeed[0] = required;

        vector<bool> zeroFree(n + 1, true);

        for (int i = 0; i < n; i++) {

            int digit = num[i] - '0';

            if (digit == 0)
                zeroFree[i + 1] = false;
            else
                zeroFree[i + 1] = zeroFree[i];

            prefixNeed[i + 1] = useDigit(prefixNeed[i], digit);
        }

        // ------------------------------------------
        // 4. Try same length
        // ------------------------------------------

        for (int i = n - 1; i >= 0; i--) {

            // Prefix must contain no zero.
            if (!zeroFree[i])
                continue;

            int currentDigit = num[i] - '0';

            /*
                Increase this digit minimally.
            */
            for (int digit = currentDigit + 1; digit <= 9; digit++) {

                State need = useDigit(prefixNeed[i], digit);

                int remaining = n - i - 1;

                /*
                    Can the suffix of length 'remaining'
                    satisfy the remaining factors?
                */
                if (dp[getId(need.a, need.b, need.c, need.d)] <= remaining) {

                    string ans = num.substr(0, i);

                    ans.push_back('0' + digit);

                    ans += buildSuffix(need, remaining);

                    return ans;
                }
            }
        }

        // ------------------------------------------
        // 5. Same length impossible
        // ------------------------------------------

        /*
            IMPORTANT:

            We need at least n+1 digits because
            same length failed.

            But we ALSO need at least minimumDigits
            digits to satisfy t.

            Therefore:
        */

        int len = max(n + 1, minimumDigits);

        /*
            Since this is longer than num,
            the smallest possible first digit is 1.
        */

        State need = required;

        string ans;

        for (int pos = 0; pos < len; pos++) {

            int remaining = len - pos - 1;

            for (int digit = 1; digit <= 9; digit++) {

                State next = useDigit(need, digit);

                if (dp[getId(next.a, next.b, next.c, next.d)] <= remaining) {

                    ans.push_back('0' + digit);

                    need = next;

                    break;
                }
            }
        }

        return ans;
    }
};
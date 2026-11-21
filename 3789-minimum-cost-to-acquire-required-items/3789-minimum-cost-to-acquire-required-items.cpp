class Solution {
public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        long long common = min(need1, need2);
        long long extra = abs(need1 - need2);

        long long pairCost = min(1LL * costBoth, 1LL * cost1 + cost2);

        long long remainingCost;

        if (need1 > need2) {
            remainingCost = min(1LL * cost1, 1LL * costBoth);
        } else {
            remainingCost = min(1LL * cost2, 1LL * costBoth);
        }

        return common * pairCost + extra * remainingCost;
    }
};
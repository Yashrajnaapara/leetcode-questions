
class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        vector<long long> squares;

        // Store the square of every element
        for (int x : nums) {
            squares.push_back(1LL * x * x);
        }

        // Sort squares in descending order
        sort(squares.begin(), squares.end(), greater<long long>());

        long long score = 0;
        int n = nums.size();
        int positiveCount = (n + 1) / 2;

        // Largest squares get positive signs
        // Remaining squares get negative signs
        for (int i = 0; i < n; i++) {
            if (i < positiveCount) {
                score += squares[i];
            } else {
                score -= squares[i];
            }
        }

        return score;
    }
};

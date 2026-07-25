class Solution {
public:
    int maxProduct(int n) {
        int d;
        int first = INT_MIN;
        int second = INT_MIN;
        while (n > 0) {
            d = n % 10;
            if (d > first) {
                second = first;
                first = d;
            } else if (second < d) {
                second = d;
            }
            n /= 10;
        }
        return first * second;
    }
};

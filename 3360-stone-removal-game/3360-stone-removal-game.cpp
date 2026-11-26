class Solution {
public:
    bool canAliceWin(int n) {
        int s = 10;
        if (n < 10)
            return false;
        while (n>=s) {
            n = n - s;
            s = s - 1;
        }
        if (s % 2 == 0) {
            return false;
        } else {
            return true;
        }
    }
};
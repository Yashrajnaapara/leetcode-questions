class Solution {
public:
    int smallestNumber(int n, int t) {
        int i = n;
        while (i >= n) {
            int product = n/10;
            if(i>=1 && i<10)product =i;
            else if(i>=10 && i<100)product *= (i%10);
            else{product = 0;}
            if(product%t==0)return i;
            i++;
        }
        return -1;
    }
};
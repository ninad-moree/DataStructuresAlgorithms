/*
    An ugly number is a positive integer that is divisible by a, b, or c. Given four integers n, a, b, and c, return the nth ugly number.

    Example 1:
    Input: n = 3, a = 2, b = 3, c = 5
    Output: 4
    Explanation: The ugly numbers are 2, 3, 4, 5, 6, 8, 9, 10... The 3rd is 4.
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lcm(int a, int b) {
        return (a / __gcd(a, b)) * b;
    }

    long long countUgly(long long x, int a, int b, int c, long long lcmAB, long long lcmBC, long long lcmCA, long long lcmABC) {
        long long num1 = x / a + x / b + x / c;
        long long num2 = x / lcmAB + x / lcmBC + x / lcmCA;
        long long num3 = x / lcmABC;

        return num1 - num2 + num3;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long lcmAB = lcm((long long)a, (long long)b);
        long long lcmBC = lcm((long long)b, (long long)c);
        long long lcmCA = lcm((long long)c, (long long)a);
        long long lcmABC = lcm(lcmAB, (long long)c);

        long long low = 1;
        long long high = 2000000000LL;

        while(low < high) {
            long long mid = low + (high - low) / 2;

            if(countUgly(mid, a, b, c, lcmAB, lcmBC, lcmCA, lcmABC) >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return (int)low;
    }
};
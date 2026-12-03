/*
    You are given an integer array nums. Split the array into exactly two subarrays, left and right, such that left is strictly increasing and right is strictly decreasing.
    Return the minimum possible absolute difference between the sums of left and right. If no valid split exists, return -1.

    Example 1:
    Input: nums = [1,3,2]
    Output: 2
    Explanation:
    i	left	right	Validity	left sum	right sum	Absolute difference
    0	[1]	[3, 2]	Yes	1	5	|1 - 5| = 4
    1	[1, 3]	[2]	Yes	4	2	|4 - 2| = 2
    Thus, the minimum absolute difference is 2.
*/

//  check

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long splitArray(vector<int>& nums) {
        int n = nums.size();
        vector<long long> prefix(n);
        vector<bool> inc(n, false);
        vector<bool> dec(n, false);

        prefix[0] = nums[0];
        inc[0] = true;
        dec[n-1] = true;

        for(int i=1; i<n; i++) {
            inc[i] = inc[i - 1] && nums[i] > nums[i - 1];
            prefix[i] = prefix[i - 1] + nums[i];
        }

        for(int i=n-2; i>=0; i--) 
            dec[i] = dec[i + 1] && nums[i] > nums[i + 1];

        long long sum = prefix[n - 1];

        long long ans = LLONG_MAX;
        for(int i=0; i<n; i++) {
            if(inc[i] && dec[i+1]) 
                ans = min(ans, llabs(2 * prefix[i] - sum));
        }

        return ans == LLONG_MAX ? -1 : ans;
    }
};
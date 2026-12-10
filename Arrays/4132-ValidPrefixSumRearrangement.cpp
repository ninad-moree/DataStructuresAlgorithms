/*
    You are given an integer array nums and an integer k. A rearrangement of nums is called valid if no prefix sum is equal to k.
    Return any valid rearrangement of nums. If no valid rearrangement exists, return an empty array.

    Example 1:
    Input: nums = [3,1,4,2], k = 5
    Output: [1,2,3,4]
    Explanation: One of the valid rearrangements of nums is [1, 2, 3, 4]. The prefix sums for this arrangement are 1, 3, 6, and 10, none of which are equal to k = 5.
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums, long long k) {
        int n = nums.size();
        sort(nums.begin(), nums.end());

        vector<long long> prefix(n);
        prefix[0] = nums[0];

        for(int i=1; i<n; i++)
            prefix[i] = prefix[i-1] + nums[i];

        int idx = -1;

        if(prefix[n-1] == k)
            return {};

        for(int i=0; i<n; i++) {
            if(prefix[i] == k) {
                idx = i;
                break;
            }
        }

        if(idx == -1)
            return nums;

        if(nums[idx] != nums[n-1])
            swap(nums[idx], nums[n-1]);
        else {
            if(nums[0] == nums[idx])
                return {};
            rotate(nums.begin(), nums.begin() + 1, nums.end());
        }

        return nums;
    }
};
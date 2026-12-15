/*
    You are given a 0-indexed m x n binary matrix land where a 0 represents a hectare of forested land and a 1 represents a hectare of farmland.
    To keep the land organized, there are designated rectangular areas of hectares that consist entirely of farmland. These rectangular areas are called groups. No two groups 
    are adjacent, meaning farmland in one group is not four-directionally adjacent to another farmland in a different group. land can be represented by a coordinate system 
    where the top left corner of land is (0, 0) and the bottom right corner of land is (m-1, n-1). Find the coordinates of the top left and bottom right corner of each group of
    farmland. A group of farmland with a top left corner at (r1, c1) and a bottom right corner at (r2, c2) is represented by the 4-length array [r1, c1, r2, c2]. Return a 2D 
    array containing the 4-length arrays described above for each group of farmland in land. If there are no groups of farmland, return an empty array. You may return the 
    answer in any order.

    Example 1:
    Input: land = [[1,0,0],[0,1,1],[0,1,1]]
    Output: [[0,0,0,0],[1,1,2,2]]
    Explanation: The first group has a top left corner at land[0][0] and a bottom right corner at land[0][0]. The second group has a top left corner at land[1][1] and a bottom 
    right corner at land[2][2].
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    void dfs(int x, int y, int& r1, int& c1, int& r2, int& c2, vector<vector<int>>& land) {
        int n = land.size();
        int m = land[0].size();

        if(x < 0 || x >= n || y < 0 || y >= m)
            return;

        int dx[] = {1, -1, 0, 0};
        int dy[] = {0, 0, 1, -1};

        if(land[x][y] == 1) {
            land[x][y] = 2;

            r1 = min(r1, x);
            c1 = min(c1, y);

            r2 = max(r2, x);
            c2 = max(c2, y);

            for(int i=0; i<4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];

                dfs(nx, ny, r1, c1, r2, c2, land);
            }
        }
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<int>> ans;

        for(int i=0; i<land.size(); i++) {
            for(int j=0; j<land[0].size(); j++) {
                if(land[i][j] == 1) {
                    int r1 = i;
                    int c1 = j;
                    int r2 = i;
                    int c2 = j;

                    dfs(i, j, r1, c1, r2, c2, land);

                    ans.push_back({r1, c1, r2, c2});
                }
            }
        }

        return ans;
    }
};
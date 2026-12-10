/*
    You are given a 2D integer array grid of size m × n and an integer array target of length 2, where target = [tr, tc] represents the target cell. Each cell (r, c) has four 
    directions: Up, Down, Left, and Right. An open direction indicates a side of the cell through which movement is allowed, while a closed direction prevents movement. These 
    directions are defined by a 4-bit integer mask grid[r][c], where a set bit indicates that the direction is open:
    Bit Position	Value	Direction
    0	            1	    Up
    1	            2	    Right
    2	            4	    Down
    3	            8	    Left
    You can move from a cell to an adjacent cell through an open direction. For any two adjacent cells, their shared side is either open in both cells or closed in both cells.
    You can enter the grid only through a boundary cell that has an open direction pointing outside the grid. Entering the grid or moving between adjacent cells costs 1 step.
    Return the minimum number of steps required to reach cell target, or -1 if it cannot be reached.

    Example 1:
    Input: grid = [[3,12,0],[0,3,8]], target = [1,2]
    Output: 4
    Explanation: The open directions for relevant cells along the path are:
    grid[0][0] = 3 (0011) → Up, Right. grid[0][1] = 12 (1100) → Down, Left. grid[1][1] = 3 (0011) → Up, Right. grid[1][2] = 8 (1000) → Left.
    The optimal path to reach target = [1, 2] is: Enter cell (0, 0) from outside through its Up opening (1 step).
    Move Right to cell (0, 1) (1 step). Move Down to cell (1, 1) (1 step). Move Right to cell (1, 2) (1 step).
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        int n = grid.size();
        int m = grid[0].size();

        queue<pair<int,int>> q;
        vector<vector<int>> dist(n, vector<int>(m, -1));

        for (int j = 0; j < m; j++) {
            // Up
            if (grid[0][j] & 1) { 
                dist[0][j] = 1;   
                q.push({0, j});
            } 
            // Down
            if (grid[n-1][j] & 4) { 
                if (dist[n-1][j] == -1) { 
                    dist[n-1][j] = 1; 
                    q.push({n-1, j}); 
                } 
            } 
        }
        for (int i = 0; i < n; i++) {
            // Left
            if (grid[i][0] & 8) { 
                if (dist[i][0] == -1) { 
                    dist[i][0] = 1; 
                    q.push({i, 0}); 
                } 
            }     
            // Right  
            if (grid[i][m-1] & 2) { 
                if (dist[i][m-1] == -1) { 
                    dist[i][m-1] = 1; 
                    q.push({i, m-1}); 
                } 
            }
        }

        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};
        int bit[4] = {1, 2, 4, 8};

        while(!q.empty()) {
            int x = q.front().first;
            int y = q.front().second;
            q.pop();

            if(x == target[0] && y == target[1])
                return dist[x][y];

            for(int i=0; i<4; i++) {
                if(!(grid[x][y] & bit[i]))
                    continue;

                int nx = x + dx[i];
                int ny = y + dy[i];

                if(nx < 0 || nx >= n || ny < 0 || ny >= m)
                    continue;
                if(dist[nx][ny] != -1)
                    continue;

                dist[nx][ny] = 1 + dist[x][y];
                q.push({nx, ny});
            }
        }

        return -1;
    }
};
#include <stdio.h>
#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <unordered_map>
#include <queue>

using namespace std;
//LRUD order
vector<vector<int>> directions{{0,-1},{0,1},{-1,0},{1,0}};
vector<vector<char>> access = {
    {'-','F','L'},
    {'-','7','J'},
    {'|','F','7'},
    {'|','L','J'}
};
unordered_map<int, char> traces = {
    {0b1100, '-'},  // Left, Right
    {0b0011, '|'},  // Up, Down
    {0b0101, 'F'},  // Right, Down
    {0b1001, '7'},  // Left, Down
    {0b0110, 'L'},  // Right, Up
    {0b1010, 'J'}   // Left, Up
};
unordered_map<char, int> base = {
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13}
};
unordered_map<char, int> connections = {
    {'-', 0b1100},
    {'|', 0b0011},
    {'F', 0b0101},
    {'7', 0b1001},
    {'L', 0b0110},
    {'J', 0b1010}
};

int n;
int m;

bool checkConnections(vector<vector<char>>& grid) {
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    queue<pair<int, int>> q;

    q.push({0, 0});
    visited[0][0] = true;

    int count = 0;
    int total = 0;

    // Count all trace tiles
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (connections.count(grid[i][j]))
                ++total;
        }
    }

    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();

        ++count;
        int mask = connections.at(grid[i][j]);
        for (int k = 0; k < 4; ++k) {
            // Check whether this trace opens in direction k
            if (!(mask & (1 << (3-k)))) continue;
            int y = i + directions[k][0];
            int x = j + directions[k][1];
            if (y < 0 || y >= n || x < 0 || x >= m)
                return false;
            // Check reciprocal connection
            if (find(access[k].begin(), access[k].end(),
                     grid[y][x]) == access[k].end())
                return false;
            if (visited[y][x]) continue;
            visited[y][x] = true;
            q.push({y, x});
        }
    }

    return count == total;
}
vector<char> checkTile(vector<vector<char>>& grid, int i, int j){    
    int cost = 1;
    vector<char> candidates;
    int confirmed = 0;
    int possible = 0;

    for(int k=0; k<4; ++k){
        int d0 = i + directions[k][0];
        int d1 = j + directions[k][1];
        confirmed <<= 1;
        possible <<= 1;
        // if in range 
        if(d0 < 0 || d0 >= n || d1 < 0 || d1 >= m) continue;
        // mark direction as an opening if the direction it is in matching the node it needs
        else if (find(access[k].begin(),access[k].end(), grid[d0][d1]) != access[k].end()){
            confirmed |= 1;
            possible |= 1;
        }
        else if(grid[d0][d1] == '.'){
            possible |= 1;
        }
    }
    // choose node to replace with given possible and confirmed masks
    for(auto& [mask,c] : traces){
        if((mask&confirmed) == confirmed && (mask&possible) == mask){
            candidates.push_back(c);
        }
    }
    return candidates;
}
bool propogate(vector<vector<char>>& grid) {
    bool changed = true;

    while (changed) {
        changed = false;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (grid[i][j] != '.') continue;

                vector<char> candidates = checkTile(grid, i, j);
                if (candidates.empty()) return false;
                if (candidates.size() == 1) {
                    grid[i][j] = candidates[0];
                    changed = true;
                }
            }
        }
    }
    return true;
}
bool dfs(vector<vector<char>>& grid){
    if(!propogate(grid)) return false;

    // recursively explore if this board works
    for(int i=0; i<n; ++i){
        for(int j=0; j<m; j++){
            if (grid[i][j] != '.') continue;
            vector<char> candidates = checkTile(grid, i, j);
            for (char c : candidates){
                vector<vector<char>> next = grid;
                next[i][j] = c;
                if(dfs(next)){
                    grid = next;
                    return true;
                }
            }
            return false;
        }
    }
    // implement another bfs to see if the whole circuit is a loop
    return checkConnections(grid);
}
int main(){
     // read file
    ifstream file("input.txt");
    string line;
    vector<vector<char>> grid;
    while(getline(file,line)){
        vector<char> hehe;
        for (char c : line){
            hehe.push_back(c);
        }
        grid.push_back(hehe);
    }
    // part 2: i guess i try constraint propogation but branched?
    n = grid.size();
    m = grid[0].size();
    dfs(grid);

    long long total = 0;
    // run through agaun for final cost 
    for(int i=0; i<n; ++i){
        for(int j=0; j<m; ++j){
            cout << grid[i][j];
             total += base[grid[i][j]] * (1LL + (i*1LL) + (j*1000LL));
        }
        cout << endl;
    }
    cout << "total cost: " << total << endl;
}

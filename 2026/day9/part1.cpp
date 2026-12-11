rinclude <stdio.h>
#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <unordered_map>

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
    // part 1: deduce any damaged nodes
    // this question is so unclear and contrdicts itself, but im just gonna assume that it wants me to go through each node and just check where the is 2 other available traces around the trace and connect them, doesnt matter if it works or not i guess
    int n = grid.size(), m = grid[0].size();
    bool changed = true;
    // constraint propogation seems like running one round is not enough
    while (changed){
        changed = false;
        for(int i =0; i<n; ++i){
            for(int j=0; j<m; ++j){
                int cost = 1;
                // damaged traces
                if (grid[i][j] != '.') continue;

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
                vector<char> candidates;
                for(auto& [mask,c] : traces){
                    if((mask&confirmed) == confirmed && (mask&possible) == mask){
                        candidates.push_back(c);
                    }
                }
                if(candidates.size() == 1){
                    grid[i][j] = candidates[0];
                    changed = true;
                }
            }
        }
    }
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

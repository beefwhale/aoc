#include <stdio.h>
#include <set>
#include <algorithm>
#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <map>

using namespace std;

int main(){
    // find the number of squares the map contains
    // each square = 4 corner and each corner can be used more than once.
    // 1 square = 4 equal sides
    // 1: traverse the treee map and iterate the size of the map for coordinates
    // 2: for each tree we interate each other coord to a constant of k to check if they are also trees
    // x,y * x+k,y * x,y+k * x+k,y+k  = tree!
    // 3: ensure that we dont repeat square by checking backwards

    
    // read file
    ifstream file("input.txt");
    string line;
    map<vector<int>, bool> trees;
    int x = 0, y = 0;
    while(getline(file,line)){
        y = 0;
        for(char c : line){
            if (c == '#'){
                trees[{y,x}] = true;
            }
            ++y;
        }
        ++x;
    }

    int n = max(y,x); // disgusting reusing of vars lol
    set<vector<int>> squares;  
    // 1: traverse the tree map
    for (const auto& [key,value] : trees){
        y = key[0];
        x = key[1];
        // 2: traverse every coordinate after for smaller
        // current corner a, searching for b c d
        for(int i = 1; i < n-min(y,x); ++i){
            // b c d check 
            //cout << "checking: " << i << endl;
            if(trees.count({y,x+i}) > 0 && trees.count({y+i,x}) > 0 && trees.count({y+i,x+i}) > 0){
                vector<int> square = {y,x,y+i,x+i};
                squares.insert(square);
                // cout << "square at coordinate y x to yi xi: " << y << " " << x  << " " << y+i << " " << x+i  << endl;
            }
        }
    }
    cout << "squares: " << squares.size() << endl;
    // part 2: also catch rotated squares
    // 1: find corner a and corner b
    // 2: calculate the corner c and d that of a rotated square at their dy and dx difference
    // 3: divide final cost by 4 since each edge is performed 4 times since each tree traverses over each tree and i dont check for repeats lul
    int rotated_squares = 0; 
    for (const auto& [a,value] : trees){
        int ay = a[0], ax = a[1];
        for(const auto& [b,value] : trees){
            int by = b[0], bx = b[1];
            if(a == b) continue;
            // find corner c and corner d with c = +dx,-dy and d likewise
            int Dy = by-ay, Dx = bx-ax;
            if(trees.count({ay+Dx,ax-Dy}) > 0 && trees.count({by+Dx,bx-Dy}) > 0){
                ++rotated_squares;
                // cout << "rotated square at coordinate ay ax to dy dx: " << ay << " " << ax  << " " << by+Dx << " " << bx-Dy << endl;
            }
        }   
    }

    cout << "all squares: " << rotated_squares/4 << endl;
    return 0;
}

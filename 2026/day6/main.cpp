#include <stdio.h>
#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <cmath>

using namespace std;
vector<vector<int>> directions{{1,0},{0,1}};

int main(){
     // read file
    ifstream file("input.txt");
    string line;
    unordered_map<int, vector<int>> manual;
    int max_val=0;
    while(getline(file,line)){
        stringstream ss(line);
        int key;
        string token;
        getline(ss, token, '-');
        key = stoi(token);
        max_val = max(max_val,key);
        while(getline(ss, token, ',')){
            int val = stoi(token);
            manual[key].push_back(val);
            manual[val].push_back(key);
            max_val = max(max_val,val);
        }
    }
    // part 1
    // find the middle of the graph and return the id
    // 1; corner of the grid has indegress of 2
    // 2; find the middle furthest from the edge
    // 3: the middle node should have the same traversal as every corner
    vector<int> corner;
    int n = manual.size();
    cout << "n: " << n << endl; 
    // identify corner nodes
    for (const auto& [key,nodes] : manual){
        if(nodes.size() <= 2){
            corner.push_back(key);
            cout << "corner: " << key << endl;
        }
    }
    // part 1
    // for each corner of the grid, bfs traverse to every node and record how many edges it takes to get there
    array<vector<int>,4> travel;
    queue<int> q;
    for (int i=0; i<4; ++i){
        vector<bool> visited(max_val, false);
        vector<int> local(max_val,0);
        q.push(corner[i]);
        int depth = 0;
        while(!q.empty()){
            int levelSize = q.size();
            for(int j=0; j<levelSize; j++){
                int curr = q.front();
                q.pop();
                // update 
                local[curr] = depth;
                // add neighbouring nodes
                for (int nb : manual[curr]){
                    if(visited[nb]) continue;
                    visited[nb] = true;
                    q.push(nb);
                }
            }
            ++depth;
        }
        travel[i] = move(local);
    }
    // find the node w the same level of traversals
    for(int i=0; i<n; ++i){
        if(travel[0][i] == travel[1][i] && travel[1][i] == travel[2][i] && travel[2][i] == travel[3][i] && travel[0][i] != 0 ){
            cout << "middle of grid: " << i << endl;
            break;
        }
    }
    // part 2
    // given the coordinates of 3 points: ID 1 2 3
    // 1: (47,30), 2: (29,59), 3: (56,35)
    // what is the coord of ID 2026?
    // we know that the coords helps use understand the rotation and orientation of the grid, we need to use that to find where exactly 2026 is
    // 1: we assume one of the corners to be the origin (0,0)
    // 2: we find the original coordinates of 1, 2, 3 and 2026 and find the translation performed on these coordinates
    // since we know the manhatten of corners from the same side to the target, we can reverse the formula to find the original coords
    // 3: we perform the same transformation of the coordinates to 2026
    vector<vector<int>> coords(n);
    coords[1] = {47,30};
    coords[2] = {29,59};
    coords[3] = {56,35};

    // find original coordinates that are on the same side
    unordered_map<int,vector<int>> orig_coords(n);
    int w = sqrt(n)-1;
    int origin_id = 0;
    int origin = corner[origin_id];
    int adj_corner_id;
    int adj_corner;
    orig_coords[origin] = {0,0};
    for(int i=0; i<4; ++i){
        if (i == origin_id) continue;
        if(travel[0][corner[i]] == w){
            orig_coords[corner[i]] = {w,0};
            adj_corner = corner[i];
            adj_corner_id = i;
            break;
        }
    }
    // find x and y of ID 1 with the manhatten formul
    int d1 = travel[origin_id][1];
    int d2 = travel[adj_corner_id][1];
    int x = (w + d1-d2)/2;
    int y = d1-x;
    orig_coords[1] = {x,y};
    cout << "1:" << x << "," << y << endl;
    // find x and y of ID 2 with the manhatten formula
    d1 = travel[origin_id][2];
    d2 = travel[adj_corner_id][2];
    x = (w + d1-d2)/2;
    y = d1-x;
    orig_coords[2] = {x,y};
    cout << "2:" << x << "," << y << endl;
    // find the linear transformation performed on ID 1 and 2
    // behind the scenes we want to find the rotation and scaling applied
    // v1 = [13, 36] v2 = [31,7] v3=v2-v1=[18, -29]
    // r1 = [29, 59] r2 = [47, 30] r3=r2-r2=[-18, 29]
    // we noticed that to get r3 to v3 it is h = [-1 0, 0 -1]
    // apply this rotation matrix to v1 and we take r1-(v1*h) = [60, 66]
    // now we apply the same thing to 2026 coords
    d1 = travel[origin_id][2026];
    d2 = travel[adj_corner_id][2026];
    x = (w + d1-d2)/2;
    y = d1-x;
    orig_coords[2026] = {x,y};
    cout << "2026 original:" << x << "," << y << endl;
    cout << "2026 transformed:" << (x*-1)+60 << "," << (y*-1)+66 << endl;

    return 0;
}

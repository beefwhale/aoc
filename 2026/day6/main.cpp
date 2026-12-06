#include <stdio.h>
#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;

int main(){
     // read file
    ifstream file("input.txt");
    string line;
    unordered_map<int, vector<int>> manual;
    while(getline(file,line)){
        stringstream ss(line);
        int key;
        string token;
        getline(ss, token, '-');
        key = stoi(token);
        while(getline(ss, token, ',')){
            int val = stoi(token);
            manual[key].push_back(val);
            manual[val].push_back(key);
        }
    }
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
    // for each corner of the grid, bfs traverse to every node and record how many edges it takes to get there
    array<vector<int>,4> travel;
    queue<int> q;
    for (int i=0; i<4; ++i){
        vector<bool> visited(n, false);
        vector<int> local(n,0);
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
    return 0;
}

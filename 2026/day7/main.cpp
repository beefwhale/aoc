#include <stdio.h>
#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <cmath>

using namespace std;

vector<int> parseCoords(string& c){
    int pos = c.find(',');
    int x = stoi(c.substr(0, pos));
    int y = stoi(c.substr(pos + 1));
    return {x,y};
}
vector<string> findinLine(vector<string>& l){
    // directly save coordinate
    if (count(l.begin(), l.end(), "at")>0){
        return {"at", l[3]}; // type, coord
    }
    // save links to coordinates
    else if(count(l.begin(), l.end(), "from")>0){
        return {"from",l[4],l[2]}; // type, node_to, coord
    }
    else if(count(l.begin(), l.end(), "between")>0){
        return {"btwn",l[3],l[5]}; // type, nodeA, nodeB
    }
    return {};
}
vector<int> dfs(string key,vector<string>& line,  unordered_map<string, vector<int>>& coords,  unordered_map<string, vector<string>>& deps){
    if(line[0] == "at"){
        return coords[key];
    }
    else if(line[0] == "from"){
        vector<int> offset = parseCoords(line[2]);
        vector<int> coord = dfs(line[1], deps[line[1]],coords,deps);
        coords[key] = {coord[0] + offset[0], coord[1] + offset[1]};
    }
    else{
         vector<int> coord_A = dfs(line[1], deps[line[1]],coords,deps);
         vector<int> coord_B = dfs(line[2], deps[line[2]],coords,deps);
         int x = (coord_A[0] + coord_B[0]) / 2;
         int y = (coord_A[1] + coord_B[1]) / 2;
         coords[key] = {x,y};
    }
    return coords[key];
}
int main(){
     // read file
    ifstream file("input.txt");
    string line;
    vector<vector<string>> lines;
    unordered_map<string, vector<int>> coords;
    unordered_map<string, vector<string>> dependencies;

    while(getline(file,line)){
        istringstream iss(line);
        string token;
        vector<string> l;
        while (getline(iss, token, ' ')){
            l.push_back(token);
        }
        // save data into hashmap
        vector<string> parsedLine = findinLine(l);
        if (parsedLine[0] == "at"){
            coords[l[0]] = parseCoords(parsedLine[1]);
        }
        dependencies[l[0]] = parsedLine;
        lines.push_back(l);
    }
    // find SHOVEL
    for(const auto& l : lines){
        if(l[0] == "SHOVEL"){
            coords[l[0]] = dfs(l[0], dependencies[l[0]], coords, dependencies);
            cout << "shovel coords: " << coords["SHOVEL"][0] << "," << coords["SHOVEL"][1] << endl;
            return 0;
        }
    }
    return 0;
}

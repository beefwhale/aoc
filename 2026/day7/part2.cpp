#include <stdio.h>
#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include<unordered_map>
    
using namespace std;

vector<int> parseCoords(const string& c){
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
int main(){
     // read file
    ifstream file("input.txt");
    string line;
    vector<vector<string>> lines;
    unordered_map<string, vector<int>> coords;
    unordered_map<string, vector<vector<string>>> dependencies;
    unordered_map<string, vector<string>> dependents;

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
        else if (parsedLine[0] == "from"){
            string key = l[0];
            string ref = parsedLine[1];

            // Original relationship
            dependencies[key].push_back(parsedLine);
            dependents[ref].push_back(key);

            // Reverse relationship
            vector<int> offset = parseCoords(parsedLine[2]);
            string hehe = to_string(-offset[0]) + "," + to_string(-offset[1]);

            dependencies[ref].push_back({"from", key, hehe});
            dependents[key].push_back(ref);
        }
        else if (parsedLine[0] == "btwn") {
            string a = parsedLine[1];
            string b = parsedLine[2];
            string key = l[0];

            // Reverse: B = 2A - C
            dependencies[a].push_back({"rev_btwn", key, b});
            dependents[key].push_back(a);
            dependents[b].push_back(a);

            // Reverse: C = 2A - B
            dependencies[b].push_back({"rev_btwn", key, a});
            dependents[key].push_back(b);
            dependents[a].push_back(b);

            // Original: A = (B + C) / 2
            dependencies[key].push_back(parsedLine);
            dependents[a].push_back(key);
            dependents[b].push_back(key);
        }
        lines.push_back(l);
    }
    // part 2:
    // same, but look for X
    // X is found to have chidren where the child is not a given key but then is a child of another parent
    // the parent is also not achievable directly but is a child of anpther parent which hash multiple children
    // this makes the graph unachievable with dfs since there dependencies which need to be calcalculated before others
    // 1: we tweak dependencies to be able to hold more than 1 dependency and also save dependents
    // 2: we sort the nodes with more dependencies since we are likely to find a match for them first
    // 3: maybe we can travel starting from nodes that we already have know coordinates of, traverse bfs until we reach the node we want

    // start from coords that already exist
    queue<string> q;
    for(const auto& [key,val] : coords){
        q.push(key);
    }
    while(!q.empty()){
        string curr = q.front();
        q.pop();

        for(const string& d : dependents[curr]){
            if (coords.count(d)) continue;
            for (const auto& line : dependencies[d]){
                if (line[0] == "from" && coords.count(line[1])){
                    vector<int> offset = parseCoords(line[2]);
                    coords[d] = {coords[line[1]][0] + offset[0], coords[line[1]][1] + offset[1]};
                }
                else if(line[0] == "btwn" && coords.count(line[1]) && coords.count(line[2])){
                     int x = (coords[line[1]][0] + coords[line[2]][0]) / 2;
                     int y = (coords[line[1]][1] + coords[line[2]][1]) / 2;
                     coords[d] = {x,y};
                }
                else if (line[0] == "rev_btwn" && coords.count(line[1]) && coords.count(line[2])) {
                    int x = 2 * coords[line[1]][0] - coords[line[2]][0];
                    int y = 2 * coords[line[1]][1] - coords[line[2]][1];
                    coords[d] = {x, y};
                }
                else{
                    continue;
                }
                q.push(d);
                break;
            }
        }
    }
    if (coords.count("X")) {
        cout << "X coords: " << coords["X"][0] << "," << coords["X"][1] << endl;
    }
    for (const auto& line : dependencies.at("X")) {
        for (const string& s : line) {
            cout << s << " ";
        }
        cout << endl;

        cout << line[1] << " known: "
             << coords.count(line[1]) << endl;

        if (line[0] != "from") {
            cout << line[2] << " known: "
                 << coords.count(line[2]) << endl;
        }
    }
    return 0;
}

#include <stdio.h>
#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>

int main(){
    // given a repeated recurring string of roygbv and a string of the next colour it wants to travel to 
    // find how far the robot has to travel for to cover the whole distancel
    // 1: precompute a hashmap for every letter to tell what is the distance to every other letter
    // 2: loop each letter in the program to calculate the total distance
    // Example: r : r6 o1 y2 g3 b4 v5 ->  o : o6 y1 g2 b3 v4 r5
    // what is the best way to precompute the position of each letter, knowing the order is always fixed?
    // 
    // read file
    std::ifstream file("input.txt");
    std::string line;
    std::getline(file,line);

    // precompute pattern
    std::string pattern = "roygbv";
    int n = pattern.size();
    std::unordered_map<char, int> index;
    for(int p=0; p<n; p++){
        index[pattern[p]] = p; 
    }

    // read program
    // if next offset <= current offset: step = n-curr offset + next offset
    // else: step = next offset - curr offset 
    int offset = 0;
    int travel = 0;
    for (int i=0; i<line.size(); i++){
        int next = index[line[i]];
        if (next <= offset){
            travel += (n-offset)+next; 
        }
        else{
            travel += next-offset;
        }
        offset = next;
    }
    std::cout << "distance: " << travel << std::endl;

    // part 2: find greatest distance we can rearrange the program with
    // we just have to sort the program based on their alphabet then jump between both end to find the greatest distance
    // count the no. of appearances of a single letter
    std::unordered_map<char,int> count;
    for(char p : line){
        count[p] += 1;
    }
    // rearrange each letter group jumping from the max to the next furthest letter
    int i = 0, j = 0, prev = 0;
    int max_travel = 0;
    while(j < n){
        int freq = count[pattern[i]];

        if(freq > 0){
            // forward circular distance to this letter
            int dist = (i-prev+n)%n;
            if(dist == 0) dist = n;

            // first visit + subsequent
            max_travel += dist + ((freq-1) * n);
            prev = i;
        }
        std::cout << "next alphabet:" << pattern[i] << std::endl;
        i = (i-1+n) % n;
        ++j;
    }
    std::cout << "max distance: " << max_travel << std::endl;
    return 0;
}

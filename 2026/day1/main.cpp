#include <stdio.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <string>

int top3inlist(std::vector<std::pair<int,int>>& count_list){
    int res = count_list[0].first*count_list[1].first*count_list[2].first;
    return res;
}
int main(){
    std::vector<int> number_list;
    // read input file
    std::ifstream file("input1.txt");
    std::string line;
    while(std::getline(file,line)){
        number_list.push_back(std::stoi(line));
    }
   // identify 3 most common inside the list
   // 1: sort the list
   // 2: count and add it to list of pairs
   // 3: resort new list
   // 4: boom
   int n = number_list.size();
   std::sort(number_list.begin(), number_list.end());
   std::vector<std::pair<int,int>> count_list;
   int count = 1;
   int prev = number_list[0];
   for(int i=1; i<n; ++i){
       int curr = number_list[i];
       if(prev!=curr){
           count_list.push_back({prev,count});
           count = 1;
           prev = curr;
       }
       else{
           ++count;
       }
   }
   // multiply top 3 
   sort(count_list.begin(),count_list.end(), [](const auto& a, const auto& b){
           return a.second > b.second;
    });
   std::cout << "part 1 result:" << top3inlist(count_list) << std::endl;
   // multiply bottom 3
   sort(count_list.begin(),count_list.end(),[](const auto& a, const auto& b){
           return a.second < b.second;
    });
   std::cout << "part 2 result:" << top3inlist(count_list) << std::endl;

   return 0;
}



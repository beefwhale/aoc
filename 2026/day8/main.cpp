#include <stdio.h>
#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;

int main(){
    string seed = "hwsvcdtg";
    int start = 1510;
    int passlen = 16;

    // create the password until the the start'th letter and extract the pass len
    // 1: loop with an incrementally expanding window that starts from the final letter
    // 2: append the new window backward
    // 3: until we reach the count we want and we extract the password
    // maybe theres a pattern here cus it seems suspiciously too easy they are gonna maul me with part 2 for sure...but im also oo lazy to do better than O(n^2) heh
    int window = 1;
    int i = 0,  j = 0;
    string passphrase = seed;
    while(passphrase.size() < start+passlen+1){
        string hehe = passphrase.substr(i,window);
        reverse(hehe.begin(),hehe.end());
        passphrase+=hehe;
        ++window;
        ++i;
    }
    string password = passphrase.substr(start-1, passlen);
    cout << "password: " << password << endl;   
}

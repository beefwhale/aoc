#include <stdio.h>
#include <set>
#include <vector>
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int getsubstr(string barcode){
    // find no. of unique chars & longest substr in front
    set<char> unique;
    for (char b : barcode){
        if (b != '?'){
            unique.insert(b);
        }
    }
    // abort early for those <= 1 unique or nothing to fill lol
    string substr = "";
    int window = 1;

    if (unique.size() > 1){           
        int i = 0;
        window = unique.size();
        while(i<barcode.size()){
            // fill in curr substr
            if (i<window){
                substr+=barcode[i];
                ++i;
                continue;
            }
            // match curr subseq to the new assumed start of the barcode
            //cout << "substr : " << substr << endl;
            int j = i % substr.size(); // window ctr
            // clash, expand window of subsequence
            //cout << "matching chars: " << substr[j] << j << " " << barcode[i] << i << endl;
            if(barcode[i] != '?' && substr[j] != '?' && barcode[i] != substr[j]){
                // replace the substr with a fresh one every time
                substr = "";
                ++window;
                i=0;
                // cout << " clash!" << endl;
                continue;
            }
            else if(substr[j] == '?'){
                substr[j] = barcode[i];
            }
            ++i;
        }
        window = substr.size();
    }
    // cout << "window for " << barcode << " : " << window << endl;
    return window;
}
int main(){

    // read file
    ifstream file("input.txt");
    string line;
    vector<string> barcodes;
    int x = 0, y = 0;
    while(getline(file,line)){
        barcodes.push_back(line);
    }

    // find the fewest no. of instructions to produce all the barcodes
    // at each barcode, we need to fill in the ? with chars of roygbv.  each char of the barcode is one instruction
    // we want to find the shortest repeated instruction inside the barcode
    // r??o?? = rororo (len 6 min of 2)
    // o??v???y = ovyvo =  (len 8 min of 5)
    // ??bg?v?? = bvbgbvbg (len 8 min of 4)
    // rgb?? = rgbrg (len 5 min 3)
    // idea: we start from the smallest chain of unbroken subsequences and this is the start but we know there is a min and max. we match the index start from the sisize of the substr we know
    // 1: o??v???y we match o?? to v?? knowing its not a match we extend the substr
    // 2: o??v to ???y we again see that there isnt a match where v and y clashes so we extend the substr again
    // 3: o??v? to ??y where now there are no conflicts so the min is the len of the substr = 5
    // min = no. of unique chars, max = len of given barcode
    // time complexity: o(n^2)

    int total = 0;
    for(string barcode : barcodes){
        total += getsubstr(barcode);
    }
    cout << "total part 1: " << total << endl; 

    string giant_barcode;
    total=0;
    for(string barcode : barcodes){
        giant_barcode+=barcode;
    }
    total = getsubstr(giant_barcode);
    cout << "total part 2: " << total << endl; 
    return 0;
}

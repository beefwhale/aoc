#include <stdio.h>
#include <vector>
#include <iostream>
#include <string>

using namespace std;

string createPass(long long& limit, string passphrase){
    int i = 0, window = i+1;

    while(passphrase.size() < limit+1){
        string hehe = passphrase.substr(i,window);
        reverse(hehe.begin(),hehe.end());
        passphrase+=hehe;
        ++window;
        ++i;
    }
     return passphrase;
}
int main(){
    string seed = "hwsvcdtg";
    int start = 1510;
    int passlen = 16;

    // create the password until the the start'th letter and extract the pass len
    // 1: loop with an incrementally expanding window that starts from the final letter
    // 2: append the new window backward
    // 3: until we reach the count we want and we extract the password
    // maybe theres a pattern here cus it seems suspiciously too easy they are gonna maul me with part 2 for sure...but im also oo lazy to do better than O(n^2) heh
    long long limit = start + passlen;
    string passphrase = createPass(limit, seed);
    string password = passphrase.substr(start-1, passlen);
    cout << "part 1 password: " << password << endl;   

    // part 2:
    // the passphase is now 10000000000000060 if start is 60
    // if guessing there has to be a smarter way to this that isnt adding passphrase until its 10^12+ much longer
    // passphrase p = seed.size() + (i(i+1))/2
    // p = 10^14+1510
    // i = (sqrt(1+8(10^16+1502)) - 1)/2 , after moving stuff around
    // i = 141421355
    // window = i+1
    //
    long long p = 100000000001510LL;
    long long i = 14142135;
    long long window = i+1;
    // calc which index is the new window appended
    long long len = seed.size() + (i*(i+1))/2;
    // calcualte how far into the window we want to read
    long long offset = p - 1 - len;
    // original scanning window starts at i and ends at i + window - 1
    long long end = i + window - 1 - offset;
    // since we read in rev, the remaining chars is passlen index before end
    long long j = end - passlen+1;
    limit = j + passlen;
    passphrase = createPass(limit, seed);
    password = passphrase.substr(j,passlen);
    reverse(password.begin(),password.end());
    cout << "part 2 password: " << password << endl;
}

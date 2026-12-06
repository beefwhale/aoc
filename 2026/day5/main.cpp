
#include <stdio.h>
#include <set>
#include <vector>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

enum class NodeType{
    NUM,
    OP,
    NONE
};

struct Node{
    NodeType type;
    int num;
    string op;

    vector<int> numbers = {3,6};;
    vector<string> operations = {"0->9", "1->9", "*7", "*9", "oct", "bksp", "/2"};

    vector<Node> children;

    Node(NodeType type, int old = 0, int num = 0, string op = ""){
        this->type = type;
        this->op = op;
        if(type == NodeType::OP){
            int newnum = calculate(num,op);
            if(newnum < 10000){
                this->num = newnum;
            }
        }
        else if(type == NodeType::NUM){
            this->num = (old*10)+num;
        }
        else{
            this->num  = 0;
        }
    }
    int calculate(int num, string op){
        if ( op == "1->9"){
           return changeDigit(num, 1, 9); 
        }
        else if(op == "0->9"){
           return changeDigit(num, 0, 9); 
        }
        else if(op == "*7"){
            return num*7;
        }
        else if(op == "*9"){
            return num*9;
        }
        else if(op == "oct"){
            stringstream ss;
            ss << oct << num;
            return stoi(ss.str());
        }
        else if(op == "bksp"){
            return (num > 9) ? num/=10 : 0;
        }
        else if(op == "/2"){
            return num/2;
        }

        return 0;
    }
    int changeDigit(int num, int first, int second){
        string s = to_string(num);
        for(int i=0; i<s.size(); ++i){
            if (s[i] == first+'0'){
                s[i] = second+'0';
            }
        }
        return stoi(s);
    }
};

int main(){
    // read file
    // find the sum of every number reachable in at most three button presses
    // buttons: [1->9] [*7] [oct] [0->9] [3] [bksp] [*9] [/2] [6]
    // [1->9] [0->9] : 1 can change to 9, 0 can change to 9
    // [*7] [*9]: mutiply no. by 7 and 9
    // [oct] : decimal to octal
    // [bksp]: backspace 
    // [3] [6]: enter 3 and 6
    // [/2]: divide by 2
    
    // manually define the root of the tree
    // combinations: want everything to branch from root with N and O as children
    // max depth to 3
    vector<int> numbers = {3,6};;
    vector<string> operations = {"0->9", "1->9", "*7", "*9", "oct", "bksp", "/2"};

    set<int> result;
    Node root(NodeType::NONE, 0);
    int depth = 0;
    queue<Node>q;
    q.push(root);
    while(!q.empty()){
        int levelSize = q.size();
        for(int i=0; i<levelSize; ++i){
            Node curr = q.front();
            q.pop();
            if (depth < 3){
                // add numbers
                for (int n : numbers){
                    Node node(NodeType::NUM, curr.num, n);
                    curr.children.push_back(node);
                }
                // add operators
                for (string op : operations){
                    Node node(NodeType::OP, curr.num, curr.num, op);
                    curr.children.push_back(node);
                }
                // traverse children
                for (Node c : curr.children){
                    result.insert(c.num);
                    q.push(c);
                }
            }
            else{
                result.insert(curr.num);
            }
        }
        ++depth;
    }

    // find total
    int total = 0;
    for(const int& num : result){
        total+=num;
    }
    cout << "total: " << total << endl;

    return 0;
}

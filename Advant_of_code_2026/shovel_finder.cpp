#include<iostream>
#include<fstream>
#include<vector>
#include<queue>
#include<unordered_set>
#include<algorithm>
#include<unordered_map>
#include<string>
#include<functional>
using namespace std;

//day 7 of the event


vector<int> split_to_int(string& s,char c){
    vector<int>parts;
    int start = 0;
    int pos;
    while((pos = s.find(c,start)) != string::npos){
        string sub = s.substr(start,pos-start);
        //cout<<sub<<",";
        parts.push_back(std::stoi(sub));
        start = pos + 1;
    }
    string sub = s.substr(start);
    //cout<<sub<<endl;
    parts.push_back(std::stoi(sub));
    return parts;
}

vector<string> split(string& s,string c){
    vector<string>parts;
    int start = 0;
    int pos;
    while((pos = s.find(c,start)) != string::npos){
        string sub = s.substr(start,pos-start);
        //cout<<sub<<",";
        parts.push_back((sub));
        start = pos + c.size();
    }
    string sub = s.substr(start);
    //cout<<sub<<endl;
    parts.push_back((sub));
    return parts;
}

struct coord{
    coord(string a){
        vector<int> b = split_to_int(a,',');
        x = b[0];
        y = b[1];
    }
    coord(int i = -1, int j = -1):x(i),y(j){}

    int x;
    int y;
};

coord find_item(
    const string& s,
    unordered_map<string,string>&ordered_inst,
    unordered_map<string,coord>&answer_map
){


    //cout<<s;
    if(answer_map.find(s) != answer_map.end()){return answer_map[s];}
    coord answer;
    vector<string> inst = split(ordered_inst[s]," ");

    if(inst[0] == "at"){
        answer =  coord(inst[1]);
    }
    else if(inst[0] == "between"){
        coord a = find_item(inst[1],ordered_inst,answer_map);
        coord b = find_item(inst[3],ordered_inst,answer_map);
        int x = (a.x + b.x)/2;
        int y = (a.y + b.y)/2;
        answer =  coord(x,y);
    }
    else{
        coord a = coord(inst[0]);
        coord b = find_item(inst[2],ordered_inst,answer_map);
        int x = a.x + b.x;
        int y = a.y + b.y;
        answer = coord(x,y);
    }
    answer_map[s] = answer;
    return answer;
}

void find_shovel(vector<string>&inst_data){
    unordered_map<string,string>ordered_inst;
    unordered_map<string,vector<string>extra_inst;
    unordered_map<string,coord>answer_map;
    for(int i = 0; i<inst_data.size(); i++){
        vector<string> a = split(inst_data[i]," is ");
        if(ordered_inst.find(a[0]) == orderd_inst.end()){
            ordered_inst[a[0]] = a[1];
        }
        else{
            extra_inst[a[0]].push_back(a[1]);
        }
    }
    cout<<"part 1 shovel: ";
    coord shovel_pos = find_item("SHOVEL",ordered_inst,answer_map);
    cout<<shovel_pos.x <<","<<shovel_pos.y<<endl;

    //need to implement guassian elimination for part 2
    cout<<"part 2 X: ";
    coord x_pos = find_item("X",ordered_inst,answer_map);
    cout<<x_pos.x <<","<<x_pos.y<<endl;
}

int main(){
    string s;
    vector<string>data;
    while(getline(cin, s) && s!= "q"){
        data.push_back(s);
    }
    find_shovel(data);
}
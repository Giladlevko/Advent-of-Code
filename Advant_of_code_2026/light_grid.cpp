#include<iostream>
#include<fstream>
#include<vector>
#include<queue>
#include<unordered_set>
#include<algorithm>
#include<unordered_map>
#include<string>
using namespace std;

//day 6 of the event

void add_occurrence(unordered_map<int,int>&occurrences,int key,int val = 1){
    if(occurrences.find(key) == occurrences.end()){
        occurrences[key] = 0;
    }
    occurrences[key] += val;
}

void find_center_light(vector<vector<int>>&grid_connections){
    unordered_map<int,int>occurrences;
    for(int i = 0; i<grid_connections.size(); i++){
        int key = grid_connections[i][0];
        int added_val = grid_connections[i].size()-1;
        add_occurrence(occurrences,key,added_val);
        for(int j = 1; j<grid_connections[i].size(); j++){
            key = grid_connections[i][j];
            add_occurrence(occurrences,key);
        }
    }
    int most_occurences = 0;
    int center_light_index = 0;
    for(const auto& oc:occurrences){
        //cout<<"key: "<<oc.first<<" val: "<<oc.second<<endl;;
        if(oc.second>most_occurences){
            most_occurences = oc.second;
            center_light_index = oc.first;
        }
    }
    cout<<center_light_index;
}

struct dist_data{
    int to;
    int dist;
};

vector<int> get_corners(const vector<vector<int>>& data){
    vector<int>corners;
    for(int i = 0; i<data.size(); i++){
        if(data[i].size() == 2){
            corners.push_back(i);

        }
    }
    cout<<"corners count = "<<corners.size()<<" they are: ";
    for(int i = 0; i<corners.size(); i++){
        cout<<corners[i]<<", ";
    }
    cout<<endl;

    return corners;
}

void get_center(const vector<vector<int>>& data){
    vector<int>corners = get_corners(data);
    vector<vector<int>>dist_from_corners(corners.size(),vector<int>(data.size(),-1));
    for(int i = 0; i<corners.size(); i++){
        int current_dist = 0;
        queue<dist_data>Q;
        Q.push({corners[i],0});
        while(!Q.empty()){
            dist_data d = Q.front();
            Q.pop();
            if(dist_from_corners[i][d.to] != -1){continue;}
            dist_from_corners[i][d.to] = d.dist;
            for(int j = 0; j<data[d.to].size(); j++){
                int target = data[d.to][j];
                int dist = d.dist+1;
                if(dist_from_corners[i][target] == -1){
                    Q.push({target,dist});
                }
            }
        }
    }
    int center = -1;
    for(int j = 1; j<data.size(); j++){
        int current_dist = dist_from_corners[0][j];
        int found = true;
        for(int i = 1; i<dist_from_corners.size(); i++){
            if(dist_from_corners[i][j] != current_dist){
                found = false; 
                break;
            }
        }
        if(found){
            center = j;
            break;
        }
    }
    cout<<center;
}



vector<vector<int>> order_data(vector<vector<int>>& data){
    int size = 0;
    for(int i = 0; i<data.size(); i++){
        for(int j = 0; j<data[i].size(); j++){
            if(data[i][j]>size){
                size = data[i][j];
            }
        }
    }
    size+=1;//1 is the lowest index
    vector<vector<int>>ordered_data(size);
    for(int i = 0; i<data.size(); i++){
        int start = data[i][0];
        for(int j = 1; j<data[i].size(); j++){
            ordered_data[start].push_back(data[i][j]);
            ordered_data[data[i][j]].push_back(start);
        }
    }
    //cout<<"ordered data: ";
    //for(int i = 0; i<)
    return ordered_data;
}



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
    //cout<<endl;
    parts.push_back(std::stoi(s.substr(start)));
    return parts;
}

int main(){
    vector<vector<int>>grid_connections;
    string connection_data;
    while(cin>>connection_data && connection_data != "q"){
        replace(connection_data.begin(),connection_data.end(),'-',',');
        //cout<<"data: "<<connection_data<<endl;
        vector<int>data_array = split_to_int(connection_data,',');
        grid_connections.push_back(data_array);
    }
    vector<vector<int>> ordered_connections = order_data(grid_connections);
    get_center(ordered_connections);
}
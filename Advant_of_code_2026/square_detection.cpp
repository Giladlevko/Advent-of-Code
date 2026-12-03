#include<iostream>
#include<fstream>
#include<vector>
#include<algorithm>
#include<unordered_map>
#include<string>
using namespace std;

//tree = #, ground = .

bool has_down_tree(vector<string>&map,int dist,int i,int j){
    if(i+dist >= map.size()){return false;}
    return (map[i+dist][j] == '#');
}

int get_next_right_dist(vector<string>&map,int i,int j,int min_dist){
    int dist = min_dist;
    //cout<<"min dist: "<<min_dist<<endl;
    bool has_down = false;
    j +=min_dist;
    while(!has_down){
        //cout<<"no down\n";
        if(j>=map[i].size()){return -1;}
        while(map[i][j] != '#'){
            j++;
            dist++;
            if(j>=map[i].size()){return -1;}
            //cout<<"no tree\n";
        }
        has_down = has_down_tree(map,dist,i,j);
        if(!has_down){
            j++;
            dist++;
        }

    }
    return dist;
}



void square_detection(vector<string>&map){
    int count = 0;
    for(int i = 0; i<map.size(); i++){
        for(int j = 0; j<map[i].size(); j++){
            if (map[i][j] == '#'){
                int next_indx = j;
                int next_right_dist = 0;
                while(next_indx < map[i].size()){
                    next_right_dist = get_next_right_dist(map,i,j,next_right_dist+1);
                    if(next_right_dist == -1){break;}
                    bool has_down = has_down_tree(map,next_right_dist,i,j);
                    if( has_down ){
                        //cout<<i<<" "<<j<<", ";
                        //cout<<i+next_right_dist<<" "<<j<<", ";
                        //cout<<i<<" "<<j+next_right_dist<<", ";
                        //cout<<i+next_right_dist<<" "<<j+next_right_dist<<"\n";
                        
                        //cout<<"dist: "<<next_right_dist<<endl;
                        count++;
                    }
                    //next_indx += next_right_dist;
                    //cout<<"next: "<<i<<" "<<next_indx<<endl;
                    
                }
                //if(next_right_dist == -1){break;}
            }
        }
    }
    cout<<count;
}

int main(){
    vector<string>map;
    string line;
    while(cin >> line && line != "q"){
        map.push_back(line);
    }
    square_detection(map);
}
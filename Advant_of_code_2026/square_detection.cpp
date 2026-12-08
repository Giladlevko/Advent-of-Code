#include<iostream>
#include<fstream>
#include<vector>
#include<algorithm>
#include<unordered_map>
#include<string>
using namespace std;

//day 3 of the event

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




struct coords{
    int x;
    int y;
    bool operator!=(coords&other){
        if(x == other.x && y == other.y){
            return false;
        }
        return true;
    }
};


vector<coords> get_tree_coords(vector<string>&map){
    vector<coords>tree_coords;
    for(int i = 0; i<map.size(); i++){
        for(int j = 0; j<map[i].size(); j++){
            if(map[i][j] == '#'){
                tree_coords.push_back({i,j});
            }
        }
    }
    return tree_coords;
}

struct point_vector{
    int d_x;
    int d_y;
    void turn(){
        int temp = d_x;
        d_x = -d_y;
        d_y = temp;
    }
};

bool tree_in_map(coords& point,vector<string>&map){
    if(
        point.x>=0 && point.y>=0
        &&
        point.x<map.size() && point.y<map.size()
        && 
        map[point.x][point.y] == '#'
    ){
        return true;
    }
    return false;
}

//also counts rotated squares
void count_squares(vector<string>&map){
    vector<coords>tree_coords = get_tree_coords(map);
    int count = 0;
    for(int i = 0; i<tree_coords.size(); i++){
        for(int j = i+1; j<tree_coords.size(); j++){
            int d_x = tree_coords[j].x - tree_coords[i].x;
            int d_y = tree_coords[j].y - tree_coords[i].y;
            point_vector side = {d_x,d_y};
            coords current_point = {tree_coords[j].x,tree_coords[j].y};
            coords first_point = {tree_coords[i].x,tree_coords[i].y};
            //cout<<"init point "<<first_point.x<<","<<first_point.y<<"\n";
            bool is_square = true;
            while(current_point != first_point){
                //cout<<"vector: "<<side.d_x<<","<<side.d_y<<"\n";
                //cout<<"current point "<<current_point.x<<","<<current_point.y<<"\n";
                side.turn();
                current_point.x += side.d_x;
                current_point.y += side.d_y;
                if(!tree_in_map(current_point,map) || current_point.x < first_point.x){
                    is_square = false;
                    break;
                }
            }
            if(is_square){
                count++;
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
    //square_detection(map);
    count_squares(map);
}
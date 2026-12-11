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

//day 6 of the event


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
    return corners;
}

int get_center(const vector<vector<int>>& data){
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
    return center;
}



//Part 2:

struct dir_vec{
    dir_vec(int x,int y):dx(x),dy(y){}
    int dx = 0;
    int dy = 0;
    void turn(){
        int temp = dx;
        dx = -dy;
        dy = temp;
    }
        bool operator==(const dir_vec&other)const{
        return (dx == other.dx && dy == other.dy);
    }
};

struct dir_vec_hasher{
    size_t operator()(const dir_vec& d)const{
        int x = d.dx;
        int y = d.dy;
        size_t h1 = hash<int>{}(x);
        size_t h2 = hash<int>{}(y);
        return (h1 ^ (h2 << 1));
    }
};

struct coord{
    coord(int i = -1,int j = -1):x(i),y(j){}
    int x;
    int y;
    void operator+=(const dir_vec&dir){
        x += dir.dx;
        y += dir.dy;
    }
    bool operator==(const coord&other)const{
        return (x == other.x && y == other.y);
    }
};

struct coord_hasher{
    size_t operator()(const coord& c)const{
        int x = c.x;
        int y = c.y;
        size_t h1 = hash<int>{}(x);
        size_t h2 = hash<int>{}(y);
        return (h1 ^ (h2 << 1));
    }
};

bool in_set(int v, const unordered_set<int>&set){
    if(set.find(v) != set.end()){return true;}
    return false;
}


unordered_set<int> get_verts_by_unvisited_connection_count(
    int wanted_connections,
    vector<vector<int>>&data,
    unordered_set<int>&visited
){
    unordered_set<int>verts;
    for(int i = 0; i<data.size(); i++){
        int unvisited_connections = 0;
        if(data[i].size()< wanted_connections){continue;}
        for(int j = 0; j<data[i].size(); j++){
            if(!in_set(data[i][j],visited)){
                unvisited_connections++;
            }
            
        }
        if(unvisited_connections == wanted_connections){
            verts.insert(i);
        }
    }
    return verts;
}



int get_common_neighbor(int a, int b,const vector<vector<int>>&data,const unordered_set<int>visited){
    //cout<<"between: "<<a<<" and "<<b<<endl;
    for(int i = 0; i<data[a].size(); i++){
        for(int j = 0; j<data[b].size(); j++){
            //cout<<data[a][i]<<" "<<data[b][j]<<endl;
            if(data[a][i] == data[b][j] && !in_set(data[a][i],visited)){
                return data[a][i];
            }
        }
    }
    return -1;
}

struct next_start{
    next_start(int i,coord c):id(i),coords(c){}
    int id;
    coord coords;
};


int get_next_neighbor(
    int start_index,
    const unordered_set<int>&visited,
    const unordered_set<int>&top_edge_verts,
    const vector<vector<int>>&data
){
    for(int i = 0; i<data[start_index].size(); i++){
        int n = data[start_index][i];
        if(!in_set(n,visited)){
            if(top_edge_verts.empty()){
                return n;
            }
            for(int j = 0; j<data[n].size(); j++){
                if(in_set(data[n].at(j),top_edge_verts)){
                    return n;
                    
                }
            }
        }
    }
    return -1;
}


next_start walk_outer_layer(
    next_start new_start,
    vector<vector<int>>&data,
    unordered_set<int>&corners,
    unordered_set<int>&edges,
    unordered_set<int>&visited,
    unordered_map<int,coord>&id_to_pos,
    unordered_map<coord,int,coord_hasher>&pos_to_id,
    unordered_set<int>&top_edge_verts
){
    coord base_coords = new_start.coords;

    coord current_coords = base_coords;
    int start_index = new_start.id;
    visited.insert(start_index);
    id_to_pos[start_index] = current_coords;
    pos_to_id[current_coords] = start_index;
    //guessing the the first is on the right of the top left but could be down too
    int next = get_next_neighbor(start_index,visited,top_edge_verts,data);
    top_edge_verts.clear();
    if(next == -1){
        coord c(-1,-1);
        return {-1,c};
    }
    //moving right
    dir_vec dir(1,0);
    current_coords += dir;

    while(next != -1){
        //cout<<"curr: "<<current_coords.x<<","<<current_coords.y<<endl;
        id_to_pos[next] = current_coords;
        pos_to_id[current_coords] = next;
        visited.insert(next);

        if(dir.dx == 1 && dir.dy == 0){top_edge_verts.insert(next);}

        current_coords += dir;
        int current = next;
        next = -1;
        for(int i = 0; i<data[current].size(); i++){
            int neighbor = data[current][i];
            bool is_corner = in_set(neighbor,corners);
            
            if(in_set(neighbor,visited) || (!in_set(neighbor,edges) && !is_corner)){
                continue;
            }
            if(is_corner){
                dir.turn();
            }
            next = neighbor;break;
            
        }
    }
    coord last_added_coords = {base_coords.x,base_coords.y+1};
    int last_index = pos_to_id[last_added_coords];
    coord second_added = {base_coords.x+1,base_coords.y};
    int second_index = pos_to_id[second_added];

    int next_top_left_index = get_common_neighbor(last_index,second_index,data,visited);

    coord next_top_left_coords = base_coords;
    next_top_left_coords.x += 1;
    next_top_left_coords.y += 1;
    next_start ns(next_top_left_index,next_top_left_coords);
    return ns;
}

void orient_point(const dir_vec& current_orientation,coord& c,int amount){
    c.x *= current_orientation.dx;
    for(int i = 0; i<amount; i++){
        int temp = c.x;
        c.x = -c.y;
        c.y = temp;
    }
}

unordered_map<int,coord> orient_grid(
    const unordered_map<int,coord>&given_coords,
    vector<vector<int>>&data
){
    unordered_map<int,coord>id_to_pos;
    unordered_map<coord,int,coord_hasher>pos_to_id;

    unordered_set<int>visited;
    unordered_set<int> corners = get_verts_by_unvisited_connection_count(2,data,visited);
    unordered_set<int> edges = get_verts_by_unvisited_connection_count(3,data,visited);
    unordered_set<int>top_edge_verts;
    next_start next(*corners.begin(),{0,0});
    //cout<<"next: "<<next.id<<endl;
    while(next.id != -1){
        next = walk_outer_layer(
            next,
            data,
            corners,
            edges,
            visited,
            id_to_pos,
            pos_to_id,
            top_edge_verts
        );
        //cout<<"next: "<<next.id<<endl;
        corners = get_verts_by_unvisited_connection_count(2,data,visited);
        edges = get_verts_by_unvisited_connection_count(3,data,visited);
    }
    dir_vec current_orientation(1,1);
    dir_vec offset(-1,-1);
    int turn_index = 0;
    int turn_amount = 0;
    bool found = false;
    while(true){
        unordered_set<dir_vec,dir_vec_hasher>offsets;
        for(const auto& p:given_coords){
            coord pos = id_to_pos[p.first];
            orient_point(current_orientation,pos,turn_amount);
            
            int ofx = p.second.x - pos.x; 
            int ofy = p.second.y - pos.y;
            offset.dy = ofy;
            offset.dx = ofx;
            offsets.insert(offset);
        }
        if(offsets.size() == 1){
            found = true;
            break;
        }
        turn_amount++;
        turn_index++;
        if(turn_index == 3){
            turn_amount = 1;
            current_orientation.dx = -1;
            current_orientation.dy = 1;
        }
        if(turn_index >6){
            break;
            found = false;
        }
    }
    if(!found){
        cout<<"not working!";
        return {};
    }
    for(auto&p:id_to_pos){
        orient_point(current_orientation,p.second,turn_amount);
        p.second += offset;
    }
    cout<<"oriented!\n";
    return id_to_pos;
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
    cout<<"center: "<<get_center(ordered_connections)<<endl;
    unordered_map<int,coord>given_coords = {
        {1,{47,30}},
        {2,{29,59}},
        {3,{56,35}}
    };
    unordered_map<int,coord>id_to_pos = orient_grid(given_coords,ordered_connections);
    //need to know the coordinates at node 2026
    cout<<"2026 cordinates: "<<id_to_pos[2026].x<<","<<id_to_pos[2026].y<<endl;
}
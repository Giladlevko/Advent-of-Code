#include<iostream>
#include<fstream>
#include<vector>
#include<algorithm>
#include<unordered_map>
#include<string>
using namespace std;

//day 2 of the event

//waypoint pattern: r(red) o(orange) y(yellow) g(green) b(blue) v(violet)
string pattern = "roygbv";

int char_to_index(char c){
    switch(c){
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: return 0;
    }
}

char get_next_best_char(char a,unordered_map<char,int>&char_count){
    char best = a;
    while(char_count[best] <= 0){
        int index = char_to_index(best);
        int next = (((index - 1) + pattern.size()) % pattern.size());
        best = pattern[next];
    }
    return best;
}

int get_dist_between_points(char a, char b){
    int a_index = char_to_index(a);
    int b_index = char_to_index(b);
    int dist = (b_index- (a_index) + pattern.size()-1) % (pattern.size())+1;
    return dist;
}

void rearange_route_to_max_dist(string& route){
    unordered_map<char,int>char_count;
    char_count['r'] = 0;
    char_count['o'] = 0;
    char_count['y'] = 0;
    char_count['g'] = 0;
    char_count['b'] = 0;
    char_count['v'] = 0;
    for(int i = 0; i<route.size(); i++){
        char_count[route[i]]++;
    }
    char b = get_next_best_char('r',char_count);
    route[0] = b;
    char_count[b]--;
    for(int i = 1; i<route.size(); i++){
        char best = get_next_best_char(route[i-1],char_count);
        route[i] = best;
        char_count[best]--;
    }
    cout<<"new route: "<<route<<endl;
}

int get_route_total_dist(string& route){
    int dist = get_dist_between_points('r',route[0]);
    for(int i = 1; i<route.size(); i++){
        dist += get_dist_between_points(route[i-1],route[i]);
    }
    return dist;
}

int main(){
    string route;
    cin>>route;
    rearange_route_to_max_dist(route);
    cout<<get_route_total_dist(route);

}
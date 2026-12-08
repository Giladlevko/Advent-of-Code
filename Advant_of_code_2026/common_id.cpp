#include<iostream>
#include<fstream>
#include<vector>
#include<algorithm>
#include<string>
using namespace std;

//day 1 of the event

struct id_data{
    long long id;
    int freq; 
};

bool sort_by_freq(const id_data& a, const id_data& b){
    if(a.freq<b.freq){return true;}
    return false;
}

vector<id_data> get_sorted_id_by_freq(vector<long long>&ids){
    sort(ids.begin(),ids.end());
    vector<id_data>freq_data;
    long long current_id = -1;
    for(int i = 0; i<ids.size(); i++){
        if(ids[i] != current_id){
            freq_data.push_back({ids[i],0});
            current_id = ids[i];
        }
        freq_data.back().freq++;
    }

    sort(freq_data.begin(),freq_data.end(),sort_by_freq);
    return freq_data;
}

long long get_common_id_mult(vector<long long>&ids){
    
    vector<id_data> freq_data = get_sorted_id_by_freq(ids); 

    long long result = 1;

    for(int i = freq_data.size()-1; i>freq_data.size()-4;i--){
        result *= freq_data[i].id;
    }

    return result;

}

long long rare_id_mult(vector<long long>&ids){
    vector<id_data> freq_data = get_sorted_id_by_freq(ids);

    long long result = 1;
    for(int i = 0; i<3; i++){
        result *= freq_data[i].id;
    }
    return result;
}


int main(){
    string file_path;
    cin>>file_path;
    ifstream file(file_path);
    vector<long long> ids;
    long long id;
    while (file >> id){
        ids.push_back(id);
    }
    //cout<<get_common_id_mult(ids);
    cout<<rare_id_mult(ids);
    
    return 0;
}
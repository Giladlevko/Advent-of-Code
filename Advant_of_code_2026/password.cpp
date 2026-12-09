#include<iostream>
#include<fstream>
#include<vector>
#include<queue>
#include<unordered_set>
#include<algorithm>
#include<unordered_map>
#include<string>
#include<cmath>
using namespace std;

//day 8 of the event

string get_password(const string& seed,long long start,long long pass_len){
    long long min_total_len = start + pass_len;
    string password_container = seed;
    for(int i = 0; password_container.size()<min_total_len; i++){
        string new_part = password_container.substr(i,i+1);
        reverse(new_part.begin(),new_part.end());
        password_container += new_part;
        //cout<<password_container<<endl;
    }
    string password = password_container.substr(start-1,pass_len);
    return password;
}



char char_at(const string& seed, long long pos){
    int seed_len = seed.size();
    while(pos>=seed_len){
        //cout<<pos<<"\n";
        //the index of the char not counting the seed itself
        long long q = pos - seed_len;
        int block_index = (sqrt(8*q+1)-1)/2;
        int index_inside_block = q - (block_index * (block_index+1)/2);
        //get the position that q came from
        //the last index in the block is 2b so by subtructing the index 
        //I get the previous pos
        pos = (2 * block_index) - index_inside_block;
    }
    return seed[pos];
}

string get_password_part2(const string& seed,long long start,long long pass_len){
    string password;
    for(long long i = start-1; i<start-1+pass_len; i++){
        password.push_back(char_at(seed,i));
    }
    return password;
}

int main(){
    string seed;
    long long start;
    long long len;
    string pre;
    cin>>pre;
    cin>>seed;
    cin>>pre;cin>>pre;
    cin>>start;
    start += 100000000000000;
    cin>>pre;cin>>pre;
    cin>>len;
    cout<<get_password_part2(seed,start,len);
}
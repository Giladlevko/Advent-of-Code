#include<iostream>
#include<fstream>
#include<vector>
#include<algorithm>
#include<unordered_map>
#include<string>
using namespace std;


//day 4 of the event

bool pattern_fits(vector<string>&matrix,int pattern_size){
    for(int j = 0; j<pattern_size; j++){
        char c = '\0';
        for(int i = 0; i<matrix.size(); i++){
            if(c != '?' && c != '\0'){
                if(matrix[i][j] != '?' && matrix[i][j] != c){
                    return false;
                }
            }
            else{
                c = matrix[i][j];
                //cout<<"current c is: "<<c<<"\n";
            }

        }
    }
    return true;
}


int get_min_pattern_size(const string& line){
    for(int size = 1; size<2*line.size(); size++){
        vector<string>matrix(line.size()/size + 1,string(size,'?'));
        int offset = -1;
        for(int i = 0; i<line.size(); i++){
            int index = i%size;
            if(index == 0){
                offset++;
                //cout<<endl;
            }
            matrix[offset][index] = line[i];
            //cout<<matrix[offset];
        }
        //cout<<endl;
        if(pattern_fits(matrix,size)){
            return size;
        }
    }
    //cout<<"not found for: "<<line<<"\n";
    return 0;
}

void combine_barcode_to_one_line(vector<string>&lines){
    for(int i = 1; i<lines.size(); i++){
        lines[0] += lines[i];
        lines[i] = "";
    }
    string temp = lines[0];
    lines.clear();
    lines.push_back(temp);
}

void process_barcode(vector<string>&lines){
    int count = 0;
    for(int i = 0; i<lines.size(); i++){
        count += get_min_pattern_size(lines[i]);
    }
    cout<<count;
}

int main(){
    string line;
    vector<string> barcode;
    while(cin>>line && line != "q"){
        barcode.push_back(line);
    }
    combine_barcode_to_one_line(barcode);
    process_barcode(barcode);
}
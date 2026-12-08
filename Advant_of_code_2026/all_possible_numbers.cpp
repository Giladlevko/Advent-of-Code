#include<iostream>
#include<fstream>
#include<vector>
#include<queue>
#include<unordered_set>
#include<algorithm>
#include<unordered_map>
#include<string>
using namespace std;

//day 5 of the event

void backspace(int& current_num){
    string string_form = std::to_string(current_num);
    string_form.pop_back();
    if(string_form.empty()){string_form = "0";}
    //cout<<"back "<<string_form<<endl;
    current_num = std::stoi(string_form);
}

void change_occurrence(char a, char b,int& current_num){
    string string_form = std::to_string(current_num);
    replace(string_form.begin(),string_form.end(),a,b);
    //cout<<"change: "<<string_form<<endl;
    current_num = std::stoi(string_form);
}

void to_octal(int& current_num){
    int n = current_num;
    string result;
    if(n == 0){result = "0";}
    while(n>0){
        int remainder = n%8;
        result.insert(result.begin(),'0'+remainder);
        n /= 8;
    }
    //cout<<"octal: "<<result<<endl;
    current_num = std::stoi(result);
}

void append_num(int&current_num,char n){
    string string_form = std::to_string(current_num);
    string_form.push_back(n);
    current_num = std::stoi(string_form);
}

void handle_button(int& current_num,string button){
    if(button == "bksp"){backspace(current_num);}
    else if( button == "oct"){to_octal(current_num);}
    else if(button.size() == 1){
        append_num(current_num,button[0]);
    }
    else if(button.size() == 2){
        if(button[0] == '*'){
            current_num *= (button[1] - '0');
        }
        else{
            current_num /= (button[1] - '0');
        }
    }
    else if(button.size() == 4){
        change_occurrence(button[0],button.back(),current_num);
    }
}

struct result_data{
    int result = 0;
    int presses = 0;
};

void get_total_of_unique_results(vector<string>&buttons,bool many_button_presses){
    unordered_set<int> results;
    queue<result_data> inst_queue;
    inst_queue.push({0,0});
    while(!inst_queue.empty()){
        result_data data = inst_queue.front();
        inst_queue.pop();
        if(results.find(data.result) != results.end()){continue;}
        results.insert(data.result);
        if(data.presses<3 || many_button_presses){
            for(int i = 0; i<buttons.size(); i++){
                int current_result = data.result;
                
                handle_button(current_result,buttons[i]);
                //max is 4 digits
                if(current_result < 10000){
                    inst_queue.push({current_result,data.presses+1});
                }
            }
        }
        
    }
    int total = 0;
    for(const int& result:results){
        total+=result;
        //cout<<"unique result: "<<result<<endl;
    }
    cout<<total;
}

int main(){
    vector<string>buttons;
    string button;
    while(cin>>button && button!= "q"){
        button.pop_back();
        button.erase(0,1);
        buttons.push_back(button);
    }
    bool many_button_presses = true;
    get_total_of_unique_results(buttons, many_button_presses);
}
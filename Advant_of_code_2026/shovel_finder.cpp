#include<iostream>
#include<fstream>
#include<vector>
#include<queue>
#include<unordered_set>
#include<algorithm>
#include<unordered_map>
#include<utility>
#include<sstream>
#include<string>
#include<functional>
using namespace std;

//day 7 of the event


class row{
    public:
        row(vector<double> a,int i = -1):arr(a),pivot_index(i){}
        row(const row& other){
            arr = other.arr;
            pivot_index = other.pivot_index;
        }
        row() = default;
        double& operator[](int i){
            return arr[i];
        }
        const double& operator[](int i)const {
            return arr[i];
        }
        int size()const{
            return arr.size();
        }
        vector<double>arr;
        int pivot_index;
};

class graph{
    public:
        graph(vector<row>m):matrix(m),first_non_pivot_row(0){}
        graph(vector<vector<double>>m){
            vector<row>converted;
            for(const auto& v:m){
                converted.push_back(row(v));
            }
            matrix = converted;
            first_non_pivot_row = 0;
        }

        row& operator[](int i){
            return matrix[i];
        }
        const row& operator[](int i)const{
            return matrix[i];
        }

        int size()const{
            return matrix.size();
        }

        vector<row>matrix;
        int first_non_pivot_row;

};


pair<int,int> find_left_most_non_zero_in_non_pivot(const graph& g){
    int top = g.first_non_pivot_row;
    int size = g.size();
    int row_size = g[0].size();
    int best_row = -1;
    int first_non_zero = -1;
    for(int i = top; i<size; i++){

        for(int j = 0; j<row_size; j++){
            if(g[i][j] != 0){
                if(j<first_non_zero || first_non_zero == -1){
                    first_non_zero = j;
                    best_row = i;
                }
                break;
            }
            if(j>=first_non_zero && first_non_zero != -1){break;}
        }
    }
    return {best_row,first_non_zero};
}


void swap_to_top(int i,graph& g){
    int top = g.first_non_pivot_row;
    row temp = g[i];
    g[i] = g[top];
    g[top] = temp;
}

void resize_row(int best_row,int best_index,graph& g){
    double pivot_size = g[best_row][best_index];
    int row_size = g[0].size();
    for(int i = 0; i<row_size; i++){
        g[best_row][i] /= pivot_size;
    }
}

void subtruct_row_from_others(int best_row,int pivot_index,graph& g){
    int size = g.size();
    int row_size = g[0].size();
    for(int i = 0; i<size; i++){
        double subtruct_count = g[i][pivot_index];
        if(i == best_row){continue;}
        for(int j = 0; j<row_size; j++){
            g[i][j] -= g[best_row][j] * subtruct_count;
        }
    }
}


void guassian_elimination(graph& g){
    int graph_size = g.size();
    int pivot_index = 0;
    int best_row = 0;
    pair<int,int> best_row_and_index;

    while(g.first_non_pivot_row != graph_size && pivot_index != -1){

        best_row_and_index = find_left_most_non_zero_in_non_pivot(g);
        best_row = best_row_and_index.first;
        pivot_index = best_row_and_index.second;

        if(pivot_index == -1){break;}

        g[best_row].pivot_index = pivot_index;

        resize_row(best_row,pivot_index,g);

        subtruct_row_from_others(best_row,pivot_index,g);

        swap_to_top(best_row,g);

        g.first_non_pivot_row += 1;
    }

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
    string sub = s.substr(start);
    //cout<<sub<<endl;
    parts.push_back(std::stoi(sub));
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



vector<string> split(const string& s,string c){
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


unordered_map<string,int> build_symbol_index_map(vector<string>&inst_data,int&var_count){
    int current_index = 0;
    unordered_map<string,int>symb_index;
    for(const string&inst:inst_data){
        istringstream iss(inst);
        string symb_a , word_is, inst_type;
        iss >> symb_a >> word_is >> inst_type;
        if(symb_index.find(symb_a) == symb_index.end()){
            symb_index[symb_a] = current_index++;
        }
        if(inst_type == "at"){continue;}

        if(inst_type == "between"){
            string symb_b,word_and,symb_c;
            iss>>symb_b>>word_and>>symb_c;
            if(symb_index.find(symb_b) == symb_index.end()){
                symb_index[symb_b] = current_index++;
            }
            if(symb_index.find(symb_c) == symb_index.end()){
                symb_index[symb_c] = current_index++;
            }
        }
        //has to be the from type that starts as w is x,y from z
        else{
            string word_from,symb_b;
            iss>>word_from>>symb_b;
            if(symb_index.find(symb_b) == symb_index.end()){
                symb_index[symb_b] = current_index++;
            }
        }
    }
    var_count = current_index;
    return symb_index;
}



unordered_map<string,vector<string>> parse_instructions(vector<string>&inst_data){
    unordered_map<string,vector<string>>data;
    int current_index = 0;
    for(int i = 0; i<inst_data.size(); i++){
        vector<string>inst = split(inst_data[i]," is ");
        data[inst[0]].push_back(inst[1]);
    }
    return data;
}


pair<vector<vector<double>>,vector<vector<double>>> inst_to_equation(
    unordered_map<string,vector<string>>&ordered_inst,
    unordered_map<string,int>&symb_index,
    int var_count
){
    vector<vector<double>>x_equations;
    vector<vector<double>>y_equations;
    for(const auto& p:ordered_inst){
        for(const string& s:p.second){
            vector<double>x_equation(var_count+1,0);
            vector<double>y_equation(var_count+1,0);
            vector<string> inst = split(s," ");
            if(inst[0] == "at"){
                coord pos(inst[1]);
                int index = symb_index[p.first];
                x_equation[index] = 1;
                y_equation[index] = 1;
                x_equation[var_count] = pos.x;
                y_equation[var_count] = pos.y;
            }
            else if(inst[0] == "between"){
                int index_a = symb_index[p.first];
                int index_b = symb_index[inst[1]];
                int index_c = symb_index[inst[3]];
                x_equation[index_a] = -2;
                x_equation[index_b] = 1;
                x_equation[index_c] = 1;
                y_equation[index_a] = -2;
                y_equation[index_b] = 1;
                y_equation[index_c] = 1;
            }
            //from case: w is x,y from z
            else{
                coord shift(inst[0]);
                int index_a = symb_index[p.first];
                int index_b = symb_index[inst[2]];
                x_equation[index_a] = 1;
                x_equation[index_b] = -1;
                x_equation[var_count] = shift.x;
                y_equation[index_a] = 1;
                y_equation[index_b] = -1;
                y_equation[var_count] = shift.y;
            }
            x_equations.push_back(x_equation);
            y_equations.push_back(y_equation);
        }
    }
    ///return equation matrix then solve using guassian elimination
    return {x_equations,y_equations};
}


int find_item_index_in_guassian_graph(int item_index,graph&g){
    for(int i = 0; i<g.size(); i++){
        if(g[i].pivot_index == item_index){
            return i;
        }
    }
    return -1;
}

void solve_item_positions(vector<string>&inst_data){
    int var_count = 0;
    unordered_map<string,int>symb_index = build_symbol_index_map(inst_data,var_count);
    unordered_map<string,vector<string>>ordered_inst = parse_instructions(inst_data);
    pair<vector<vector<double>>,vector<vector<double>>> equations = inst_to_equation(ordered_inst,symb_index,var_count);
    graph graph_x(equations.first);
    graph graph_y(equations.second);
    guassian_elimination(graph_x);
    guassian_elimination(graph_y);
    int index_X = symb_index["X"];
    int index_shovel = symb_index["SHOVEL"];
    //cout<<"X index: "<<index_X<<" and shovel index: "<<index_shovel<<"\n";
    
    int g_shovel_x_index = find_item_index_in_guassian_graph(index_shovel,graph_x);
    int g_shovel_y_index = find_item_index_in_guassian_graph(index_shovel,graph_y);
    cout<<"Part 2 - shovel position: ";
    cout<<graph_x[g_shovel_x_index][var_count]<<","<<graph_y[g_shovel_y_index][var_count]<<endl;
    
    int g_X_x_index = find_item_index_in_guassian_graph(index_X,graph_x);
    int g_X_y_index = find_item_index_in_guassian_graph(index_X,graph_y);
    cout<<"Part 2 - X position: ";
    cout<<graph_x[g_X_x_index][var_count]<<","<<graph_y[g_X_y_index][var_count]<<"\n";
}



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
    unordered_map<string,coord>answer_map;
    for(int i = 0; i<inst_data.size(); i++){
        vector<string> a = split(inst_data[i]," is ");
        ordered_inst[a[0]] = a[1];
    }
    cout<<"part 1 shovel: ";
    coord shovel_pos = find_item("SHOVEL",ordered_inst,answer_map);
    cout<<shovel_pos.x <<","<<shovel_pos.y<<endl;

    //need to implement guassian elimination for part 2
    //cout<<"part 2 X: ";
    //coord x_pos = find_item("X",ordered_inst,answer_map);
    //cout<<x_pos.x <<","<<x_pos.y<<endl;
}

int main(){
    string s;
    vector<string>data;
    while(getline(cin, s) && s!= "q"){
        data.push_back(s);
    }
    find_shovel(data);
    solve_item_positions(data);
}
#include <iostream>
#include <fstream>
#include <string>
#include "json.hpp"   
#include <cstdio>
#include <ctime> 
#include <algorithm>
#include <iomanip>
#include <sstream>
using json = nlohmann::json;
using namespace std;
string get_today(){
    time_t now=time(0);
    tm itm;
    localtime_s(&itm,&now);
    stringstream ss;
    ss << itm.tm_year+1900 << " - "
       << setfill('0') << setw(2) << itm.tm_mon+1 << " - "
       << setfill('0') << setw(2) << itm.tm_mday;

    return ss.str();
}

string get_time() {
    time_t now = time(0);
    tm itm;
    localtime_s(&itm, &now);

    stringstream ss;
    ss << setfill('0') << setw(2) << itm.tm_hour << " : "
       << setfill('0') << setw(2) << itm.tm_min ;

    return ss.str();
}

bool file_found(){
    ifstream inFile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    if (inFile.is_open()) {   
        inFile.close();
        return true;
    } else {
        return false;  
    }
}
void _ratio(){
    json tasks;
    ifstream inFile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    if (inFile.is_open()) {
        inFile >> tasks;  
        inFile.close();
    } else {
        tasks["tasks"] = {};  
    }
    string complete="completed "+to_string(tasks["marked"].size())+" from "+to_string(tasks["tasks"].size());
    string remain="remains : "+to_string(tasks["tasks"].size()-tasks["marked"].size());
    cout<<complete<<endl;
    cout<<remain<<endl;
    cout << "tasks done by : "
     << (static_cast<double>(tasks["marked"].size()) / tasks["tasks"].size()) * 100 
     << '%' << endl;

    if (tasks["marked"].size()==tasks["tasks"].size()){
           
        cout<<"Perfect"<<endl;
            
        }
    
}

void clear() {
    cout << "Press Enter to continue...";
    cin.ignore(); 
    cin.get(); 
    cout << "\033[2J\033[1;1H";  
}

void add_task(string name_task){
    json tasks;

    ifstream inFile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    if (inFile.is_open()) {
        inFile >> tasks;   
        inFile.close();
    } else {
        tasks["tasks"] = {};  
    }
    bool found;
    for(string task : tasks["tasks"]){
        if (name_task==task){
            found = true;
            break;
        }else{
            found = false;
        }
    }
    if(!found){
        tasks["tasks"].push_back(name_task);
        cout<<name_task<<" is added to file"<<endl;
    }else{
        cout<<"your task : "<<name_task<<" is already added!!!!!"<<endl;
    }
    
    
    ofstream outFile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json"); 
    outFile << tasks.dump(4); 
    outFile.close();
    

}
void show_all_task(){
    json tasks;

    ifstream inFile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    if (inFile.is_open()) {
        inFile >> tasks;   
        inFile.close();
    } else{ 
        cout<<"file is empty"<<endl;
        return;
    }
    for (int i =0;i<tasks["tasks"].size();i++){
        cout<<i+1<<" -"<<tasks["tasks"][i]<<endl;
        cout<<"-----------------------------------------------"<<endl;
    }

}

void mark_task(string name_task){
    json tasks;

    ifstream inFile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    if (inFile.is_open()) {
        inFile >> tasks;   
        inFile.close();
        int check=0;
        int check2=0;
        for (string task : tasks["tasks"]){
            if (name_task==task){
                check++;
            }
        }
        for (auto &task : tasks["marked"]) {
            if (task.is_object() && task.contains("task")) {
                if (name_task == task["task"]) {
                    check2++;

        }
    }
}
        if(check>0 and check2==0){
            tasks["marked"].push_back({{"task",name_task},{"acheived at",get_time()}});
            ofstream outfile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
            outfile<<tasks.dump(4);
            outfile.close();
        } else if (check == 0) {
            cout << name_task << " is not found in tasks list!" << endl;
        } else if (check2 > 0) {
            cout << name_task << " is already marked before!" << endl;
}

        
        
        
    }else {
        cout<<"file is empty"<<endl;
        return;
    }
}
void show_complete_tasks(){
    json tasks;
    ifstream infile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    if(infile.is_open()){
        infile>>tasks;
        infile.close();
        for (int i=0;i<tasks["marked"].size();i++){
            cout<<i+1<<" - "<<tasks["marked"][i]["task"]<< " Done At : "<<tasks["marked"][i]["acheived at"] <<endl;
        }
}else{
    cout<<"File is not found";
}
}
void show_remian_tasks() {
    json tasks;
    ifstream infile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    if (infile.is_open()) {
        infile >> tasks;
        infile.close();

        for (auto &task : tasks["tasks"]) {
            bool isMarked = false;

            for (auto &m : tasks["marked"]) {
                if (m["task"] == task) {
                    isMarked = true;
                    break;
                }
            }

            if (!isMarked) {
                cout << task << "       ---Remain---" << endl;
            }
        }
    } else {
        cout << "File is not found";
    }
}

void reset_factory(){
ifstream check_exist("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
if (check_exist.is_open()){ 
    check_exist.close(); 
    remove("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
}else{
    cout<<"json file already removed!!!!"<<"\n";
    }
ifstream check_exist2("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\daily_report.csv");
if (check_exist2.is_open()){ 
    check_exist2.close(); 
    remove("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\daily_report.csv");
}else{
    cout<<"csv file already removed!!!!"<<"\n";
    }
}
void delete_complete_tasks(){
    json tasks;
    ifstream check_exist("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
if (check_exist.is_open()){ 
    check_exist>>tasks; 
    check_exist.close();   
    tasks["marked"].clear();
    ofstream outfile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    outfile<<tasks.dump(4);
    outfile.close();
}else{
    cout<<"file already removed!!!!"<<"\n";
    }
}

void rename_task(string task_name){
    
    string new_task;
    json tasks;
    ifstream infile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    if (infile.is_open()){
        infile>>tasks;
        infile.close();
        int check =0;
        for (int i = 0;i<tasks["tasks"].size();i++){
            if (task_name==tasks["tasks"][i]){
                check++;
            }
        }
        if (check==0){
            cout<<"this task is not found : "<<task_name<<endl;
            return ;
        }
        for(int i = 0;i<tasks["tasks"].size();i++){
            if (tasks["tasks"][i]==task_name){
                cout<<"Enter new task:";       
                getline(cin,new_task);
                cin.ignore();
                tasks["tasks"][i]=new_task;
                

            }
            
        }
        for (int i = 0;i<tasks["marked"].size();i++){
            if (tasks["marked"][i]["task"]==task_name){
                tasks["marked"][i]["task"]=new_task;
            }
        }
        ofstream outfile ("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
        outfile<<tasks.dump(4);
        outfile.close();
        
    }else{
        cout<<"file is not found!!!"<<endl;
        return ;
    }
}
void save_today_to_csv() {
    json tasks;
    ifstream infile("C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\tasks.json");
    if (!infile.is_open()) {
        cout << "Json file not found!" << endl;
        return;
    }
    infile >> tasks;
    infile.close();

    string today = get_today();
    int total = tasks["tasks"].size();
    int done = tasks["marked"].size();
    int remain = total - done;
    double ratio = total > 0 ? (static_cast<double>(done) / total) * 100 : 0.0;

    string new_line = today + "," 
                    + to_string(total) + "," 
                    + to_string(done) + "," 
                    + to_string(remain) + "," 
                    + to_string(ratio);

    string csv_path = "C:\\Users\\ONLINE\\Desktop\\programming\\c++\\cs50 iti\\final project\\daily_report.csv";
    
    ifstream csv_in(csv_path);
    vector<string> lines;
    bool found = false;

    if (csv_in.is_open()) {
        string line;
        while (getline(csv_in, line)) {
            if (line.rfind(today + ",", 0) == 0) {
                lines.push_back(new_line);
                found = true;
            } else {
                lines.push_back(line);
            }
        }
        csv_in.close();
    }
    if (!found) {
        lines.push_back(new_line);
    }

    ofstream csv_out(csv_path);
    if (!csv_out.is_open()) {
        cout << "Can't open CSV file for writing!" << endl;
        return;
    }

    for (size_t i = 0; i < lines.size(); i++) {
        csv_out << lines[i];
        if (i != lines.size() - 1) csv_out << "\n";
    }

    csv_out.close();
    cout << "Daily report saved/updated successfully!" << endl;
}



int main() {
    
    
    while (true){
        int user_input;
        cout<<"Today : "<<get_today()<<endl;
        cout<<"Time : "<<get_time()<<endl;
        cout << "1 - add tasks\n2 - show info file\n3 - mark task \n4 - show complete tasks \n5 - show remain tasks \n6 - clear marked tasks\n7 - rename task\n8 - create report on the day\n0 - Reset\nEnter: ";
        
        if (!(cin >> user_input)) {  
            cin.clear();             
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << "Invalid input! Please enter 0,1,2,3,4,5,6,7,8 only!!!!" << endl;
            cin.ignore(); 
            clear();
            continue;              
        }

        clear();
  
        if (user_input==1){
            cout<<"1- add task:"<<endl;
            cout<<"added in file:"<<endl;
            show_all_task();
            cout << "Enter your task: ";
            string task;
            getline(cin,task);
            add_task(task);
            show_all_task();
            _ratio();
            clear();
        }else if (user_input==2){
            cout<<"2- show info file:"<<endl;
            if(file_found()){
                show_all_task();
                _ratio();
                clear();
            }else{
               cout<<"file is not found"<<endl;
               clear(); 
            }
            
            
        }else if(user_input==3){
            cout<<"3- mark task:"<<endl;
            if(file_found()){
                show_remian_tasks();
                cout<<"Enter the task:";
                string task;getline(cin,task);
                mark_task(task);
                _ratio();
                clear();                
            }else{
                cout<<"file is not found"<<endl;
                clear();   
            }
            
        }else if(user_input==4){
            cout<<"4 - show complete tasks"<<endl;
            if(file_found()){
                show_complete_tasks();
                _ratio();
                clear();            
            }else{
                cout<<"file is not found"<<endl;
                clear(); 
            }
            

        }else if (user_input==5){
            cout<<"5 - show remain tasks"<<endl;
            if (file_found()){
                show_remian_tasks();
                _ratio();
                clear();
            }else{
               cout<<"file is not found"<<endl;
               clear();  
            }
            
        }else if(user_input==6){
            cout<<"6 - clear marked tasks"<<endl;
            delete_complete_tasks();
            clear();
        }else if(user_input==7){
            cout<<"7 - rename task"<<endl;
            if(file_found()){
                cout<<"tasks in file: "<<endl;
                show_all_task();
                string old_task; 
                cout<<"Enter old task:";
                getline(cin,old_task);
                cin.ignore();
                rename_task(old_task);
                clear();
            }else{
                cout<<"file is not found"<<endl;
                clear();
            }
        }else if(user_input==8){
            cout<<"8-create report on the day"<<endl;
            save_today_to_csv();
            clear();
        }else if(user_input==0){
            cout<<"0 - Reset"<<endl;
            reset_factory();
            clear();
        }else{
            cout<<"please enter 0,1,2,3,4,5,6,7,8 only!!!"<<endl;
            clear();
        }
    }
return 0;
  
}

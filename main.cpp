#include "../include/db.h"
#include<iostream>
#include<sstream>
using namespace std;
int main(){
    // cout<<"Starting database engine...\n";
    Kvstore db("./data");
    cout<<"\n=== Welcome to MyDb Engine ===\n";
    cout<<"Commands: SET <key> <val>| GET <key>| DEL <key> |EXIT\n\n";
    string input;
    while(true){
        cout<< "db> ";
         getline(cin,input);
         if(input=="EXIT"||input=="exit"){
            cout<<"Shutting down successfully...\n";
            break;
         }
         stringstream ss(input);
         string command, key,val;
         ss>>command;
         if(command=="SET"){
              ss>>key>>val;
              db.put(key,val);
              cout<<"OK\n";
         }
         else if(command=="GET"){
               ss>>key;
               cout<<db.get(key)<<"\n";
         }
         else if(command=="DEL"){
            ss>>key;
            db.del(key);
            cout<<"OK\n";
         }
         else if(command !=""){
            cout << "Error: Unknown command. Try SET, GET, or DEL.\n";
         }

    }
    
        return 0;
}





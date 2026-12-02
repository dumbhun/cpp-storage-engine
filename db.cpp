#include "../include/db.h"
#include <iostream>
using namespace std;
Kvstore::Kvstore(const string&direct){
    wal_path = direct+"/wal.log";
    recover_from_wal();
    wal_file.open(wal_path,ios::app);
    
}
Kvstore::~Kvstore(){
    if(wal_file.is_open()){
        wal_file.close();
    }
}
void Kvstore::recover_from_wal(){
    ifstream infile(wal_path);
    if(!infile.is_open()){return;}
    string line;
    while(getline(infile,line)){
        size_t pos = line.find(',');

            if(pos!=string::npos){
                string key = line.substr(0,pos);
                string val = line.substr(pos+1);
                if(val==""){
                    memtable.erase(key);
                }
                else{
                    memtable[key] = val;
                }
              }
    }

    cout<< "Recovered " << memtable.size() << "keys from disk.\n";



}
 void Kvstore::put(const string&key,const string&val){
     wal_file<<key<<","<<val<<"\n";
     wal_file.flush();

     memtable[key] = val;
    }
string Kvstore::get(const string& key){
    if(memtable.find(key)!=memtable.end()){
        return memtable[key];
    }
    return "Key not found";
}
void Kvstore::del(const string&key){
      wal_file<<key<<","<<""<<"\n";
      wal_file.flush();
      memtable.erase(key);
}
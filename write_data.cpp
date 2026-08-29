#include <fstream>
#include <iostream>
using namespace std;

void writeF(const string& str, const string& source){
    ofstream write;
    write.open(source);
    write << str << endl;
    write.close();
}

void readF(const string& source) {
    ifstream read;
    read.open(source);
    
    if(read.fail() && !read.good()){
        cerr << "Couldn't find the file or file is corrupted!" << endl;
        return;
    }
    string line;
    while (getline(read, line)){
        cout << line << endl;
    }
}

int main(){
    string path = "sources/testfile.txt";
    writeF("Hello World!", path);
    readF(path);
    return 0;
}
#include <fstream>
#include <iostream>
using namespace std;

int main(){
    ofstream write;
    write.open("sources/testfile.txt", ios::app);
    write << "Welcome to RUPP IT" << "\n";
    write.close();
    return 0;
}
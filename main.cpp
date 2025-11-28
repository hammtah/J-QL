#include <iostream>

#include "Reader.h"
#include "string"
using namespace std;
int main() {
    Reader r("/home/taha/CLionProjects/json-parser/data.json");
    r.readFile();
    string s = r.getText();
    std::cout << s;
    return 0;
}
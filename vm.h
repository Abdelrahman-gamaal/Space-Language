#ifndef VM_H
#define VM_H
#include <variant>
#include <vector>
#include <string>
#include <stack>
#include <map>

using namespace std;
using Value = variant<int, string>;
class VirtualMachine {

private:
    stack<Value> st;

map<string, Value> variables;

public:
    void execute(vector<string> instructions);
};

#endif
#ifndef CODEGEN_H
#define CODEGEN_H

#include <vector>
#include <string>
#include "ast.h"

using namespace std;

class CodeGenerator {

private:
    vector<string> instructions;

    int labelCounter = 0;

public:
    void generate(ASTNode* root);

    void printInstructions();

    vector<string> getInstructions();

    string newLabel();

private:
    void visit(ASTNode* node);
};

#endif
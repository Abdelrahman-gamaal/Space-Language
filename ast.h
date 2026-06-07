#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
using namespace std;

struct ASTNode {

    string type;     // نوع النود (Assignment, Number, etc)
    string value;    // القيمة (x, 10, + ...)
    vector<ASTNode*> children;

    ASTNode(string t, string v = "") {
        type = t;
        value = v;
    }

    void addChild(ASTNode* child) {
        children.push_back(child);
    }
};

#endif

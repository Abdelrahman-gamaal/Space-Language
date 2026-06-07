#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "symboltable.h"

class SemanticAnalyzer {

private:
    SymbolTable table;

public:
    void analyze(ASTNode* root);

private:
    void visit(ASTNode* node);
    void handleDeclaration(ASTNode* node);
    void handleAssignment(ASTNode* node);
    void handleExpression(ASTNode* node);
};

#endif
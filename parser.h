#ifndef PARSER_H
#define PARSER_H

// Protection against duplication

#include <vector>
#include <iostream>

#include "token.h"
#include "ast.h"
#include "symboltable.h"

using namespace std;

class Parser {

private:

    vector<Token> tokens; // tokens come from scanner
    int pos;              // pointer works on tokens

public:

    Parser(vector<Token> t); // Initialization

    Token current(); // current token

    void match(TokenType t); // match function

    ASTNode* parse();

    // ================= NON TERMINALS =================

    ASTNode* program();

    ASTNode* statement();

    ASTNode* declaration();

    ASTNode* assignment();
    ASTNode* assignmentExpression();

    ASTNode* command();

    ASTNode* scanStatement();

    ASTNode* adjustStatement();

    ASTNode* orbitStatement();

    ASTNode* launchStatement();
  ASTNode* cycleStatement();

    ASTNode* block();

    // ================= EXPRESSIONS =================

    ASTNode* expression(); // + -
    ASTNode* logical();

    ASTNode* comparison();
    ASTNode* arithmetic();

    ASTNode* term(); // * /

    ASTNode* factor(); // numbers, identifiers, ()

};

#endif
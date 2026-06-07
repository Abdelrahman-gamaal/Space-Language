#include "semantic.h"
#include <iostream>
#include <cctype>

using namespace std;

// ================= START =================
void SemanticAnalyzer::analyze(ASTNode* root) {

    table.pushScope(); // global scope
    visit(root);
}

// ================= VISIT =================
void SemanticAnalyzer::visit(ASTNode* node) {

    if (!node) return;

    // ===== Program =====
    if (node->type == "Program") {
        for (auto child : node->children)
            visit(child);
    }

    // ===== Declaration =====
    else if (node->type == "Declaration") {
        handleDeclaration(node);
    }

    // ===== Assignment =====
    else if (node->type == "Assignment") {
        handleAssignment(node);
    }

    // ===== Operator (+ - * /) =====
    else if (node->type == "Operator") {
        handleExpression(node);
    }

    // ===== Value =====
    else if (
    node->type == "Value"
) {

        // لو مش رقم → يبقى variable
        if (
    !isdigit(node->value[0]) &&
    node->value[0] != '"'
) {

            SymbolRow* row = table.lookup(node->value);

            if (!row) {
                cout << "Semantic Error: Variable '" 
                     << node->value << "' not declared\n";
                exit(1);
            }
        }
    }

    // ===== Command =====
    else if (node->type == "Command") {
        for (auto child : node->children)
            visit(child);
    }

    // ===== fallback =====
    else {
        for (auto child : node->children)
            visit(child);
    }
}

// ================= DECLARATION =================
void SemanticAnalyzer::handleDeclaration(ASTNode* node) {

    string name = node->value;
    string type = node->children[0]->value;

    // declare variable
    table.declareIdentifier(name, type);

    // لو فيه expression (initialization)
    if (node->children.size() > 1) {
        visit(node->children[1]);
    }
}

// ================= ASSIGNMENT =================
void SemanticAnalyzer::handleAssignment(ASTNode* node) {

    string name = node->value;

    SymbolRow* row = table.lookup(name);

    if (!row) {
        cout << "Semantic Error: Variable '" 
             << name << "' not declared\n";
        exit(1);
    }

    // تحليل expression
    visit(node->children[0]);
}

// ================= EXPRESSION =================
void SemanticAnalyzer::handleExpression(ASTNode* node) {

    for (auto child : node->children) {
        visit(child);
    }
}
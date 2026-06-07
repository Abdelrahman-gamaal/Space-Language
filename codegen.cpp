#include "codegen.h"
#include <iostream>
#include <cctype>

using namespace std;

// ================= LABEL =================
string CodeGenerator::newLabel() {

    return "L" + to_string(labelCounter++);
}

// ================= START =================
void CodeGenerator::generate(ASTNode* root) {

    visit(root);
}

// ================= GET =================
vector<string> CodeGenerator::getInstructions() {

    return instructions;
}

// ================= PRINT =================
void CodeGenerator::printInstructions() {

    cout << "\n===== BYTECODE =====\n";

    for (auto& ins : instructions)
        cout << ins << endl;
}

// ================= VISIT =================
void CodeGenerator::visit(ASTNode* node) {

    if (!node) return;

    // ================= Program =================
    if (node->type == "Program") {

        for (auto child : node->children)
            visit(child);
    }

    // ================= Block =================
    else if (node->type == "Block") {

        for (auto child : node->children)
            visit(child);
    }
    // ================= Launch =================
else if (node->type == "Launch") {

    visit(node->children[0]);
}

   // ================= Adjust =================
else if (node->type == "Adjust") {

    visit(node->children[0]);
}
  // ================= Scan =================
else if (node->type == "Scan") {

    string elseLabel = newLabel();
    string endLabel = newLabel();

    // condition
    visit(node->children[0]);

    instructions.push_back(
        "JMP_IF_FALSE " + elseLabel
    );

    // if block
    visit(node->children[1]);

    instructions.push_back(
        "JMP " + endLabel
    );

    // else label
    instructions.push_back(
        "LABEL " + elseLabel
    );

    // adjust block (optional)
    if (node->children.size() > 2) {

        visit(node->children[2]);
    }

    // end label
    instructions.push_back(
        "LABEL " + endLabel
    );
}
// ================= Orbit =================
else if (node->type == "Orbit") {

    string startLabel = newLabel();
    string endLabel = newLabel();

    // start
    instructions.push_back(
        "LABEL " + startLabel
    );

    // condition
    visit(node->children[0]);

    instructions.push_back(
        "JMP_IF_FALSE " + endLabel
    );

    // body
    visit(node->children[1]);

    // loop back
    instructions.push_back(
        "JMP " + startLabel
    );

    // end
    instructions.push_back(
        "LABEL " + endLabel
    );
}
// =================cycle =================
else if (node->type == "Cycle") {

    string startLabel = newLabel();
    string endLabel = newLabel();

    // init
    visit(node->children[0]);

    // start
    instructions.push_back(
        "LABEL " + startLabel
    );

    // condition
    visit(node->children[1]);

    instructions.push_back(
        "JMP_IF_FALSE " + endLabel
    );

    // body
    visit(node->children[3]);

    // update
    visit(node->children[2]);

    // loop back
    instructions.push_back(
        "JMP " + startLabel
    );

    // end
    instructions.push_back(
        "LABEL " + endLabel
    );
}
    // ================= Declaration =================
    else if (node->type == "Declaration") {

        // declaration with initialization
        if (node->children.size() > 1) {

            visit(node->children[1]);

            instructions.push_back(
                "STORE " + node->value
            );
        }
    }

    // ================= Assignment =================
    else if (node->type == "Assignment") {

        visit(node->children[0]);

        instructions.push_back(
            "STORE " + node->value
        );
    }

    // ================= Operator =================
   // ================= Operator =================
// ================= Operator =================
else if (node->type == "Operator") {

    // left
    visit(node->children[0]);

    // right
    visit(node->children[1]);

    // arithmetic
    if (node->value == "+")
        instructions.push_back("ADD");

    else if (node->value == "-")
        instructions.push_back("SUB");

    else if (node->value == "*")
        instructions.push_back("MUL");

    else if (node->value == "/")
        instructions.push_back("DIV");

    // comparisons
    else if (node->value == ">")
        instructions.push_back("GT");

    else if (node->value == "<")
        instructions.push_back("LT");

    else if (node->value == "==")
        instructions.push_back("EQ");

    else if (node->value == "!=")
        instructions.push_back("NEQ");

    else if (node->value == ">=")
        instructions.push_back("GTE");

    else if (node->value == "<=")
        instructions.push_back("LTE");

    // logical
    else if (node->value == "&&")
        instructions.push_back("AND");

    else if (node->value == "||")
        instructions.push_back("OR");
}
    // ================= Value =================
   else if (node->type == "Value") {

    bool isNumber = isdigit(node->value[0]);

    if (isNumber) {

        instructions.push_back(
            "PUSH " + node->value
        );
    }

    else {

        instructions.push_back(
            "LOAD " + node->value
        );
    }
}

// ================= String =================
else if (node->type == "String") {

    instructions.push_back(
        "PUSH_STR " + node->value
    );
}
    // ================= Command =================
    // ================= Command =================
else if (node->type == "Command") {

    ASTNode* cmd = node->children[0];

    // transmit x;
    if (cmd->type == "transmit") {

        visit(cmd->children[0]);

        instructions.push_back("PRINT");
    }
    else if (cmd->type == "receive") {

    instructions.push_back(
        "INPUT " + cmd->children[0]->value
    );
}
}
}
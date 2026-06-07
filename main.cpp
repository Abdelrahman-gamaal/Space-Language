#include <iostream>
#include <fstream>
#include "scanner.h"
#include "parser.h"
#include "token.h"
#include "ast.h"
#include "semantic.h"   // 🔥 إضافة
#include "codegen.h"
#include "vm.h"
using namespace std;

// 🔥 طباعة AST (terminal)
void printTree(ASTNode* node, string prefix = "", bool isLast = true) {

    cout << prefix;

    if (isLast) {
        cout << "\\-- ";
        prefix += "    ";
    } else {
        cout << "|-- ";
        prefix += "|   ";
    }

    cout << node->type;

    if (node->value != "")
        cout << ": " << node->value;

    cout << endl;

    for (int i = 0; i < node->children.size(); i++) {
        printTree(node->children[i], prefix, i == node->children.size() - 1);
    }
}

// 🔥 Graphviz (ملون)
void generateDOT(ASTNode* node, ofstream& out, int& id) {

    int currentId = id++;

    string color = "lightblue";

    if (node->type == "Program") color = "lightgray";
    else if (node->type == "Declaration") color = "lightgreen";
    else if (node->type == "Assignment") color = "yellow";
    else if (node->type == "Command") color = "violet";
    else if (node->type == "Operator") color = "orange";
    else if (node->type == "Value") color = "lightblue";
    else if (node->type == "Type") color = "pink";

    out << "node" << currentId << " [label=\""
        << node->type;

    if (node->value != "")
        out << ": " << node->value;

    out << "\", style=filled, fillcolor=\"" << color << "\"];\n";

    for (auto child : node->children) {
        int childId = id;
        generateDOT(child, out, id);
        out << "node" << currentId << " -> node" << childId << ";\n";
    }
}

// 🔥 JSON (للـ GUI)
void toJSON(ASTNode* node, ofstream& out) {

    out << "{";
    out << "\"name\": \"" << node->type;

    if (node->value != "")
        out << ": " << node->value;

    out << "\"";

    if (!node->children.empty()) {
        out << ", \"children\": [";
        for (int i = 0; i < node->children.size(); i++) {
            toJSON(node->children[i], out);
            if (i != node->children.size() - 1)
                out << ",";
        }
        out << "]";
    }

    out << "}";
}

int main() {

string code = R"(


launch {

    cycle(unit i = 0; i < 5; i = i + 1) {

        transmit i;
    }
}
)";

    // ================= SCANNER =================
    Scanner scanner(code);
    vector<Token> tokens = scanner.scanTokens();

    cout << "-----------------------------\n";
    cout << "VALUE\t\tTYPE\n";
    cout << "-----------------------------\n";

    for (auto t : tokens) {
        cout << t.value << "\t\t" << tokenTypeToString(t.type) << endl;
    }

    // ================= PARSER =================
    cout << "\nPARSER + AST\n";

    Parser parser(tokens);
    ASTNode* tree = parser.parse();

    // ================= SEMANTIC =================
    SemanticAnalyzer sa;
    sa.analyze(tree);

    cout << "\nSemantic Analysis Passed\n";

    // ================= CODE GENERATION =================
CodeGenerator cg;

cg.generate(tree);

cg.printInstructions();
// ================= SAVE BYTECODE =================

ofstream bout("bytecode.txt");

for (auto ins : cg.getInstructions()) {

    bout << ins << endl;
}

bout.close();
// ================= VIRTUAL MACHINE =================
VirtualMachine vm;

vm.execute(
    cg.getInstructions()
);
    // ================= OUTPUT =================

    // 🔥 terminal view
    cout << "\nAST TREE:\n";
    printTree(tree);

    // 🔥 DOT
    ofstream dot("ast.dot");
    dot << "digraph AST {\n";
    dot << "node [shape=box, style=filled, fontname=\"Arial\"];\n";
    dot << "edge [color=gray];\n";

    int id = 0;
    generateDOT(tree, dot, id);

    dot << "}\n";
    dot.close();

    system("\"C:\\Program Files\\Graphviz\\bin\\dot.exe\" -Tpng ast.dot -o ast.png");

    // 🔥 JSON
    ofstream json("ast.json");
    toJSON(tree, json);
    json.close();

    cout << "\nGenerated:\n";
    cout << "- ast.png (Colored Graph)\n";
    cout << "- ast.json (GUI)\n";

    return 0;
}
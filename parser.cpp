#include "parser.h"
#include "ast.h"

Parser::Parser(vector<Token> t) {
    tokens = t;
    pos = 0;
}

Token Parser::current() {

    if (pos < tokens.size())
        return tokens[pos];

    return Token(END_OF_FILE, "");
}

void Parser::match(TokenType t) {

    if (current().type == t)
        pos++;

    else {

        cout << "Expected " << t
             << " but found "
             << current().value
             << " at position "
             << pos << endl;

        exit(1);
    }
}

// ================= PARSE =================
ASTNode* Parser::parse() {

    ASTNode* root = program();

    cout << "Parsing Finished\n";

    return root;
}

// ================= PROGRAM =================
ASTNode* Parser::program() {

    ASTNode* root = new ASTNode("Program");

    bool hasLaunch = false;

    while (current().type != END_OF_FILE) {
  // skip comments
    if (current().type == COMMENT) {

        pos++;
        continue;
    }



        if (
            current().type == KEYWORD &&
            current().value == "launch"
        ) {

            if (hasLaunch) {

                cout << "Only one launch block allowed\n";
                exit(1);
            }

            hasLaunch = true;

            root->addChild(
                launchStatement()
            );
        }

        else {

            cout << "Code must be inside launch block\n";
            exit(1);
        }
    }

    return root;
}

// ================= STATEMENT =================
ASTNode* Parser::statement() {

    if (current().type == DATATYPE)
        return declaration();

    else if (current().type == IDENTIFIER)
        return assignment();

   else if (current().type == KEYWORD) {

    if (current().value == "scan")
        return scanStatement();

    else if (current().value == "orbit")
        return orbitStatement();

    else if (current().value == "launch")
    return launchStatement();    
   else if (current().value == "cycle")
    return cycleStatement();

    return command();
}

    else {

        cout << "Invalid Statement "
             << current().value << endl;

        exit(1);
    }
}

// ================= DECLARATION =================
ASTNode* Parser::declaration() {

    string dtype = current().value;
    match(DATATYPE);

    string name = current().value;
    match(IDENTIFIER);

    ASTNode* node =
        new ASTNode("Declaration", name);

    node->addChild(
        new ASTNode("Type", dtype)
    );

    // initialization
    if (current().value == "=") {

        match(OPERATOR);

        node->addChild(
            expression()
        );
    }

    match(SYMBOL);

    return node;
}

// ================= ASSIGNMENT =================
ASTNode* Parser::assignment() {

    string name = current().value;

    match(IDENTIFIER);

    match(OPERATOR);

    ASTNode* node =
        new ASTNode("Assignment", name);

    node->addChild(
        expression()
    );

    match(SYMBOL);

    return node;
}
// ================= ASSIGNMENT EXPRESSION =================
ASTNode* Parser::assignmentExpression() {

    string name = current().value;

    match(IDENTIFIER);

    match(OPERATOR);

    ASTNode* node =
        new ASTNode("Assignment", name);

    node->addChild(
        expression()
    );

    return node;
}

// ================= COMMAND =================
ASTNode* Parser::command() {

    string cmd = current().value;

    match(KEYWORD);

    ASTNode* node =
        new ASTNode("Command");

    ASTNode* cmdNode =
        new ASTNode(cmd);

   while (
    current().type == IDENTIFIER ||
    current().type == NUMBER ||
    current().type == STRING
) {

    string nodeType = "Value";

    if (current().type == STRING)
        nodeType = "String";

    cmdNode->addChild(
        new ASTNode(
            nodeType,
            current().value
        )
    );

    pos++;
}

    node->addChild(cmdNode);

    match(SYMBOL);

    return node;
}

// ================= BLOCK =================
ASTNode* Parser::block() {

    ASTNode* blockNode =
        new ASTNode("Block");

    // {
    match(SYMBOL);

    while (current().value != "}") {

    // skip comments
    if (current().type == COMMENT) {

        pos++;
        continue;
    }

    blockNode->addChild(
        statement()
    );
}

    // }
    match(SYMBOL);

    return blockNode;
}

// ================= SCAN =================
ASTNode* Parser::scanStatement() {

    // scan
    match(KEYWORD);

    ASTNode* node =
        new ASTNode("Scan");

    // condition
    node->addChild(
        expression()
    );

    // if block
    node->addChild(
        block()
    );

    // optional adjust
    if (
        current().type == KEYWORD &&
        current().value == "adjust"
    ) {

        node->addChild(
            adjustStatement()
        );
    }

    return node;
}

// ================= ADJUST =================
ASTNode* Parser::adjustStatement() {

    // adjust
    match(KEYWORD);

    ASTNode* node =
        new ASTNode("Adjust");

    node->addChild(
        block()
    );

    return node;
}
// ================= ORBIT =================
ASTNode* Parser::orbitStatement() {

    // orbit
    match(KEYWORD);

    ASTNode* node =
        new ASTNode("Orbit");

    // condition
    node->addChild(
        expression()
    );

    // block
    node->addChild(
        block()
    );

    return node;
}
// ================= launch =================
ASTNode* Parser::launchStatement() {

    // launch
    match(KEYWORD);

    ASTNode* node =
        new ASTNode("Launch");

    // body
    node->addChild(
        block()
    );

    return node;
}
// ================= cylce =================
ASTNode* Parser::cycleStatement(){

    // mission
    match(KEYWORD);

    ASTNode* node =
      new ASTNode("Cycle");

    // (
    match(SYMBOL);

    // init
    node->addChild(
        declaration()
    );

    // condition
    node->addChild(
        expression()
    );

    match(SYMBOL); // ;

    // update
    node->addChild(
    assignmentExpression()
);

    // )
    match(SYMBOL);

    // block
    node->addChild(
        block()
    );

    return node;
}
// ================= EXPRESSION (+ -) =================
ASTNode* Parser::expression() {

    return logical();
}
ASTNode* Parser::logical() {

    ASTNode* left = comparison();

    while (
        current().value == "&&" ||
        current().value == "||"
    ) {

        string op = current().value;

        match(OPERATOR);

        ASTNode* right = comparison();

        ASTNode* parent =
            new ASTNode("Operator", op);

        parent->addChild(left);
        parent->addChild(right);

        left = parent;
    }

    return left;
}
// ================= COMPARISON =================
ASTNode* Parser::comparison() {

    ASTNode* left = arithmetic();

    while (
        current().value == ">"  ||
        current().value == "<"  ||
        current().value == ">=" ||
        current().value == "<=" ||
        current().value == "==" ||
        current().value == "!="
    ) {

        string op = current().value;

        match(OPERATOR);

        ASTNode* right = arithmetic();

        ASTNode* parent =
            new ASTNode("Operator", op);

        parent->addChild(left);
        parent->addChild(right);

        left = parent;
    }

    return left;
}
ASTNode* Parser::arithmetic() {

    ASTNode* left = term();

    while (
        current().value == "+" ||
        current().value == "-"
    ) {

        string op = current().value;

        match(OPERATOR);

        ASTNode* right = term();

        ASTNode* parent =
            new ASTNode("Operator", op);

        parent->addChild(left);
        parent->addChild(right);

        left = parent;
    }

    return left;
}

// ================= TERM (* /) =================
ASTNode* Parser::term() {

    ASTNode* left = factor();

    while (
        current().value == "*" ||
        current().value == "/"
    ) {

        string op = current().value;

        match(OPERATOR);

        ASTNode* right = factor();

        ASTNode* parent =
            new ASTNode("Operator", op);

        parent->addChild(left);
        parent->addChild(right);

        left = parent;
    }

    return left;
}

// ================= FACTOR =================
ASTNode* Parser::factor() {

    // NUMBER or IDENTIFIER
 // NUMBER or IDENTIFIER or STRING
if (
    current().type == NUMBER ||
    current().type == IDENTIFIER ||
    current().type == STRING
) {

    string nodeType = "Value";

    if (current().type == STRING)
        nodeType = "String";

    ASTNode* node =
        new ASTNode(
            nodeType,
            current().value
        );

    pos++;

    return node;
}

    // ( expression )
    else if (current().value == "(") {

        match(OPERATOR);

        ASTNode* node =
            expression();

        if (current().value == ")")
            match(OPERATOR);

        else {

            cout << "Missing )" << endl;

            exit(1);
        }

        return node;
    }

    else {

        cout << "Invalid factor "
             << current().value
             << endl;

        exit(1);
    }
}
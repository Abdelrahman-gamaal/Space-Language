#include "scanner.h"
#include <cctype>
#include <set>

set<string> keywords = {
"launch",
"transmit",
"receive",
"scan",
"adjust",
"orbit",
"mission",
"cycle",
"dock",
"import",
"galaxy"
};

set<string> datatypes = {
"unit","decimal","signal","status"
};

Scanner::Scanner(string input) {
    code = input;
    pos = 0;
}

vector<Token> Scanner::scanTokens() {

    vector<Token> tokens;

    while (pos < code.size()) {

        char c = code[pos];

        if (isspace(c)) {
            pos++;
            continue;
        }

        if (isalpha(c)) {

            string word;

            while (pos < code.size() && (isalnum(code[pos]) || code[pos] == '_')) {
                word += code[pos];
                pos++;
            }

            if (keywords.count(word))
                tokens.push_back(Token(KEYWORD, word));

            else if (datatypes.count(word))
                tokens.push_back(Token(DATATYPE, word));

            else
                tokens.push_back(Token(IDENTIFIER, word));
        }

        else if (isdigit(c)) {

            string number;

            while (pos < code.size() && (isdigit(code[pos]) || code[pos] == '.')) {
                number += code[pos];
                pos++;
            }

            tokens.push_back(Token(NUMBER, number));
        }

        else if (c == '"') {

            pos++;

            string str;

            while (pos < code.size() && code[pos] != '"') {
                str += code[pos];
                pos++;
            }

            pos++;

            tokens.push_back(Token(STRING, str));
        }

        else if (c == '/' && pos + 1 < code.size() && code[pos + 1] == '/') {

            string comment;

            while (pos < code.size() && code[pos] != '\n') {
                comment += code[pos];
                pos++;
            }

            tokens.push_back(Token(COMMENT, comment));
        }

       else {

    // ===== double operators =====
    if (
        pos + 1 < code.size() &&
        (
            (c == '=' && code[pos + 1] == '=') ||
(c == '!' && code[pos + 1] == '=') ||
(c == '<' && code[pos + 1] == '=') ||
(c == '>' && code[pos + 1] == '=') ||
(c == '&' && code[pos + 1] == '&') ||
(c == '|' && code[pos + 1] == '|')
        )
    ) {

        string op = "";

        op += c;
        op += code[pos + 1];

        tokens.push_back(
            Token(OPERATOR, op)
        );

        pos += 2;
    }

    // ===== single operators =====
    else {

        string op(1, c);

        if (
            c == '+' ||
            c == '-' ||
            c == '*' ||
            c == '/' ||
            c == '=' ||
            c == '<' ||
            c == '>'
        )
        {
            tokens.push_back(
                Token(OPERATOR, op)
            );
        }

        else {

            tokens.push_back(
                Token(SYMBOL, op)
            );
        }

        pos++;
    }
}

    }

    tokens.push_back(Token(END_OF_FILE, "EOF"));

    return tokens;

}
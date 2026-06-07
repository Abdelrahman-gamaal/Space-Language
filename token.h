#ifndef TOKEN_H
#define TOKEN_H

#include <string>
using namespace std;

enum TokenType {
    KEYWORD,
    DATATYPE,
    IDENTIFIER,
    NUMBER,
    STRING,
    COMMENT,
    OPERATOR,
    SYMBOL,
    END_OF_FILE
};

struct Token {

    TokenType type;
    string value;

    Token(TokenType t, string v) {
        type = t;
        value = v;
    }
};

// 🔥 تحويل enum لنص
inline string tokenTypeToString(TokenType type) {
    switch (type) {
        case KEYWORD: return "KEYWORD";
        case DATATYPE: return "DATATYPE";
        case IDENTIFIER: return "IDENTIFIER";
        case NUMBER: return "NUMBER";
        case STRING: return "STRING";
        case COMMENT: return "COMMENT";
        case OPERATOR: return "OPERATOR";
        case SYMBOL: return "SYMBOL";
        case END_OF_FILE: return "EOF";
        default: return "UNKNOWN";
    }
}

#endif
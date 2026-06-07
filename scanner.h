#ifndef SCANNER_H
#define SCANNER_H

#include <vector>
#include <string>
#include "token.h"

using namespace std;

class Scanner {

private:
    string code;
    int pos;

public:
    Scanner(string input);

    vector<Token> scanTokens();

};

#endif
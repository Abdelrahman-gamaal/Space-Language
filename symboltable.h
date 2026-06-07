#ifndef SYMBOLTABLE_H
#define SYMBOLTABLE_H

#include <map>
#include <stack>
#include <string>

using namespace std;

class SymbolRow {

public:

	string name;
	string type;

	SymbolRow() {}
	SymbolRow(string n, string t) {

		name = n;
		type = t;

	}

};

class SymbolTable {

private:

	stack< map<string, SymbolRow> > scopes;

public:

	void pushScope(); 
	void popScope();

	void declareIdentifier(string name, string type);

	SymbolRow* lookup(string name);

};

#endif

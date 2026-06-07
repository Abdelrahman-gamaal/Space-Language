#include "symboltable.h"
#include <iostream>

void SymbolTable::pushScope() {

	scopes.push(map<string, SymbolRow>());

}

void SymbolTable::popScope() {

	if (!scopes.empty())
		scopes.pop();

}

void SymbolTable::declareIdentifier(string name, string type) {

	if (scopes.empty())
		pushScope();

	auto& current = scopes.top();

	if (current.count(name)) {

		cout << "Semantic Error: " << name << " already declared\n";
		exit(1);

	}

	current[name] = SymbolRow(name, type);

}

SymbolRow* SymbolTable::lookup(string name) {

	stack< map<string, SymbolRow> > temp = scopes;

	while (!temp.empty()) {

		auto& scope = temp.top();

		if (scope.count(name))
			return &scope[name];

		temp.pop();

	}

	return nullptr;

}
#pragma once
#include <iostream>
#include <vector>

using namespace std;

enum lexemeType {
	Identifier, Keyword, Number, String, Operator, Separator, Comment, Preproccessor
};

struct lexeme {
	lexemeType type;
	string value;
	size_t pos;
};

ostream& operator<<(ostream& os, const lexeme& l);
string lexemetostring(lexemeType t);

struct Context {
	vector<string>& preprocessors;
	vector<string>& commentMarks; //specific use
	vector<string>& stringMarks;
	vector<string>& separators;
	vector<string>& operators;
	vector<string>& keywords;
	Context(vector<string>& pp, vector<string>& cm, vector<string>& sm, vector<string>& sp, vector<string>& op, vector<string>& kw)
		: preprocessors(pp), commentMarks(cm), stringMarks(sm), separators(sp), operators(op), keywords(kw) {
	}
};
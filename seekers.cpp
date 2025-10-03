#include "seekers.h"

string seekAnyWord(string& content, size_t pos)
{
	string word = "";
	while (content[pos] != ' ' && content[pos] != '\t' && content[pos] != '\n') {
		word += content[pos];
		pos += 1;
	}
	return word;
}

void seekLexemes(string& content, vector<lexeme>& lexemes, Context& context)
{
	size_t contentSize = content.size();
	for (size_t pos = 0; pos <= contentSize; pos++) {
		char c = content[pos];
		if (c == '/') {
			if (content[pos + 1] == '/') seekInlineComment(content, pos, lexemes, context);
			else if (content[pos + 1] == '*') seekBlockComment(content, pos, lexemes, context);
			else lexemes.push_back({ Operator, string(1, c), pos });
		}
		if (find(context.stringMarks.begin(), context.stringMarks.end(), string(1, c)) != context.stringMarks.end()) {
			seekString(content, pos, lexemes, context);
		}
		if (find(context.separators.begin(), context.separators.end(), string(1, c)) != context.separators.end()) {
			lexeme l{ Separator, string(1, c), pos };
			lexemes.push_back(l);
		}
		string op = seekOperator(content, pos, lexemes, context);
		if (op != "") {
			lexeme l{ Operator, op, pos };
			lexemes.push_back(l);
			pos += op.size() - 1;
		}
		if (isdigit(c)) {
			seekNumber(content, pos, lexemes, context);
		}
		if (c == '#') {
			seekPreprocessor(content, pos, lexemes, context);
		}
		if (c == '_' || isalpha(c)) {
			seekIdentifierOrKey(content, pos, lexemes, context);
		}
		if (c == '.' && !isdigit(content[pos - 1])) {
			lexeme l{ Operator, string(1, c), pos };
			lexemes.push_back(l);
		}
	}
}

void seekPreprocessor(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context) {
	size_t start = pos;
	string word = seekAnyWord(content, pos);
	if (std::find(context.preprocessors.begin(), context.preprocessors.end(), word) != context.preprocessors.end()) {
		lexeme l{ Preproccessor, word, start };
		lexemes.push_back(l);
		pos += word.size() - 1;
	}
}

void seekInlineComment(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context) {
	string line = "";
	for (size_t p = pos; content[p] != '\0'; p++) {
		if (content[p] == '\n') {
			lexeme l{ Comment, line, pos };
			lexemes.push_back(l);
			pos = p;
			break;
		}
		line += content[p];
	}
	
}

void seekBlockComment(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context) {
	string block = "";
	for (size_t p = pos; content[p] != '\0'; p++) {
		if (content[p] == '*' && content[p + 1] == '/') {
			block += "*/";
			lexeme l{ Comment, block, pos };
			lexemes.push_back(l);
			pos = p + 2;
			break;
		}
		block += content[p];
	}
}

void seekString(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context) {
	string str = "";
	char mark = content[pos];
	str += mark;
	for (size_t p = pos + 1; content[p] != '\0'; p++) {
		str += content[p];
		if (content[p] == mark) {
			lexeme l{ String, str, pos };
			lexemes.push_back(l);
			pos = p;
			break;
		}
	}
}

string seekOperator(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context) {
	for (const auto& op : context.operators) {
		if (content.compare(pos, op.size(), op) == 0) {
			return op;
		}
	}
	return "";
}

void seekNumber(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context) {
	string num = "";
	while (isdigit(content[pos]) || content[pos] == '.') {
		if (content[pos] == '.' && !isdigit(content[pos+1])) {
			lexeme l{ Number, num, pos - num.size() };
			lexeme dot{ Operator, string(1, '.'), pos };
			lexemes.push_back(l);
			lexemes.push_back(dot);
			return;
		}
		num += content[pos];
		pos += 1;
	}
	pos--;
	lexeme l{ Number, num, pos - num.size() };
	lexemes.push_back(l);
}

void seekIdentifierOrKey(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context)
{
	string word = "";
	while (content[pos] == '_' || isalpha(content[pos]) || isdigit(content[pos])) {
		word += content[pos];
		pos += 1;
	}
	if (find(context.keywords.begin(), context.keywords.end(), word) != context.keywords.end()) {
		lexeme l{ Keyword, word, pos - word.size() };
		lexemes.push_back(l);
	}
	else {
		lexeme l{ Identifier, word, pos - word.size() };
		lexemes.push_back(l);
	}
	pos--;
}



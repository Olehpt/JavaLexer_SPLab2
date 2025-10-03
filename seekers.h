#pragma once
#include <string>
#include <vector>

#include "lexeme.h"

string seekAnyWord(string& content, size_t pos);

void seekLexemes(string& content, vector<lexeme>& lexemes, Context& context);

void seekPreprocessor(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context);
void seekInlineComment(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context);
void seekBlockComment(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context);
void seekString(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context);
string seekOperator(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context);
void seekNumber(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context);
void seekIdentifierOrKey(string& content, size_t& pos, vector<lexeme>& lexemes, Context& context);
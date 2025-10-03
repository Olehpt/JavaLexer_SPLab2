#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>

#include "seekers.h"
#include "lexeme.h"

using namespace std;

int main()
{
	vector<string> preprocessors = {};
	vector<string> commentMarks = { "/", "*" };
	vector<string> stringMarks = { "\"", "'", };
	vector<string> separators = { "(", ")", "{", "}", ";", ",", "[", "]"};
	vector<string> operators = { "+", "-", "*", "=", "==", "!=", "<", ">", "<=", ">=", "&&", "||", "!", "++", "--", "+=", ">>", "<<", ":", "|", "^", "~", "&", "?"}; //виключені /, .
	vector<string> keywords = { "class", "interface", "extends", "implements", "package", "import", "throws", "null", "true", "false", "int", "float", "boolean", "long", "double", "if", "while", "string", "else", "public",
	"private", "protected", "static", "void", "new", "return", "this", "super", "switch", "case", "default", "break", "continue", "for", "do", "try", "catch", "finally", "throw"
	};
	Context context(preprocessors, commentMarks, stringMarks, separators, operators, keywords);
	//
	sort(operators.begin(), operators.end(), [](string a, string b) {return a.size() > b.size(); });
	//
	vector<lexeme> lexemes = {};
	while (true) {
		string filepath;
		cout << "Enter filepath: ";
		cin >> filepath;
		ifstream file(filepath);
		if (!file) {
			cout << "no file" << endl;
		}
		else {
			ostringstream os;
			os << file.rdbuf();
			string content = os.str();
			//
			seekLexemes(content, lexemes, context);
			//
			for (lexeme l : lexemes) {
				cout << l << endl;
			}
		}
	}
}

#include "lexeme.h"

string lexemetostring(lexemeType t) {
	switch (t) {
	case Identifier:    return "Identifier";
	case Keyword:       return "Keyword";
	case Number:        return "Number";
	case String:        return "String";
	case Operator:      return "Operator";
	case Separator:     return "Separator";
	case Comment:       return "Comment";
	case Preproccessor: return "Preproccessor";
	default:       return "Unknown";
	}
}

ostream& operator<<(ostream& os, const lexeme& l) {
	os << "[" << lexemetostring(l.type) << " " << l.value << " " << l.pos << "]";
	return os;
}
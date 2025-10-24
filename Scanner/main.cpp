#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

// Define token types
enum TokenType {
    KEYWORD, IDENTIFIER, NUMBER, OPERATOR, SPECIAL_CHARACTER, UNKNOWN
};

struct Token {
    TokenType type;
    char value[50];
};

// Predefined keywords
const char* keywords[] = {
    "int", "float", "if", "else", "while", "for", "return",
    "void", "char", "double", "bool", "true", "false", "class", "struct"
};
const int keywordCount = 15;

// Function to check if a word is a keyword
bool isKeyword(const char* word) {
    for (int i = 0; i < keywordCount; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return true;
    }
    return false;
}

// Function to classify a single token
Token classifyToken(const char* token) {
    Token result;
    strcpy(result.value, token);

    if (isKeyword(token)) {
        result.type = KEYWORD;
    }
    else if (isalpha(token[0]) || token[0] == '_') {
        result.type = IDENTIFIER;
    }
    else if (isdigit(token[0])) {
        result.type = NUMBER;
    }
    else if (strchr("+-*/=<>!", token[0])) {
        result.type = OPERATOR;
    }
    else if (strchr("{}()[],;", token[0])) {
        result.type = SPECIAL_CHARACTER;
    }
    else {
        result.type = UNKNOWN;
    }
    return result;
}

int main() {
    char code[] = "int main() { float x = 3.14; if (x > 0) return x; }";
    Token tokens[100]; // storage for tokens
    int tokenCount = 0;

    char temp[50];
    int tempIndex = 0;

    for (int i = 0; code[i] != '\0'; i++) {
        char ch = code[i];

        if (isalnum(ch) || ch == '_') {
            temp[tempIndex++] = ch;
        }
        else {
            if (tempIndex > 0) {
                temp[tempIndex] = '\0';
                tokens[tokenCount++] = classifyToken(temp);
                tempIndex = 0;
            }

            if (isspace(ch))
                continue;

            char op[2];
            op[0] = ch;
            op[1] = '\0';
            tokens[tokenCount++] = classifyToken(op);
        }
    }

    if (tempIndex > 0) {
        temp[tempIndex] = '\0';
        tokens[tokenCount++] = classifyToken(temp);
    }

    // Output tokens
    for (int i = 0; i < tokenCount; i++) {
        cout << ((tokens[i].type == KEYWORD) ? "KEYWORD: " :
                (tokens[i].type == IDENTIFIER) ? "IDENTIFIER: " :
                (tokens[i].type == NUMBER) ? "NUMBER: " :
                (tokens[i].type == OPERATOR) ? "OPERATOR: " :
                (tokens[i].type == SPECIAL_CHARACTER) ? "SPECIAL CHARACTER: " :
                "UNKNOWN: ");

        cout << tokens[i].value << endl;
    }

    return 0;
}

#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;


enum TokenType {
    KEYWORD, IDENTIFIER, NUMBER, OPERATOR, SPECIAL_CHARACTER, COMMENT, UNKNOWN
};

struct Token {
    TokenType type;
    char value[200];
};

const char* keywords[] = {
    "int", "float", "if", "else", "while", "for", "return",
    "void", "char", "double", "bool", "true", "false", "class", "struct"
};
const int keywordCount = 15;

bool isKeyword(const char* word) {
    for (int i = 0; i < keywordCount; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return true;
    }
    return false;
}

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

    char code[] = "int main() { \n int x,y; \n // This is a single-line comment \n if (x == 42) { \n /* This is \n a block \n comment */ \n x = x-3; \n } else { \n y = 3.1; // Another comment \n } \n return 0; \n }";

    Token tokens[100];
    int tokenCount = 0;

    char temp[50];
    int tempIndex = 0;

    for (int i = 0; code[i] != '\0'; i++) {
        char ch = code[i];



        if (ch == '/' && code[i + 1] == '/') {
            if (tempIndex > 0) {
                temp[tempIndex] = '\0';
                tokens[tokenCount++] = classifyToken(temp);
                tempIndex = 0;
            }


            int commIdx = 0;
            char commentBuf[200];
            
            while (code[i] != '\n' && code[i] != '\0') {
                commentBuf[commIdx++] = code[i++];
            }
            commentBuf[commIdx] = '\0';
            
            Token t;
            t.type = COMMENT;
            strcpy(t.value, commentBuf);
            tokens[tokenCount++] = t;
            
            continue; 
        }

        if (ch == '/' && code[i + 1] == '*') {
            if (tempIndex > 0) {
                temp[tempIndex] = '\0';
                tokens[tokenCount++] = classifyToken(temp);
                tempIndex = 0;
            }

            int commIdx = 0;
            char commentBuf[200];
            
            commentBuf[commIdx++] = code[i++]; 
            commentBuf[commIdx++] = code[i++];

            while (code[i] != '\0') {
                commentBuf[commIdx++] = code[i];
                if (code[i] == '*' && code[i + 1] == '/') {
                    commentBuf[commIdx++] = code[i + 1];
                    i += 2;
                    break;
                }
                i++;
            }
            commentBuf[commIdx] = '\0';

            Token t;
            t.type = COMMENT;
            strcpy(t.value, commentBuf);
            tokens[tokenCount++] = t;
            
            continue;
        }




        if (isalnum(ch) || ch == '_' || ch == '.') {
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

            if (ch == '=' && code[i+1] == '=') {
                tokens[tokenCount++] = classifyToken("==");
                i++; 
                continue;
            }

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

    cout << "--- Token List ---" << endl;
    for (int i = 0; i < tokenCount; i++) {
        cout << ((tokens[i].type == KEYWORD) ? "KEYWORD: " :
                 (tokens[i].type == IDENTIFIER) ? "IDENTIFIER: " :
                 (tokens[i].type == NUMBER) ? "NUMBER: " :
                 (tokens[i].type == OPERATOR) ? "OPERATOR: " :
                 (tokens[i].type == SPECIAL_CHARACTER) ? "SPECIAL CHARACTER: " :
                 (tokens[i].type == COMMENT) ? "COMMENT: " :
                 "UNKNOWN: ");

        cout << tokens[i].value << endl;
    }

    return 0;
}

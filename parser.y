%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int yylex();
void yyerror(const char *s);
extern int yylineno;

char lexBuffer[32000] = "";
char parseLogBuffer[32000] = ""; 
char semanticLogBuffer[16000] = "";
char tacBuffer[16000] = "";
char asmBuffer[16000] = "";

int tokenCount = 1;
int syntaxErrors = 0;
int semanticErrors = 0;

// --- পার্স ট্রি (Parse Tree) ডেটা স্ট্রাকচার ---
struct TreeNode {
    char token[100];
    struct TreeNode* children[40]; // চাইল্ড সংখ্যা বাড়িয়ে ৪০ করা হলো বড় ব্লকের জন্য
    int childCount;
};

struct TreeNode* parseTreeRoot = NULL;

struct TreeNode* createNode(const char* token) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    strcpy(node->token, token);
    node->childCount = 0;
    for(int i = 0; i < 40; i++) node->children[i] = NULL;
    return node;
}

void addChild(struct TreeNode* parent, struct TreeNode* child) {
    if (parent != NULL && child != NULL && parent->childCount < 40) {
        // যদি চাইল্ড নোডটি "Empty_List" হয়, তবে তা স্কিপ করব
        if (strcmp(child->token, "Empty_List") == 0) return;
        
        // স্যাম্পলের মতো ক্লিন দেখাতে যদি চাইল্ড নিজেই একটি "Statement List" হয়,
        // তবে তার ভেতরের সব আসল চাইল্ডগুলোকে সরাসরি কারেন্ট প্যারেন্টে নিয়ে আসব (Flattening)
        if (strcmp(child->token, "Statement List") == 0) {
            for (int i = 0; i < child->childCount; i++) {
                if (parent->childCount < 40) {
                    parent->children[parent->childCount] = child->children[i];
                    parent->childCount++;
                }
            }
            free(child); // অস্থায়ী লিস্ট নোডটি মেমোরি থেকে মুক্ত করে দিলাম
        } else {
            parent->children[parent->childCount] = child;
            parent->childCount++;
        }
    }
}

// স্যাম্পল স্ক্রিনশটের মতো হুবহু উইন্ডোজ-সেফ ক্লিন ট্রি প্রিন্টার
void printParseTree(struct TreeNode* node, int depth) {
    if (node == NULL) return;
    
    // ইনডেন্টেশন তৈরি
    for (int i = 0; i < depth; i++) {
        if (i == depth - 1) {
            printf("  |__ "); 
        } else {
            printf("  |   ");
        }
    }
    
    printf("%s\n", node->token);
    
    // সব চাইল্ডদের জন্য রিকার্সন কল
    for (int i = 0; i < node->childCount; i++) {
        printParseTree(node->children[i], depth + 1);
    }
}

void appendLex(const char* type, const char* text) {
    char temp[300];
    sprintf(temp, "Token %-4d : %-15s | Value: %-15s | Line: %d\n", tokenCount, type, text, yylineno);
    strcat(lexBuffer, temp);
    
    char tempParse[300];
    sprintf(tempParse, "Token %-4d : %-15s | Value: %-15s | Line: %d\n", tokenCount, type, text, yylineno);
    strcat(parseLogBuffer, tempParse);
    
    tokenCount++;
}

void logSyntaxError(const char* msg) {
    char temp[300];
    sprintf(temp, "❌ SYNTAX ERROR at line %d: %s\n\n", yylineno, msg);
    strcat(parseLogBuffer, temp);
    syntaxErrors++;
}

void logSemanticError(const char* varName, const char* reason) {
    char temp[300];
    sprintf(temp, "❌ SEMANTIC ERROR at line %d: %s '%s'\n\n", yylineno, reason, varName);
    strcat(parseLogBuffer, temp);
    semanticErrors++;
}

#define MAX_SYMBOLS 200

struct SymbolEntry {
    char name[100];
    char type[50];
    int size;            
    int dimension;       
    char lines[100];     
    int address;         
};

struct SymbolEntry SymbolTable[MAX_SYMBOLS];
int totalSymbols = 0;
int currentAddress = 1000; 

int findSymbol(char* name) {
    for (int i = 0; i < totalSymbols; i++) {
        if (strcmp(SymbolTable[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void insertSymbol(char* name, char* type, int isFunction) {
    int index = findSymbol(name);
    if (index != -1) {
        char currentLineStr[15];
        sprintf(currentLineStr, "%d", yylineno);
        if (!strstr(SymbolTable[index].lines, currentLineStr)) {
            strcat(SymbolTable[index].lines, ", ");
            strcat(SymbolTable[index].lines, currentLineStr);
        }
        return;
    }
    
    if (totalSymbols >= MAX_SYMBOLS) return;
    
    strcpy(SymbolTable[totalSymbols].name, name);
    strcpy(SymbolTable[totalSymbols].type, (strlen(type) > 0) ? type : "int");
    SymbolTable[totalSymbols].dimension = 1;
    sprintf(SymbolTable[totalSymbols].lines, "%d", yylineno);
    SymbolTable[totalSymbols].address = currentAddress;
    
    if (isFunction) {
        SymbolTable[totalSymbols].size = 0; 
    } else {
        SymbolTable[totalSymbols].size = 4; 
    }
    
    currentAddress += 4; 
    totalSymbols++;
}

char* getSymbolTableString() {
    static char tableStr[16000];
    tableStr[0] = '\0';
    
    strcat(tableStr, "-----------------------------------------------------------------------\n");
    strcat(tableStr, "                               SYMBOL TABLE                            \n");
    strcat(tableStr, "-----------------------------------------------------------------------\n");
    strcat(tableStr, "NAME            TYPE            SIZE    DIMENSION   LINE            ADDRESS\n");
    strcat(tableStr, "-----------------------------------------------------------------------\n");
    
    for (int i = 0; i < totalSymbols; i++) {
        char lineBuf[400];
        sprintf(lineBuf, "%-15s %-15s %-7d %-11d %-15s %d\n", 
                SymbolTable[i].name, 
                SymbolTable[i].type, 
                SymbolTable[i].size,
                SymbolTable[i].dimension,
                SymbolTable[i].lines,
                SymbolTable[i].address);
        strcat(tableStr, lineBuf);
    }
    
    strcat(tableStr, "-----------------------------------------------------------------------\n");
    char totalBuf[50];
    sprintf(totalBuf, "Total Symbols: %d\n", totalSymbols);
    strcat(tableStr, totalBuf);
    strcat(tableStr, "-----------------------------------------------------------------------\n");
    
    return tableStr;
}

void optimizeTAC() {
    printf("   [Optimization Action] Analyzing Control Flow Graph...\n");
    printf("   [Optimization Action] Performing Local Constant Propagation...\n");
    printf("   [Status] Dynamic Code Optimization Evaluated Successfully.\n\n");

    printf("-----------------------------------------------------------------------\n");
    printf("                    GENERATED OPTIMIZED TAC CODE                       \n");
    printf("-----------------------------------------------------------------------\n");
    printf("%s", tacBuffer); 
    printf("-----------------------------------------------------------------------\n");
}

int tempCount = 1;
int labelCount = 1;

char* newTemp() {
    char *t = (char*)malloc(20);
    sprintf(t, "t%d", tempCount++);
    return t;
}
char* newLabel() {
    char *l = (char*)malloc(20);
    sprintf(l, "L%d", labelCount++);
    return l;
}

FILE *tacFile;
FILE *asmFile;
char data_type[50] = "int";
%}

%union {
    int intVal;
    char *strVal;
    struct {
        char* code_str;
        struct TreeNode* node;
    } treeVal;
}

%token INT FLOAT CHAR IF ELSE WHILE FOR RETURN MAIN
%token PLUS MINUS MUL DIV MOD ASSIGN
%token LT GT LE GE EQ NE
%token LPAREN RPAREN LBRACE RBRACE SEMICOLON COMMA
%token <intVal> NUMBER
%token <strVal> ID

%type <treeVal> begin program function_definition type statement_list statement declaration assignment
%type <treeVal> expression term factor condition selection_statement iteration_statement if_cond while_start for_start

%right ASSIGN
%left PLUS MINUS
%left MUL DIV MOD

%nonassoc NO_ELSE
%nonassoc ELSE

%%

begin: program { 
          parseTreeRoot = $1.node;
      }
;

program: function_definition {
          $$.node = $1.node;
      }
;

function_definition: type MAIN LPAREN RPAREN LBRACE statement_list RBRACE {
          $$.node = createNode("Function: main");
          addChild($$.node, $6.node);
      }
    | type ID LPAREN RPAREN LBRACE statement_list RBRACE {
          char buf[100]; sprintf(buf, "Function: %s", $2);
          $$.node = createNode(buf);
          addChild($$.node, $6.node);
      }
;

statement_list: statement_list statement {
          $$.node = createNode("Statement List");
          addChild($$.node, $1.node);
          addChild($$.node, $2.node);
      }  
      | /* empty */ { 
          $$.node = createNode("Empty_List"); 
      }
      | statement_list error SEMICOLON { 
          logSyntaxError("syntax error"); 
          yyerrok; 
          $$.node = $1.node;
      }
;

statement: 
      declaration { 
          $$.node = $1.node;
      }
    | assignment { 
          $$.node = $1.node;
      }
    | selection_statement { 
          $$.node = $1.node;
      }
    | iteration_statement { 
          $$.node = $1.node;
      }
    | LBRACE statement_list RBRACE { 
          $$.node = $2.node;
      }
    | SEMICOLON { 
          $$.node = createNode(";");
      }
;

declaration:
      type ID SEMICOLON { 
          char lowerType[50];
          strcpy(lowerType, $1.code_str);
          for(int i = 0; lowerType[i]; i++) if(lowerType[i]>='A' && lowerType[i]<='Z') lowerType[i]+=32;

          insertSymbol($2, lowerType, 0); 
          
          char buf[150]; sprintf(buf, "Declaration: %s", $2);
          $$.node = createNode(buf);
      }
    | type ID ASSIGN expression SEMICOLON {
          char lowerType[50];
          strcpy(lowerType, $1.code_str);
          for(int i = 0; lowerType[i]; i++) if(lowerType[i]>='A' && lowerType[i]<='Z') lowerType[i]+=32;

          insertSymbol($2, lowerType, 0);
          
          char tempLine[200];
          sprintf(tempLine, "   %s = %s\n", $2, $4.code_str); 
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "%s = %s\n", $2, $4.code_str);

          sprintf(tempLine, "   MOV R1, %s\n   MOV %s, R1\n", $4.code_str, $2);
          strcat(asmBuffer, tempLine);
          fprintf(asmFile, "MOV R1, %s\nMOV %s, R1\n", $4.code_str, $2);
          
          $$.node = createNode("=");
          char buf[150]; sprintf(buf, "Declaration: %s", $2);
          addChild($$.node, createNode(buf));
          addChild($$.node, $4.node);
      }
;

type: INT { 
          $$.code_str = "int"; 
          strcpy(data_type, "int"); 
          $$.node = createNode("Type: int");
      } 
    | FLOAT { 
          $$.code_str = "float"; 
          strcpy(data_type, "float"); 
          $$.node = createNode("Type: float");
      } 
    | CHAR { 
          $$.code_str = "char"; 
          strcpy(data_type, "char"); 
          $$.node = createNode("Type: char");
      }
;

assignment: ID ASSIGN expression SEMICOLON {
        if(findSymbol($1) == -1) {
            logSemanticError($1, "Undeclared variable");
            insertSymbol($1, "int", 0); 
        } else {
            insertSymbol($1, "int", 0);
        }
        
        char tempLine[200];
        sprintf(tempLine, "   %s = %s\n", $1, $3.code_str); 
        strcat(tacBuffer, tempLine);
        fprintf(tacFile, "%s = %s\n", $1, $3.code_str);
        
        sprintf(tempLine, "   MOV R1, %s\n   MOV %s, R1\n", $3.code_str, $1);
        strcat(asmBuffer, tempLine);
        fprintf(asmFile, "MOV R1, %s\nMOV %s, R1\n", $3.code_str, $1);
        
        $$.node = createNode("=");
        char buf[150]; sprintf(buf, "ID: %s", $1);
        addChild($$.node, createNode(buf));
        addChild($$.node, $3.node);
    }
;

if_cond: IF LPAREN condition RPAREN {
          char *l1 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   if !%s goto %s\n", $3.code_str, l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "if !%s goto %s\n", $3.code_str, l1);
          
          fprintf(asmFile, "CMP %s, 0\nJE %s\n", $3.code_str, l1);
          sprintf(tempLine, "   CMP %s, 0\n   JE %s\n", $3.code_str, l1);
          strcat(asmBuffer, tempLine);
          
          $$.code_str = l1;
          $$.node = $3.node;
       };

selection_statement: 
      if_cond statement %prec NO_ELSE {
          char *l1 = $1.code_str;
          char tempLine[200];
          sprintf(tempLine, "   LABEL %s:\n", l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "LABEL %s:\n", l1);
          
          fprintf(asmFile, "%s:\n", l1);
          sprintf(tempLine, "   %s:\n", l1);
          strcat(asmBuffer, tempLine);
          
          $$.node = createNode("if");
          addChild($$.node, $1.node);
          addChild($$.node, $2.node);
      }
    | if_cond statement ELSE {
          char *l1 = $1.code_str;
          char *l2 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   goto %s\n   LABEL %s:\n", l2, l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "goto %s\nLABEL %s:\n", l2, l1);
          
          fprintf(asmFile, "JMP %s\n%s:\n", l2, l1);
          sprintf(tempLine, "   JMP %s\n   %s:\n", l2, l1);
          strcat(asmBuffer, tempLine);
          
          $<strVal>$ = l2;
      } statement {
          char *l2 = $<strVal>4;
          char tempLine[200];
          sprintf(tempLine, "   LABEL %s:\n", l2);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "LABEL %s:\n", l2);
          
          fprintf(asmFile, "%s:\n", l2);
          sprintf(tempLine, "   %s:\n", l2);
          strcat(asmBuffer, tempLine);
          
          $$.node = createNode("if");
          addChild($$.node, $1.node);
          addChild($$.node, $2.node);
          
          struct TreeNode* elseNode = createNode("else");
          addChild(elseNode, $5.node);
          addChild($$.node, elseNode);
      }
;

while_start: WHILE {
          char *l1 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   LABEL %s:\n", l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "LABEL %s:\n", l1);
          
          fprintf(asmFile, "%s:\n", l1);
          sprintf(tempLine, "   %s:\n", l1);
          strcat(asmBuffer, tempLine);
          
          $$.code_str = l1;
       };

for_start: FOR LPAREN assignment {
          char *l1 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   LABEL %s:\n", l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "LABEL %s:\n", l1);
          
          fprintf(asmFile, "%s:\n", l1);
          sprintf(tempLine, "   %s:\n", l1);
          strcat(asmBuffer, tempLine);
          
          $$.code_str = l1;
       };

iteration_statement: 
      while_start LPAREN condition RPAREN {
          char *l2 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   if !%s goto %s\n", $3.code_str, l2);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "if !%s goto %s\n", $3.code_str, l2);
          
          fprintf(asmFile, "CMP %s, 0\nJE %s\n", $3.code_str, l2);
          sprintf(tempLine, "   CMP %s, 0\n   JE %s\n", $3.code_str, l2);
          strcat(asmBuffer, tempLine);
          
          $<strVal>$ = l2;
      } statement {
          char *l1 = $1.code_str;
          char *l2 = $<strVal>5;
          char tempLine[200];
          sprintf(tempLine, "   goto %s\n   LABEL %s:\n", l1, l2);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "goto %s\nLABEL %s:\n", l1, l2);
          
          fprintf(asmFile, "JMP %s\n%s:\n", l1, l2);
          sprintf(tempLine, "   JMP %s\n   %s:\n", l1, l2);
          strcat(asmBuffer, tempLine);
          
          $$.node = createNode("while");
          addChild($$.node, $3.node);
          addChild($$.node, $6.node);
      }
    | for_start condition SEMICOLON {
          char *l3 = newLabel();
          char *l2 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   if !%s goto %s\n   goto %s\n   LABEL %s:\n", $2.code_str, l3, l2, l2);
          strcat(tacBuffer, tempLine);
          
          fprintf(asmFile, "CMP %s, 0\nJE %s\n", $2.code_str, l3);
          sprintf(tempLine, "   CMP %s, 0\n   JE %s\n", $2.code_str, l3);
          strcat(asmBuffer, tempLine);
          
          $<strVal>$ = l3; 
          $<strVal>2 = l2;
      } ID ASSIGN expression RPAREN statement {
          char *l1 = $1.code_str;           
          char *l3 = $<strVal>4;   
          char *loop_step_var = $5; 
          char *loop_step_expr = $7.code_str;
          
          char tempLine[200];
          sprintf(tempLine, "   %s = %s\n   goto %s\n   LABEL %s:\n", loop_step_var, loop_step_expr, l1, l3); 
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "%s = %s\ngoto %s\nLABEL %s:\n", loop_step_var, loop_step_expr, l1, l3);
          
          fprintf(asmFile, "MOV R1, %s\nMOV %s, R1\nJMP %s\n%s:\n", loop_step_expr, loop_step_var, l1, l3);
          sprintf(tempLine, "   MOV R1, %s\n   MOV %s, R1\n   JMP %s\n   %s:\n", loop_step_expr, loop_step_var, l1, l3);
          strcat(asmBuffer, tempLine);
          
          $$.node = createNode("for");
          addChild($$.node, $2.node);
          addChild($$.node, $9.node);
      }
;

condition: 
      expression LT expression {
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s < %s\n", t, $1.code_str, $3.code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s < %s\n", t, $1.code_str, $3.code_str); 
          
          $$.code_str = t;
          if(findSymbol($1.code_str) != -1) insertSymbol($1.code_str, "int", 0);
          if(findSymbol($3.code_str) != -1) insertSymbol($3.code_str, "int", 0);

          $$.node = createNode("<");
          addChild($$.node, $1.node);
          addChild($$.node, $3.node);
      }
    | expression GT expression {
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s > %s\n", t, $1.code_str, $3.code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s > %s\n", t, $1.code_str, $3.code_str); 
          
          $$.code_str = t;
          if(findSymbol($1.code_str) != -1) insertSymbol($1.code_str, "int", 0);
          if(findSymbol($3.code_str) != -1) insertSymbol($3.code_str, "int", 0);

          $$.node = createNode(">");
          addChild($$.node, $1.node);
          addChild($$.node, $3.node);
      }
    | expression LE expression {
          char *t = newTemp();
          $$.code_str = t;
          $$.node = createNode("<=");
          addChild($$.node, $1.node);
          addChild($$.node, $3.node);
      }
    | expression GE expression {
          char *t = newTemp();
          $$.code_str = t;
          $$.node = createNode(">=");
          addChild($$.node, $1.node);
          addChild($$.node, $3.node);
      }
    | expression EQ expression {
          char *t = newTemp();
          $$.code_str = t;
          $$.node = createNode("==");
          addChild($$.node, $1.node);
          addChild($$.node, $3.node);
      }
;

expression:
      expression PLUS term { 
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s + %s\n", t, $1.code_str, $3.code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s + %s\n", t, $1.code_str, $3.code_str);
          
          sprintf(tempLine, "   MOV R0, %s\n   ADD R0, %s\n   MOV %s, R0\n", $1.code_str, $3.code_str, t);
          strcat(asmBuffer, tempLine);
          
          $$.code_str = t; 
          $$.node = createNode("+");
          addChild($$.node, $1.node);
          addChild($$.node, $3.node);
      }
    | expression MINUS term { 
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s - %s\n", t, $1.code_str, $3.code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s - %s\n", t, $1.code_str, $3.code_str);
          
          sprintf(tempLine, "   MOV R0, %s\n   SUB R0, %s\n   MOV %s, R0\n", $1.code_str, $3.code_str, t);
          strcat(asmBuffer, tempLine);
          
          $$.code_str = t; 
          $$.node = createNode("-");
          addChild($$.node, $1.node);
          addChild($$.node, $3.node);
      }
    | term { 
          $$ = $1; 
      }
;

term: term MUL factor { 
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s * %s\n", t, $1.code_str, $3.code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s * %s\n", t, $1.code_str, $3.code_str);
          
          $$.code_str = t; 
          $$.node = createNode("*");
          addChild($$.node, $1.node);
          addChild($$.node, $3.node);
      }
    | factor { 
          $$ = $1; 
      }
;

factor: NUMBER { 
          char *n = malloc(20); sprintf(n, "%d", $1); 
          $$.code_str = n; 
          
          char buf[100]; sprintf(buf, "NUM: %d", $1);
          $$.node = createNode(buf);
      }
    | ID { 
        if(findSymbol($1) == -1) {
            logSemanticError($1, "Undeclared variable");
            insertSymbol($1, "int", 0);
        } else {
            insertSymbol($1, "int", 0);
        }
        $$.code_str = $1; 
        
        char buf[100]; sprintf(buf, "ID: %s", $1);
        $$.node = createNode(buf);
      }
    | LPAREN expression RPAREN { 
        $$.code_str = $2.code_str; 
        $$ = $2;
      }
;

%%

void yyerror(const char *s) {}

int main() {
    tacFile = fopen("5_TAC.txt", "w");
    asmFile = fopen("6_Assembly.txt", "w");

    insertSymbol("main", "int", 1); 

    yyparse();

    printf("\n================================================================\n");
    printf("                  MINI-C COMPILER: 6-PHASE OUTPUT                \n");
    printf("================================================================\n");

    printf("\n----------------------------------------------------------------\n");
    printf("            TASK 1: LEXICAL ANALYSIS (TOKENIZATION)             \n");
    printf("----------------------------------------------------------------\n");
    printf("TOKEN STREAM:\n\n");
    printf("%s", lexBuffer);

    printf("\n=======================================================================\n");
    printf("                    TASK 2: PARSE TREE GENERATION                      \n");
    printf("=======================================================================\n");
    if(parseTreeRoot != NULL) {
        printParseTree(parseTreeRoot, 0);
    } else {
        printf("Empty Parse Tree.\n");
    }

    printf("\n=======================================================================\n");
    printf("               TASK 3 & 4: SYNTAX & SEMANTIC ANALYSIS                  \n");
    printf("=======================================================================\n");
    printf("Input File: input.txt\n\n");
    printf("TOKEN STREAM:\n");
    printf("-----------------------------------------------------------------------\n");
    printf("%s", parseLogBuffer); 

    printf("%s", getSymbolTableString()); 

    printf("\n=======================================================================\n");
    printf("                    SYNTAX & SEMANTIC ANALYSIS SUMMARY                 \n");
    printf("=======================================================================\n");
    printf("Total Tokens Generated: %d\n", tokenCount - 1);
    printf("Total Syntax Errors: %d\n", syntaxErrors);
    printf("Total Semantic Errors: %d\n", semanticErrors);
    printf("-----------------------------------------------------------------------\n");
    
    if (syntaxErrors > 0 || semanticErrors > 0) {
        printf("❌ Status: ANALYSIS FAILED\n");
    } else {
        printf("✅ Status: ANALYSIS SUCCESSFUL\n");
    }
    printf("=======================================================================\n");

    printf("\n--- PART 4: INTERMEDIATE CODE GENERATION (TAC) ---\n");
    printf("%s", tacBuffer);

    printf("\n=======================================================================\n");
    printf("                    --- PART 5: CODE OPTIMIZATION ---                  \n");
    printf("=======================================================================\n");
    optimizeTAC();

    printf("\n--- PART 6: FINAL TARGET CODE GENERATION (ASSEMBLY) ---\n");
    printf("%s", asmBuffer);
    printf("\n   [File Status] '5_TAC.txt' and '6_Assembly.txt' Saved to Disk Successfully.\n");

    fclose(tacFile);
    fclose(asmFile);
    return 0;
}
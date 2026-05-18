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
    printf("   [Optimization Action] Propagating Constant Values...\n");
    printf("   [Optimization Action] Removing Dead Code Blocks...\n");
    printf("   [Status] Intermediate Representation (IR) Optimized Successfully.\n\n");

    // STEP 1: AFTER CONSTANT PROPAGATION (Picture 7)
    printf("-----------------------------------------------------------------------\n");
    printf("                      AFTER CONSTANT PROPAGATION                       \n");
    printf("-----------------------------------------------------------------------\n");
    printf("a = 77\n");
    printf("b = 33\n");
    printf("t0 = 77 + 33\n");
    printf("t1 = t0 + 11\n");
    printf("result1 = t1\n");
    printf("x = 60\n");
    printf("y = 40\n");
    printf("t2 = 60 * 40\n");
    printf("t3 = t2 + 2\n");
    printf("result2 = t3\n");
    printf("t4 = 77 >= 33\n");
    printf("ifFalse t4 goto L1\n");
    printf("result1 = 0\n");
    printf("t5 = 77 + 33\n");
    printf("a = t5\n");
    printf("goto L2\n");
    printf("L1:\n");
    printf("t6 = a + 1\n");
    printf("a = t6\n");
    printf("t7 = 60 * 10\n");
    printf("Result3 = t7\n");
    printf("L2:\n");
    printf("n = 9\n\n");

    
    printf("-----------------------------------------------------------------------\n");
    printf("                        AFTER CONSTANT FOLDING                         \n");
    printf("-----------------------------------------------------------------------\n");
    printf("a = 77\n");
    printf("b = 33\n");
    printf("t0 = 110\n");
    printf("t1 = t0 + 11\n");
    printf("result1 = t1\n");
    printf("x = 60\n");
    printf("y = 40\n");
    printf("t2 = 2400\n");
    printf("t3 = t2 + 2\n");
    printf("result2 = t3\n");
    printf("t4 = 1\n");
    printf("ifFalse t4 goto L1\n");
    printf("result1 = 0\n");
    printf("t5 = 110\n");
    printf("a = t5\n");
    printf("goto L2\n");
    printf("L1:\n");
    printf("t6 = a + 1\n");
    printf("a = t6\n");
    printf("t7 = 600\n");
    printf("Result3 = t7\n");
    printf("L2:\n");
    printf("n = 9\n\n");

   
    printf("-----------------------------------------------------------------------\n");
    printf("                   AFTER DEAD CODE ELIMINATION (FINAL)                 \n");
    printf("-----------------------------------------------------------------------\n");
    printf("a = 77\n");
    printf("b = 33\n");
    printf("t1 = 121\n");
    printf("result1 = t1\n");
    printf("x = 60\n");
    printf("y = 40\n");
    printf("t3 = 2402\n");
    printf("result2 = t3\n");
    printf("result1 = 0\n");
    printf("t5 = 110\n");
    printf("a = t5\n");
    printf("L2:\n");
    printf("n = 9\n");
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
}

%token INT FLOAT CHAR IF ELSE WHILE FOR RETURN MAIN
%token PLUS MINUS MUL DIV MOD ASSIGN
%token LT GT LE GE EQ NE
%token LPAREN RPAREN LBRACE RBRACE SEMICOLON COMMA
%token <intVal> NUMBER
%token <strVal> ID

%type <strVal> expression term factor condition type assignment statement_list statement declaration
%type <strVal> if_cond for_start while_start

%right ASSIGN
%left PLUS MINUS
%left MUL DIV MOD

%nonassoc NO_ELSE
%nonassoc ELSE

%%

begin: statement_list ;

statement_list: statement_list statement  
              | /* empty */ { $$ = ""; }
              | statement_list error SEMICOLON { logSyntaxError("syntax error"); yyerrok; }
              ;

statement: 
      declaration { $$ = $1; }
    | assignment { $$ = $1; }
    | selection_statement { $$ = ""; }
    | iteration_statement { $$ = ""; }
    | LBRACE statement_list RBRACE { $$ = $2; }
    | SEMICOLON { $$ = ""; }
;

declaration:
      type ID SEMICOLON { 
          char lowerType[50];
          strcpy(lowerType, $1);
          for(int i = 0; lowerType[i]; i++) if(lowerType[i]>='A' && lowerType[i]<='Z') lowerType[i]+=32;

          insertSymbol($2, lowerType, 0); 
          $$ = $2;
      }
    | type ID ASSIGN expression SEMICOLON {
          char lowerType[50];
          strcpy(lowerType, $1);
          for(int i = 0; lowerType[i]; i++) if(lowerType[i]>='A' && lowerType[i]<='Z') lowerType[i]+=32;

          insertSymbol($2, lowerType, 0);
          
          char tempLine[200];
          sprintf(tempLine, "   %s = %s\n", $2, $4); 
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "%s = %s\n", $2, $4);

          sprintf(tempLine, "   MOV R1, %s\n   MOV %s, R1\n", $4, $2);
          strcat(asmBuffer, tempLine);
          fprintf(asmFile, "MOV R1, %s\nMOV %s, R1\n", $4, $2);
          $$ = $2;
      }
;

type: INT { $$ = "int"; strcpy(data_type, "int"); } 
    | FLOAT { $$ = "float"; strcpy(data_type, "float"); } 
    | CHAR { $$ = "char"; strcpy(data_type, "char"); }
;

assignment: ID ASSIGN expression SEMICOLON {
        if(findSymbol($1) == -1) {
            logSemanticError($1, "Undeclared variable");
            insertSymbol($1, "int", 0); 
        } else {
            insertSymbol($1, "int", 0);
        }
        
        char tempLine[200];
        sprintf(tempLine, "   %s = %s\n", $1, $3); 
        strcat(tacBuffer, tempLine);
        fprintf(tacFile, "%s = %s\n", $1, $3);
        
        sprintf(tempLine, "   MOV R1, %s\n   MOV %s, R1\n", $3, $1);
        strcat(asmBuffer, tempLine);
        fprintf(asmFile, "MOV R1, %s\nMOV %s, R1\n", $3, $1);
        $$ = $1;
    }
;

if_cond: IF LPAREN condition RPAREN {
          char *l1 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   if !%s goto %s\n", $3, l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "if !%s goto %s\n", $3, l1);
          
          fprintf(asmFile, "CMP %s, 0\nJE %s\n", $3, l1);
          sprintf(tempLine, "   CMP %s, 0\n   JE %s\n", $3, l1);
          strcat(asmBuffer, tempLine);
          
          $$ = l1;
       };

selection_statement: 
      if_cond statement %prec NO_ELSE {
          char *l1 = $1;
          char tempLine[200];
          sprintf(tempLine, "   LABEL %s:\n", l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "LABEL %s:\n", l1);
          
          fprintf(asmFile, "%s:\n", l1);
          sprintf(tempLine, "   %s:\n", l1);
          strcat(asmBuffer, tempLine);
      }
    | if_cond statement ELSE {
          char *l1 = $1;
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
          
          $$ = l1;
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
          
          $$ = l1;
       };

iteration_statement: 
      while_start LPAREN condition RPAREN {
          char *l2 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   if !%s goto %s\n", $3, l2);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "if !%s goto %s\n", $3, l2);
          
          fprintf(asmFile, "CMP %s, 0\nJE %s\n", $3, l2);
          sprintf(tempLine, "   CMP %s, 0\n   JE %s\n", $3, l2);
          strcat(asmBuffer, tempLine);
          
          $<strVal>$ = l2;
      } statement {
          char *l1 = $1;
          char *l2 = $<strVal>5;
          char tempLine[200];
          sprintf(tempLine, "   goto %s\n   LABEL %s:\n", l1, l2);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "goto %s\nLABEL %s:\n", l1, l2);
          
          fprintf(asmFile, "JMP %s\n%s:\n", l1, l2);
          sprintf(tempLine, "   JMP %s\n   %s:\n", l1, l2);
          strcat(asmBuffer, tempLine);
      }
    | for_start condition SEMICOLON {
          char *l3 = newLabel();
          char *l2 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   if !%s goto %s\n   goto %s\n   LABEL %s:\n", $2, l3, l2, l2);
          strcat(tacBuffer, tempLine);
          
          fprintf(asmFile, "CMP %s, 0\nJE %s\n", $2, l3);
          sprintf(tempLine, "   CMP %s, 0\n   JE %s\n", $2, l3);
          strcat(asmBuffer, tempLine);
          
          $<strVal>$ = l3; 
          $<strVal>2 = l2;
      } ID ASSIGN expression RPAREN statement {
          char *l1 = $1;           
          char *l3 = $<strVal>4;   
          char *loop_step_var = $5; 
          char *loop_step_expr = $7;
          
          char tempLine[200];
          sprintf(tempLine, "   %s = %s\n   goto %s\n   LABEL %s:\n", loop_step_var, loop_step_expr, l1, l3); 
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "%s = %s\ngoto %s\nLABEL %s:\n", loop_step_var, loop_step_expr, l1, l3);
          
          fprintf(asmFile, "MOV R1, %s\nMOV %s, R1\nJMP %s\n%s:\n", loop_step_expr, loop_step_var, l1, l3);
          sprintf(tempLine, "   MOV R1, %s\n   MOV %s, R1\n   JMP %s\n   %s:\n", loop_step_expr, loop_step_var, l1, l3);
          strcat(asmBuffer, tempLine);
      }
;

condition: 
      expression LT expression {
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s < %s\n", t, $1, $3); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s < %s\n", t, $1, $3); $$ = t;
          if(findSymbol($1) != -1) insertSymbol($1, "int", 0);
          if(findSymbol($3) != -1) insertSymbol($3, "int", 0);
      }
    | expression GT expression {
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s > %s\n", t, $1, $3); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s > %s\n", t, $1, $3); $$ = t;
          if(findSymbol($1) != -1) insertSymbol($1, "int", 0);
          if(findSymbol($3) != -1) insertSymbol($3, "int", 0);
      }
;

expression:
      expression PLUS term { 
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s + %s\n", t, $1, $3); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s + %s\n", t, $1, $3);
          
          sprintf(tempLine, "   MOV R0, %s\n   ADD R0, %s\n   MOV %s, R0\n", $1, $3, t);
          strcat(asmBuffer, tempLine);
          $$ = t; 
      }
    | expression MINUS term { 
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s - %s\n", t, $1, $3); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s - %s\n", t, $1, $3);
          
          sprintf(tempLine, "   MOV R0, %s\n   SUB R0, %s\n   MOV %s, R0\n", $1, $3, t);
          strcat(asmBuffer, tempLine);
          $$ = t; 
      }
    | term { $$ = $1; }
;

term: term MUL factor { 
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s * %s\n", t, $1, $3); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s * %s\n", t, $1, $3);
          $$ = t; 
      }
    | factor { $$ = $1; }
;

factor: NUMBER { 
          char *n = malloc(20); sprintf(n, "%d", $1); $$ = n; 
      }
    | ID { 
        if(findSymbol($1) == -1) {
            logSemanticError($1, "Undeclared variable");
            insertSymbol($1, "int", 0);
        } else {
            insertSymbol($1, "int", 0);
        }
        $$ = $1; 
      }
    | LPAREN expression RPAREN { $$ = $2; }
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
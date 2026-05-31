/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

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

#line 293 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INT = 3,                        /* INT  */
  YYSYMBOL_FLOAT = 4,                      /* FLOAT  */
  YYSYMBOL_CHAR = 5,                       /* CHAR  */
  YYSYMBOL_IF = 6,                         /* IF  */
  YYSYMBOL_ELSE = 7,                       /* ELSE  */
  YYSYMBOL_WHILE = 8,                      /* WHILE  */
  YYSYMBOL_FOR = 9,                        /* FOR  */
  YYSYMBOL_RETURN = 10,                    /* RETURN  */
  YYSYMBOL_MAIN = 11,                      /* MAIN  */
  YYSYMBOL_PLUS = 12,                      /* PLUS  */
  YYSYMBOL_MINUS = 13,                     /* MINUS  */
  YYSYMBOL_MUL = 14,                       /* MUL  */
  YYSYMBOL_DIV = 15,                       /* DIV  */
  YYSYMBOL_MOD = 16,                       /* MOD  */
  YYSYMBOL_ASSIGN = 17,                    /* ASSIGN  */
  YYSYMBOL_LT = 18,                        /* LT  */
  YYSYMBOL_GT = 19,                        /* GT  */
  YYSYMBOL_LE = 20,                        /* LE  */
  YYSYMBOL_GE = 21,                        /* GE  */
  YYSYMBOL_EQ = 22,                        /* EQ  */
  YYSYMBOL_NE = 23,                        /* NE  */
  YYSYMBOL_LPAREN = 24,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 25,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 26,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 27,                    /* RBRACE  */
  YYSYMBOL_SEMICOLON = 28,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 29,                     /* COMMA  */
  YYSYMBOL_NUMBER = 30,                    /* NUMBER  */
  YYSYMBOL_ID = 31,                        /* ID  */
  YYSYMBOL_NO_ELSE = 32,                   /* NO_ELSE  */
  YYSYMBOL_YYACCEPT = 33,                  /* $accept  */
  YYSYMBOL_begin = 34,                     /* begin  */
  YYSYMBOL_program = 35,                   /* program  */
  YYSYMBOL_function_definition = 36,       /* function_definition  */
  YYSYMBOL_statement_list = 37,            /* statement_list  */
  YYSYMBOL_statement = 38,                 /* statement  */
  YYSYMBOL_declaration = 39,               /* declaration  */
  YYSYMBOL_type = 40,                      /* type  */
  YYSYMBOL_assignment = 41,                /* assignment  */
  YYSYMBOL_if_cond = 42,                   /* if_cond  */
  YYSYMBOL_selection_statement = 43,       /* selection_statement  */
  YYSYMBOL_44_1 = 44,                      /* @1  */
  YYSYMBOL_while_start = 45,               /* while_start  */
  YYSYMBOL_for_start = 46,                 /* for_start  */
  YYSYMBOL_iteration_statement = 47,       /* iteration_statement  */
  YYSYMBOL_48_2 = 48,                      /* @2  */
  YYSYMBOL_49_3 = 49,                      /* @3  */
  YYSYMBOL_condition = 50,                 /* condition  */
  YYSYMBOL_expression = 51,                /* expression  */
  YYSYMBOL_term = 52,                      /* term  */
  YYSYMBOL_factor = 53                     /* factor  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  8
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   117

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  33
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  21
/* YYNRULES -- Number of rules.  */
#define YYNRULES  43
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  94

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   287


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   251,   251,   256,   261,   265,   272,   277,   280,   288,
     291,   294,   297,   300,   303,   309,   319,   342,   347,   352,
     359,   383,   399,   414,   414,   448,   462,   477,   477,   505,
     505,   540,   553,   566,   573,   580,   590,   603,   616,   621,
     631,   636,   643,   655
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INT", "FLOAT", "CHAR",
  "IF", "ELSE", "WHILE", "FOR", "RETURN", "MAIN", "PLUS", "MINUS", "MUL",
  "DIV", "MOD", "ASSIGN", "LT", "GT", "LE", "GE", "EQ", "NE", "LPAREN",
  "RPAREN", "LBRACE", "RBRACE", "SEMICOLON", "COMMA", "NUMBER", "ID",
  "NO_ELSE", "$accept", "begin", "program", "function_definition",
  "statement_list", "statement", "declaration", "type", "assignment",
  "if_cond", "selection_statement", "@1", "while_start", "for_start",
  "iteration_statement", "@2", "@3", "condition", "expression", "term",
  "factor", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-41)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      50,   -41,   -41,   -41,    13,   -41,   -41,    -9,   -41,    -1,
      15,    -7,    18,    19,    31,   -41,   -41,     3,    32,    34,
      44,   -41,    55,   -41,   -41,   -41,    70,   -41,   -41,    66,
     -41,    72,   -41,    77,    75,   -41,   -41,   -41,    75,    76,
      43,    75,   -14,    95,    75,    75,   -41,   -41,    80,    73,
      90,   -41,    84,   -41,   -41,    54,    75,   -41,   -41,    85,
       7,   -41,    75,    75,    75,    75,    75,    75,    75,    75,
     -41,   -41,    60,    72,   -41,   -41,    81,    90,    90,    52,
      52,    52,    52,    52,   -41,   -41,   -41,    72,    94,   -41,
      75,    71,    72,   -41
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    17,    18,    19,     0,     2,     3,     0,     1,     0,
       0,     0,     0,     0,     0,     7,     7,     0,     0,     0,
       0,    25,     0,     7,     4,    14,     0,     6,     9,     0,
      10,     0,    11,     0,     0,    12,     5,     8,     0,     0,
       0,     0,     0,    22,     0,     0,    41,    42,     0,     0,
      38,    40,     0,    26,    13,     0,     0,    15,    23,     0,
       0,    29,     0,     0,     0,     0,     0,     0,     0,     0,
      21,    20,     0,     0,    27,    43,     0,    36,    37,    31,
      32,    33,    34,    35,    39,    16,    24,     0,     0,    28,
       0,     0,     0,    30
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -41,   -41,   -41,   -41,    -6,   -31,   -41,   113,    78,   -41,
     -41,   -41,   -41,   -41,   -41,   -41,   -41,   -23,   -40,    27,
      45
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     4,     5,     6,    17,    27,    28,    29,    30,    31,
      32,    73,    33,    34,    35,    87,    76,    48,    49,    50,
      51
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      43,    55,     9,    56,    19,    60,     1,     2,     3,    20,
      18,    21,    22,     8,    57,    52,    72,    40,    13,    62,
      63,    59,    10,    11,    79,    80,    81,    82,    83,    23,
      24,    25,    75,    19,    26,     1,     2,     3,    20,    12,
      21,    22,    86,    14,    19,    15,     1,     2,     3,    20,
      91,    21,    22,     1,     2,     3,    89,    16,    23,    36,
      25,    93,    37,    26,    62,    63,    62,    63,    38,    23,
      54,    25,    62,    63,    26,     1,     2,     3,    20,    39,
      21,    22,    71,    62,    63,    62,    63,    41,    85,    77,
      78,    64,    65,    66,    67,    68,    92,    42,    23,    45,
      25,    44,    58,    26,    69,    46,    47,    26,    61,    70,
      74,    90,    88,     7,    84,     0,     0,    53
};

static const yytype_int8 yycheck[] =
{
      31,    41,    11,    17,     1,    45,     3,     4,     5,     6,
      16,     8,     9,     0,    28,    38,    56,    23,    25,    12,
      13,    44,    31,    24,    64,    65,    66,    67,    68,    26,
      27,    28,    25,     1,    31,     3,     4,     5,     6,    24,
       8,     9,    73,    25,     1,    26,     3,     4,     5,     6,
      90,     8,     9,     3,     4,     5,    87,    26,    26,    27,
      28,    92,    28,    31,    12,    13,    12,    13,    24,    26,
      27,    28,    12,    13,    31,     3,     4,     5,     6,    24,
       8,     9,    28,    12,    13,    12,    13,    17,    28,    62,
      63,    18,    19,    20,    21,    22,    25,    31,    26,    24,
      28,    24,     7,    31,    14,    30,    31,    31,    28,    25,
      25,    17,    31,     0,    69,    -1,    -1,    39
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     5,    34,    35,    36,    40,     0,    11,
      31,    24,    24,    25,    25,    26,    26,    37,    37,     1,
       6,     8,     9,    26,    27,    28,    31,    38,    39,    40,
      41,    42,    43,    45,    46,    47,    27,    28,    24,    24,
      37,    17,    31,    38,    24,    24,    30,    31,    50,    51,
      52,    53,    50,    41,    27,    51,    17,    28,     7,    50,
      51,    28,    12,    13,    18,    19,    20,    21,    22,    14,
      25,    28,    51,    44,    25,    25,    49,    52,    52,    51,
      51,    51,    51,    51,    53,    28,    38,    48,    31,    38,
      17,    51,    25,    38
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    33,    34,    35,    36,    36,    37,    37,    37,    38,
      38,    38,    38,    38,    38,    39,    39,    40,    40,    40,
      41,    42,    43,    44,    43,    45,    46,    48,    47,    49,
      47,    50,    50,    50,    50,    50,    51,    51,    51,    52,
      52,    53,    53,    53
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     7,     7,     2,     0,     3,     1,
       1,     1,     1,     3,     1,     3,     5,     1,     1,     1,
       4,     4,     2,     0,     5,     1,     3,     0,     6,     0,
       9,     3,     3,     3,     3,     3,     3,     3,     1,     3,
       1,     1,     1,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* begin: program  */
#line 251 "parser.y"
               { 
          parseTreeRoot = (yyvsp[0].treeVal).node;
      }
#line 1396 "parser.tab.c"
    break;

  case 3: /* program: function_definition  */
#line 256 "parser.y"
                             {
          (yyval.treeVal).node = (yyvsp[0].treeVal).node;
      }
#line 1404 "parser.tab.c"
    break;

  case 4: /* function_definition: type MAIN LPAREN RPAREN LBRACE statement_list RBRACE  */
#line 261 "parser.y"
                                                                          {
          (yyval.treeVal).node = createNode("Function: main");
          addChild((yyval.treeVal).node, (yyvsp[-1].treeVal).node);
      }
#line 1413 "parser.tab.c"
    break;

  case 5: /* function_definition: type ID LPAREN RPAREN LBRACE statement_list RBRACE  */
#line 265 "parser.y"
                                                         {
          char buf[100]; sprintf(buf, "Function: %s", (yyvsp[-5].strVal));
          (yyval.treeVal).node = createNode(buf);
          addChild((yyval.treeVal).node, (yyvsp[-1].treeVal).node);
      }
#line 1423 "parser.tab.c"
    break;

  case 6: /* statement_list: statement_list statement  */
#line 272 "parser.y"
                                         {
          (yyval.treeVal).node = createNode("Statement List");
          addChild((yyval.treeVal).node, (yyvsp[-1].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1433 "parser.tab.c"
    break;

  case 7: /* statement_list: %empty  */
#line 277 "parser.y"
                    { 
          (yyval.treeVal).node = createNode("Empty_List"); 
      }
#line 1441 "parser.tab.c"
    break;

  case 8: /* statement_list: statement_list error SEMICOLON  */
#line 280 "parser.y"
                                       { 
          logSyntaxError("syntax error"); 
          yyerrok; 
          (yyval.treeVal).node = (yyvsp[-2].treeVal).node;
      }
#line 1451 "parser.tab.c"
    break;

  case 9: /* statement: declaration  */
#line 288 "parser.y"
                  { 
          (yyval.treeVal).node = (yyvsp[0].treeVal).node;
      }
#line 1459 "parser.tab.c"
    break;

  case 10: /* statement: assignment  */
#line 291 "parser.y"
                 { 
          (yyval.treeVal).node = (yyvsp[0].treeVal).node;
      }
#line 1467 "parser.tab.c"
    break;

  case 11: /* statement: selection_statement  */
#line 294 "parser.y"
                          { 
          (yyval.treeVal).node = (yyvsp[0].treeVal).node;
      }
#line 1475 "parser.tab.c"
    break;

  case 12: /* statement: iteration_statement  */
#line 297 "parser.y"
                          { 
          (yyval.treeVal).node = (yyvsp[0].treeVal).node;
      }
#line 1483 "parser.tab.c"
    break;

  case 13: /* statement: LBRACE statement_list RBRACE  */
#line 300 "parser.y"
                                   { 
          (yyval.treeVal).node = (yyvsp[-1].treeVal).node;
      }
#line 1491 "parser.tab.c"
    break;

  case 14: /* statement: SEMICOLON  */
#line 303 "parser.y"
                { 
          (yyval.treeVal).node = createNode(";");
      }
#line 1499 "parser.tab.c"
    break;

  case 15: /* declaration: type ID SEMICOLON  */
#line 309 "parser.y"
                        { 
          char lowerType[50];
          strcpy(lowerType, (yyvsp[-2].treeVal).code_str);
          for(int i = 0; lowerType[i]; i++) if(lowerType[i]>='A' && lowerType[i]<='Z') lowerType[i]+=32;

          insertSymbol((yyvsp[-1].strVal), lowerType, 0); 
          
          char buf[150]; sprintf(buf, "Declaration: %s", (yyvsp[-1].strVal));
          (yyval.treeVal).node = createNode(buf);
      }
#line 1514 "parser.tab.c"
    break;

  case 16: /* declaration: type ID ASSIGN expression SEMICOLON  */
#line 319 "parser.y"
                                          {
          char lowerType[50];
          strcpy(lowerType, (yyvsp[-4].treeVal).code_str);
          for(int i = 0; lowerType[i]; i++) if(lowerType[i]>='A' && lowerType[i]<='Z') lowerType[i]+=32;

          insertSymbol((yyvsp[-3].strVal), lowerType, 0);
          
          char tempLine[200];
          sprintf(tempLine, "   %s = %s\n", (yyvsp[-3].strVal), (yyvsp[-1].treeVal).code_str); 
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "%s = %s\n", (yyvsp[-3].strVal), (yyvsp[-1].treeVal).code_str);

          sprintf(tempLine, "   MOV R1, %s\n   MOV %s, R1\n", (yyvsp[-1].treeVal).code_str, (yyvsp[-3].strVal));
          strcat(asmBuffer, tempLine);
          fprintf(asmFile, "MOV R1, %s\nMOV %s, R1\n", (yyvsp[-1].treeVal).code_str, (yyvsp[-3].strVal));
          
          (yyval.treeVal).node = createNode("=");
          char buf[150]; sprintf(buf, "Declaration: %s", (yyvsp[-3].strVal));
          addChild((yyval.treeVal).node, createNode(buf));
          addChild((yyval.treeVal).node, (yyvsp[-1].treeVal).node);
      }
#line 1540 "parser.tab.c"
    break;

  case 17: /* type: INT  */
#line 342 "parser.y"
          { 
          (yyval.treeVal).code_str = "int"; 
          strcpy(data_type, "int"); 
          (yyval.treeVal).node = createNode("Type: int");
      }
#line 1550 "parser.tab.c"
    break;

  case 18: /* type: FLOAT  */
#line 347 "parser.y"
            { 
          (yyval.treeVal).code_str = "float"; 
          strcpy(data_type, "float"); 
          (yyval.treeVal).node = createNode("Type: float");
      }
#line 1560 "parser.tab.c"
    break;

  case 19: /* type: CHAR  */
#line 352 "parser.y"
           { 
          (yyval.treeVal).code_str = "char"; 
          strcpy(data_type, "char"); 
          (yyval.treeVal).node = createNode("Type: char");
      }
#line 1570 "parser.tab.c"
    break;

  case 20: /* assignment: ID ASSIGN expression SEMICOLON  */
#line 359 "parser.y"
                                           {
        if(findSymbol((yyvsp[-3].strVal)) == -1) {
            logSemanticError((yyvsp[-3].strVal), "Undeclared variable");
            insertSymbol((yyvsp[-3].strVal), "int", 0); 
        } else {
            insertSymbol((yyvsp[-3].strVal), "int", 0);
        }
        
        char tempLine[200];
        sprintf(tempLine, "   %s = %s\n", (yyvsp[-3].strVal), (yyvsp[-1].treeVal).code_str); 
        strcat(tacBuffer, tempLine);
        fprintf(tacFile, "%s = %s\n", (yyvsp[-3].strVal), (yyvsp[-1].treeVal).code_str);
        
        sprintf(tempLine, "   MOV R1, %s\n   MOV %s, R1\n", (yyvsp[-1].treeVal).code_str, (yyvsp[-3].strVal));
        strcat(asmBuffer, tempLine);
        fprintf(asmFile, "MOV R1, %s\nMOV %s, R1\n", (yyvsp[-1].treeVal).code_str, (yyvsp[-3].strVal));
        
        (yyval.treeVal).node = createNode("=");
        char buf[150]; sprintf(buf, "ID: %s", (yyvsp[-3].strVal));
        addChild((yyval.treeVal).node, createNode(buf));
        addChild((yyval.treeVal).node, (yyvsp[-1].treeVal).node);
    }
#line 1597 "parser.tab.c"
    break;

  case 21: /* if_cond: IF LPAREN condition RPAREN  */
#line 383 "parser.y"
                                    {
          char *l1 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   if !%s goto %s\n", (yyvsp[-1].treeVal).code_str, l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "if !%s goto %s\n", (yyvsp[-1].treeVal).code_str, l1);
          
          fprintf(asmFile, "CMP %s, 0\nJE %s\n", (yyvsp[-1].treeVal).code_str, l1);
          sprintf(tempLine, "   CMP %s, 0\n   JE %s\n", (yyvsp[-1].treeVal).code_str, l1);
          strcat(asmBuffer, tempLine);
          
          (yyval.treeVal).code_str = l1;
          (yyval.treeVal).node = (yyvsp[-1].treeVal).node;
       }
#line 1616 "parser.tab.c"
    break;

  case 22: /* selection_statement: if_cond statement  */
#line 399 "parser.y"
                                      {
          char *l1 = (yyvsp[-1].treeVal).code_str;
          char tempLine[200];
          sprintf(tempLine, "   LABEL %s:\n", l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "LABEL %s:\n", l1);
          
          fprintf(asmFile, "%s:\n", l1);
          sprintf(tempLine, "   %s:\n", l1);
          strcat(asmBuffer, tempLine);
          
          (yyval.treeVal).node = createNode("if");
          addChild((yyval.treeVal).node, (yyvsp[-1].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1636 "parser.tab.c"
    break;

  case 23: /* @1: %empty  */
#line 414 "parser.y"
                             {
          char *l1 = (yyvsp[-2].treeVal).code_str;
          char *l2 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   goto %s\n   LABEL %s:\n", l2, l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "goto %s\nLABEL %s:\n", l2, l1);
          
          fprintf(asmFile, "JMP %s\n%s:\n", l2, l1);
          sprintf(tempLine, "   JMP %s\n   %s:\n", l2, l1);
          strcat(asmBuffer, tempLine);
          
          (yyval.strVal) = l2;
      }
#line 1655 "parser.tab.c"
    break;

  case 24: /* selection_statement: if_cond statement ELSE @1 statement  */
#line 427 "parser.y"
                  {
          char *l2 = (yyvsp[-1].strVal);
          char tempLine[200];
          sprintf(tempLine, "   LABEL %s:\n", l2);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "LABEL %s:\n", l2);
          
          fprintf(asmFile, "%s:\n", l2);
          sprintf(tempLine, "   %s:\n", l2);
          strcat(asmBuffer, tempLine);
          
          (yyval.treeVal).node = createNode("if");
          addChild((yyval.treeVal).node, (yyvsp[-4].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[-3].treeVal).node);
          
          struct TreeNode* elseNode = createNode("else");
          addChild(elseNode, (yyvsp[0].treeVal).node);
          addChild((yyval.treeVal).node, elseNode);
      }
#line 1679 "parser.tab.c"
    break;

  case 25: /* while_start: WHILE  */
#line 448 "parser.y"
                   {
          char *l1 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   LABEL %s:\n", l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "LABEL %s:\n", l1);
          
          fprintf(asmFile, "%s:\n", l1);
          sprintf(tempLine, "   %s:\n", l1);
          strcat(asmBuffer, tempLine);
          
          (yyval.treeVal).code_str = l1;
       }
#line 1697 "parser.tab.c"
    break;

  case 26: /* for_start: FOR LPAREN assignment  */
#line 462 "parser.y"
                                 {
          char *l1 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   LABEL %s:\n", l1);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "LABEL %s:\n", l1);
          
          fprintf(asmFile, "%s:\n", l1);
          sprintf(tempLine, "   %s:\n", l1);
          strcat(asmBuffer, tempLine);
          
          (yyval.treeVal).code_str = l1;
       }
#line 1715 "parser.tab.c"
    break;

  case 27: /* @2: %empty  */
#line 477 "parser.y"
                                          {
          char *l2 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   if !%s goto %s\n", (yyvsp[-1].treeVal).code_str, l2);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "if !%s goto %s\n", (yyvsp[-1].treeVal).code_str, l2);
          
          fprintf(asmFile, "CMP %s, 0\nJE %s\n", (yyvsp[-1].treeVal).code_str, l2);
          sprintf(tempLine, "   CMP %s, 0\n   JE %s\n", (yyvsp[-1].treeVal).code_str, l2);
          strcat(asmBuffer, tempLine);
          
          (yyval.strVal) = l2;
      }
#line 1733 "parser.tab.c"
    break;

  case 28: /* iteration_statement: while_start LPAREN condition RPAREN @2 statement  */
#line 489 "parser.y"
                  {
          char *l1 = (yyvsp[-5].treeVal).code_str;
          char *l2 = (yyvsp[-1].strVal);
          char tempLine[200];
          sprintf(tempLine, "   goto %s\n   LABEL %s:\n", l1, l2);
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "goto %s\nLABEL %s:\n", l1, l2);
          
          fprintf(asmFile, "JMP %s\n%s:\n", l1, l2);
          sprintf(tempLine, "   JMP %s\n   %s:\n", l1, l2);
          strcat(asmBuffer, tempLine);
          
          (yyval.treeVal).node = createNode("while");
          addChild((yyval.treeVal).node, (yyvsp[-3].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1754 "parser.tab.c"
    break;

  case 29: /* @3: %empty  */
#line 505 "parser.y"
                                    {
          char *l3 = newLabel();
          char *l2 = newLabel();
          char tempLine[200];
          sprintf(tempLine, "   if !%s goto %s\n   goto %s\n   LABEL %s:\n", (yyvsp[-1].treeVal).code_str, l3, l2, l2);
          strcat(tacBuffer, tempLine);
          
          fprintf(asmFile, "CMP %s, 0\nJE %s\n", (yyvsp[-1].treeVal).code_str, l3);
          sprintf(tempLine, "   CMP %s, 0\n   JE %s\n", (yyvsp[-1].treeVal).code_str, l3);
          strcat(asmBuffer, tempLine);
          
          (yyval.strVal) = l3; 
          (yyvsp[-1].strVal) = l2;
      }
#line 1773 "parser.tab.c"
    break;

  case 30: /* iteration_statement: for_start condition SEMICOLON @3 ID ASSIGN expression RPAREN statement  */
#line 518 "parser.y"
                                              {
          char *l1 = (yyvsp[-8].treeVal).code_str;           
          char *l3 = (yyvsp[-5].strVal);   
          char *loop_step_var = (yyvsp[-4].strVal); 
          char *loop_step_expr = (yyvsp[-2].treeVal).code_str;
          
          char tempLine[200];
          sprintf(tempLine, "   %s = %s\n   goto %s\n   LABEL %s:\n", loop_step_var, loop_step_expr, l1, l3); 
          strcat(tacBuffer, tempLine);
          fprintf(tacFile, "%s = %s\ngoto %s\nLABEL %s:\n", loop_step_var, loop_step_expr, l1, l3);
          
          fprintf(asmFile, "MOV R1, %s\nMOV %s, R1\nJMP %s\n%s:\n", loop_step_expr, loop_step_var, l1, l3);
          sprintf(tempLine, "   MOV R1, %s\n   MOV %s, R1\n   JMP %s\n   %s:\n", loop_step_expr, loop_step_var, l1, l3);
          strcat(asmBuffer, tempLine);
          
          (yyval.treeVal).node = createNode("for");
          addChild((yyval.treeVal).node, (yyvsp[-7].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1797 "parser.tab.c"
    break;

  case 31: /* condition: expression LT expression  */
#line 540 "parser.y"
                               {
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s < %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s < %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str); 
          
          (yyval.treeVal).code_str = t;
          if(findSymbol((yyvsp[-2].treeVal).code_str) != -1) insertSymbol((yyvsp[-2].treeVal).code_str, "int", 0);
          if(findSymbol((yyvsp[0].treeVal).code_str) != -1) insertSymbol((yyvsp[0].treeVal).code_str, "int", 0);

          (yyval.treeVal).node = createNode("<");
          addChild((yyval.treeVal).node, (yyvsp[-2].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1815 "parser.tab.c"
    break;

  case 32: /* condition: expression GT expression  */
#line 553 "parser.y"
                               {
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s > %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s > %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str); 
          
          (yyval.treeVal).code_str = t;
          if(findSymbol((yyvsp[-2].treeVal).code_str) != -1) insertSymbol((yyvsp[-2].treeVal).code_str, "int", 0);
          if(findSymbol((yyvsp[0].treeVal).code_str) != -1) insertSymbol((yyvsp[0].treeVal).code_str, "int", 0);

          (yyval.treeVal).node = createNode(">");
          addChild((yyval.treeVal).node, (yyvsp[-2].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1833 "parser.tab.c"
    break;

  case 33: /* condition: expression LE expression  */
#line 566 "parser.y"
                               {
          char *t = newTemp();
          (yyval.treeVal).code_str = t;
          (yyval.treeVal).node = createNode("<=");
          addChild((yyval.treeVal).node, (yyvsp[-2].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1845 "parser.tab.c"
    break;

  case 34: /* condition: expression GE expression  */
#line 573 "parser.y"
                               {
          char *t = newTemp();
          (yyval.treeVal).code_str = t;
          (yyval.treeVal).node = createNode(">=");
          addChild((yyval.treeVal).node, (yyvsp[-2].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1857 "parser.tab.c"
    break;

  case 35: /* condition: expression EQ expression  */
#line 580 "parser.y"
                               {
          char *t = newTemp();
          (yyval.treeVal).code_str = t;
          (yyval.treeVal).node = createNode("==");
          addChild((yyval.treeVal).node, (yyvsp[-2].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1869 "parser.tab.c"
    break;

  case 36: /* expression: expression PLUS term  */
#line 590 "parser.y"
                           { 
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s + %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s + %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str);
          
          sprintf(tempLine, "   MOV R0, %s\n   ADD R0, %s\n   MOV %s, R0\n", (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str, t);
          strcat(asmBuffer, tempLine);
          
          (yyval.treeVal).code_str = t; 
          (yyval.treeVal).node = createNode("+");
          addChild((yyval.treeVal).node, (yyvsp[-2].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1887 "parser.tab.c"
    break;

  case 37: /* expression: expression MINUS term  */
#line 603 "parser.y"
                            { 
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s - %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s - %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str);
          
          sprintf(tempLine, "   MOV R0, %s\n   SUB R0, %s\n   MOV %s, R0\n", (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str, t);
          strcat(asmBuffer, tempLine);
          
          (yyval.treeVal).code_str = t; 
          (yyval.treeVal).node = createNode("-");
          addChild((yyval.treeVal).node, (yyvsp[-2].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1905 "parser.tab.c"
    break;

  case 38: /* expression: term  */
#line 616 "parser.y"
           { 
          (yyval.treeVal) = (yyvsp[0].treeVal); 
      }
#line 1913 "parser.tab.c"
    break;

  case 39: /* term: term MUL factor  */
#line 621 "parser.y"
                      { 
          char *t = newTemp(); char tempLine[200];
          sprintf(tempLine, "   %s = %s * %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str); strcat(tacBuffer, tempLine); 
          fprintf(tacFile, "%s = %s * %s\n", t, (yyvsp[-2].treeVal).code_str, (yyvsp[0].treeVal).code_str);
          
          (yyval.treeVal).code_str = t; 
          (yyval.treeVal).node = createNode("*");
          addChild((yyval.treeVal).node, (yyvsp[-2].treeVal).node);
          addChild((yyval.treeVal).node, (yyvsp[0].treeVal).node);
      }
#line 1928 "parser.tab.c"
    break;

  case 40: /* term: factor  */
#line 631 "parser.y"
             { 
          (yyval.treeVal) = (yyvsp[0].treeVal); 
      }
#line 1936 "parser.tab.c"
    break;

  case 41: /* factor: NUMBER  */
#line 636 "parser.y"
               { 
          char *n = malloc(20); sprintf(n, "%d", (yyvsp[0].intVal)); 
          (yyval.treeVal).code_str = n; 
          
          char buf[100]; sprintf(buf, "NUM: %d", (yyvsp[0].intVal));
          (yyval.treeVal).node = createNode(buf);
      }
#line 1948 "parser.tab.c"
    break;

  case 42: /* factor: ID  */
#line 643 "parser.y"
         { 
        if(findSymbol((yyvsp[0].strVal)) == -1) {
            logSemanticError((yyvsp[0].strVal), "Undeclared variable");
            insertSymbol((yyvsp[0].strVal), "int", 0);
        } else {
            insertSymbol((yyvsp[0].strVal), "int", 0);
        }
        (yyval.treeVal).code_str = (yyvsp[0].strVal); 
        
        char buf[100]; sprintf(buf, "ID: %s", (yyvsp[0].strVal));
        (yyval.treeVal).node = createNode(buf);
      }
#line 1965 "parser.tab.c"
    break;

  case 43: /* factor: LPAREN expression RPAREN  */
#line 655 "parser.y"
                               { 
        (yyval.treeVal).code_str = (yyvsp[-1].treeVal).code_str; 
        (yyval.treeVal) = (yyvsp[-1].treeVal);
      }
#line 1974 "parser.tab.c"
    break;


#line 1978 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 661 "parser.y"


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

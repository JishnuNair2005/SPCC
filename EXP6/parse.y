%{
#include <stdio.h>
#include <stdlib.h>

extern int yylex();
extern int yyparse();
void yyerror(const char *msg);
%}

%token NUMBER VARIABLE
%left '+' '-'
%left '*' '/' '%'

%%
S: LHS '=' E {
    printf("\nEntered arithmetic expression is Valid\n\n");
    return 0;
}

LHS: VARIABLE
   | NUMBER
   ;

E: E '+' E
 | E '-' E
 | E '*' E
 | E '/' E
 | E '%' E
 | '(' E ')'
 | NUMBER
 | VARIABLE
 ;
%%

int main() {
    printf("\nEnter Any Arithmetic Expression which can have operations Addition, Subtraction, Multiplication, Division, Modulus, and Round brackets:\n");
    yyparse();
    return 0;
}

void yyerror(const char *msg) {
    printf("\nError: Entered arithmetic expression is Invalid\n\n");
}
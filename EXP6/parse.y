%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
void yyerror(const char *msg);
%}

%token NUMBER VARIABLE
%left '+' '-'
%left '*' '/' '%'

%%

/* The Start Rule: Accepts Assignments OR Expressions */
S: VARIABLE '=' E '\n' { 
       printf("\nAssignment statement is Valid\n\n");
       exit(0);
   }
 | E '\n' { 
       printf("\nEntered arithmetic expression is Valid\n\n");
       exit(0);
   }
 ;

/* The Grammar Rules for Expressions */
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

int main(void) {
    printf("Enter an arithmetic expression or assignment (e.g., a = b + c * 5):\n");
    yyparse();
    return 0;
}

void yyerror(const char *msg) {
    printf("\nError: Entered expression is Invalid\n\n");
    exit(1);
}
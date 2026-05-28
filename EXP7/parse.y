%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int temp_var = 1;
char postfix[1000] = "";

void yyerror(const char *s);
int yylex();
char* make_temp();
%}

%union {`
    char val[100];
`}

%token <val> ID NUM
%type <val> E

%left '+' '-'
%left '*' '/'
%right '^'

%%
Program: E {
    printf("\n--- Intermediate Code Generation ---\n");
    printf("Final Postfix Expression: %s\n", postfix);
    printf("Final Result stored in: %s\n", $1);
}

E: E '+' E {
    char* t = make_temp();
    printf("%s = %s + %s\n", t, $1, $3);
    strcpy($$, t);
    strcat(postfix, "+ ");
}
 | E '-' E {
    char* t = make_temp();
    printf("%s = %s - %s\n", t, $1, $3);
    strcpy($$, t);
    strcat(postfix, "- ");
}
 | E '*' E {
    char* t = make_temp();
    printf("%s = %s * %s\n", t, $1, $3);
    strcpy($$, t);
    strcat(postfix, "* ");
}
 | E '/' E {
    char* t = make_temp();
    printf("%s = %s / %s\n", t, $1, $3);
    strcpy($$, t);
    strcat(postfix, "/ ");
}
 | '(' E ')' {
    strcpy($$, $2);
}
 | ID {
    strcpy($$, $1);
    strcat(postfix, $1);
    strcat(postfix, " ");
}
 | NUM {
    strcpy($$, $1);
    strcat(postfix, $1);
    strcat(postfix, " ");
}
 ;
%%

char* make_temp() {
    char* temp = malloc(10);
    sprintf(temp, "t%d", temp_var++);
    return temp;
}

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main() {
    printf("Enter an infix expression (e.g., a+b*c): \n");
    yyparse();
    return 0;
}
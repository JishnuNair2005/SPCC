%{
#include <stdio.h>
%}

%%
auto|double|int|struct|break|else|long|switch|case|enum|register|typedef|char|extern|return|union|continue|for|signed|void|do|if|static|while|default|goto|sizeof|volatile|const|float|short {
    printf("%s: KEYWORD\n", yytext);
}

[{};,()] {
    printf("%s: SEPARATOR\n", yytext);
}

[-+=/*%] {
    printf("%s: OPERATOR\n", yytext);
}

[a-zA-Z_][a-zA-Z0-9_]* {
    printf("%s: IDENTIFIER\n", yytext);
}

[0-9]+ {
    printf("%s: INTEGER\n", yytext);
}

[0-9]*\.[0-9]+ {
    printf("%s: FLOAT\n", yytext);
}

[ \t\n] {
    /* Ignore whitespace, tabs, and newlines */
}

. {
    printf("%s: UNKNOWN\n", yytext);
}
%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter text to tokenize:\n");
    yylex();
    return 0;
}
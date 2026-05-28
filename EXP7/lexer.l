%{
#include <string.h>
#include "parse.tab.h"
%}

%%
[a-zA-Z][a-zA-Z0-9]* { 
    strcpy(yylval.val, yytext); 
    return ID; 
}

[0-9]+ { 
    strcpy(yylval.val, yytext); 
    return NUM; 
}

[ \t]+ { 
    /* Ignore whitespace */ 
}

\n { 
    return 0; 
}

. { 
    return yytext[0]; 
}
%%

int yywrap() {
    return 1;
}
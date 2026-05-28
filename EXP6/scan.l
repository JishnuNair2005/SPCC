%{
#include <stdio.h>
#include "y.tab.h" 
%}

%%

[ \t]+                  { /* Ignore spaces and tabs */ }

[a-zA-Z][a-zA-Z0-9]* { 
                          /* Matches variables like 'a', 'x', 'total1' */
                          return VARIABLE; 
                        }

[0-9]+                  { 
                          /* Matches pure numbers */
                          return NUMBER; 
                        }

\n                      { 
                          /* Trigger Yacc to evaluate when Enter is pressed */
                          return '\n'; 
                        }

.                       { 
                          /* Return math operators (+, -, *, /, =, etc.) as themselves */
                          return yytext[0]; 
                        }

%%

int yywrap(void) {
    return 1;
}
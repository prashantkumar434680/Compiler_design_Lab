%{
#include <iostream>
#include <cstdio>
using namespace std;


int keywords = 0;
%}

%%     
"float"        { keywords++; }
"double"       { keywords++; }
"int"          { keywords++; }
"class"        { keywords++; }
"char"         { keywords++; }
"bool"         { keywords++; }
"if"           { keywords++; }
"else"         { keywords++; }
"return"       { keywords++; }
"true"         { keywords++; }
"false"        { keywords++; }
"using"        { keywords++; }
"namespace"    { keywords++; }

[ \t\n]+       ;  /* skip whitespace */
.              ;  /* skip all other characters */
%%

int main(int argc, char* argv[])
{
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            cerr << "Error: Cannot open file " << argv[1] << endl;
            return 1;
        }
    } else {
        yyin = stdin;
    }

    yylex();
    
    if (argc > 1) fclose(yyin);
    
    cout << "Total keywords: " << keywords << endl;
    return 0;
}

int yywrap() {
    return 1;
}
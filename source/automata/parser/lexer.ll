%{
#ifndef yyFlexLexer
#  include <FlexLexer.h>
#endif

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <cerrno>
#include <cstdlib>
#include <diagnostics/basic_exceptions/parse_error.hpp>

#ifdef __ICC
#  define YY_NO_UNISTD_H
#elif ! __APPLE__
/* flex redefines isatty without an exception specification, but unistd.h 
does; this breaks compilation with -pedantic */
#  define isatty( t ) isatty( t ) throw()
#endif

#ifdef WIN32
#  define YY_NO_UNISTD_H
#  include <errno.h>
#  include <iostream>
  using ::std::cerr;
  using ::std::cin;
  using ::std::cout;
  using ::std::istream;
  using ::std::ostream;
#endif

#include <automata/parser/parser.h>
%}

%option c++
%option noyywrap

WS	[ \t\n]+

%%

{WS}			/* ignore */

"(START) |-"		return START;

"-| (FINAL)"		return FINAL;

[0-9]+			{ 
              yylval = strtol( yytext, 0, 10 );
              AUTOMATA_PROD_CHECK1(::diagnostics::Parse_Error, 
                  EINVAL != errno, "Invalid number" );
              AUTOMATA_PROD_CHECK1(::diagnostics::Parse_Error, 
                  ERANGE != errno, "Number out of range" );
              return NUM; 
            }

[a-zA-Z~]  		yylval = *yytext; return SYMBOL; 

.			::std::cerr << "unexpected " << yytext[0] << ::std::endl; exit(1);

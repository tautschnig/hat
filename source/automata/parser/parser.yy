%{
#ifndef yyFlexLexer
#  include <FlexLexer.h>
#endif

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <diagnostics/basic_exceptions/parse_error.hpp>

#include <nfa_mmap.h>

extern "C"
{
  void yyerror( yyFlexLexer *, ::astl::NFA_mmap< ::astl::ASCII> &, char* );
}

#define yylex() lexer->yylex()

/* #define YYDEBUG 1 */

#define YYSTYPE int

%}

%error-verbose

%parse-param { yyFlexLexer * lexer }
%parse-param { ::astl::NFA_mmap< ::astl::ASCII> & nfa }

%initial-action { AUTOMATA_AUDIT_PROCEDURE_GUARD( "" ); 
// make it an empty automaton
for (::astl::NFA_mmap< ::astl::ASCII>::const_iterator iter(nfa.begin());
  iter != nfa.end(); ++iter)
  nfa.del_state(*iter);
// create a single initial (id 1) and final state (id 2)
nfa.initial().insert(nfa.new_state());
nfa.final(nfa.new_state()) = 1;
}

%token NUM 
%token SYMBOL
%token START
%token FINAL


%%

input:	/* empty */ | input cmd ;

cmd:	START NUM 
  {
    AUTOMATA_PROD_CHECK(::diagnostics::Parse_Error, $2 >= 0);
    while (nfa.state_count() <= static_cast<unsigned>($2) + 2) nfa.new_state();
    nfa.set_trans(1, 0, $2+3);
  }
	| NUM FINAL
  {
    AUTOMATA_PROD_CHECK(::diagnostics::Parse_Error, $1 >= 0);
    while (nfa.state_count() <= static_cast<unsigned>($1) + 2) nfa.new_state();
    nfa.set_trans($1+3, 0, 2);
  }
	| NUM SYMBOL NUM
  {
    AUTOMATA_PROD_CHECK(::diagnostics::Parse_Error, $1 >= 0 && $3 >= 0);
    while (nfa.state_count() <= static_cast<unsigned>($1) + 2 || 
      nfa.state_count() <= static_cast<unsigned>($3) + 2) nfa.new_state();
    nfa.set_trans($1+3, $2, $3+3);
  }

%%

#include <iostream>

void yyerror( yyFlexLexer *, ::astl::NFA_mmap< ::astl::ASCII> &, char* errstr )
{
  AUTOMATA_PROD_CHECK1( ::diagnostics::Parse_Error, false,
  ::diagnostics::internal::to_string( 
    errstr, "; type \"help\" to get usage information" ) );
}



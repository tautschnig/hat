/*******************************************************************************
 * Hessen Automata Library
 * Copyright 2009 Michael Tautschnig, tautschnig@forsyte.de
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *******************************************************************************/

%{

/*! \file hat/parser/parser.yy
\brief TODO

$Id$
\author Michael Tautschnig  <mt@debian.org>
\date   Mon Mar 02 19:06:02 CET 2009
*/

#include <sstream>
#ifndef yyFlexLexer
#  include <FlexLexer.h>
#endif

#include <hat/config/config.hpp>
#include <hat/config/annotations.hpp>

#if HAT_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/parse_error.hpp>
#  define PARSE_ERR_EXCEP ::diagnostics::Parse_Error
#else
#  include <string>
#  define PARSE_ERR_EXCEP ::std::string
#endif

#include <astl/include/nfa_mmap.h>

extern "C"
{
  void yyerror( yyFlexLexer *, ::astl::NFA_mmap< ::astl::ASCII> &, char const* );
}

#define yylex() lexer->yylex()

/* #define YYDEBUG 1 */

#define YYSTYPE int

%}

%error-verbose

%parse-param { yyFlexLexer * lexer }
%parse-param { ::astl::NFA_mmap< ::astl::ASCII> & nfa }

%initial-action { HAT_AUDIT_PROCEDURE_GUARD( "" ); 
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
    HAT_PROD_CHECK(PARSE_ERR_EXCEP, $2 >= 0);
    while (nfa.state_count() <= static_cast<unsigned>($2) + 2) nfa.new_state();
    nfa.set_trans(1, 0, $2+3);
  }
	| NUM FINAL
  {
    HAT_PROD_CHECK(PARSE_ERR_EXCEP, $1 >= 0);
    while (nfa.state_count() <= static_cast<unsigned>($1) + 2) nfa.new_state();
    nfa.set_trans($1+3, 0, 2);
  }
	| NUM SYMBOL NUM
  {
    HAT_PROD_CHECK(PARSE_ERR_EXCEP, $1 >= 0 && $3 >= 0);
    while (nfa.state_count() <= static_cast<unsigned>($1) + 2 || 
      nfa.state_count() <= static_cast<unsigned>($3) + 2) nfa.new_state();
    nfa.set_trans($1+3, $2, $3+3);
  }

%%

#include <iostream>

void yyerror( yyFlexLexer *, ::astl::NFA_mmap< ::astl::ASCII> &, char const* errstr )
{
  ::std::ostringstream os;
  os << errstr << "; type \"help\" to get usage information";
  HAT_PROD_CHECK1(PARSE_ERR_EXCEP, false, os.str());
}



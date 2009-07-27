/*******************************************************************************
 * Automata library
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

/*! \file automata/parser/re_parser.yy
\brief TODO

$Id$
\author Michael Tautschnig  <mt@debian.org>
\date   Mon Mar 02 19:06:02 CET 2009
*/

#include <iostream>
#include <sstream>
#undef yyFlexLexer
#define yyFlexLexer REFlexLexer
#include <FlexLexer.h>

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/parse_error.hpp>
#  define PARSE_ERR_EXCEP ::diagnostics::Parse_Error
#else
#  include <string>
#  define PARSE_ERR_EXCEP ::std::string
#endif

#include <astl/include/nfa_mmap.h>

#define yyparse REparse
#define yyerror REerror
#define yynerrs REnerrs
#define yylval RElval
#define yychar REchar

extern "C"
{
  void yyerror( REFlexLexer *, ::astl::NFA_mmap< ::astl::ASCII> &, char const* );
}

#define yylex() lexer->yylex()

/* #define YYDEBUG 1 */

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

%union
{
  char SYMB;
  ::std::pair< ::astl::NFA_mmap< ::astl::ASCII>::state_type,
    ::astl::NFA_mmap< ::astl::ASCII>::state_type > * STATE_PAIR;
}

%token <SYMB> EMPTYSET
%token <SYMB> EPSILON
%token <SYMB> SYMBOL
%token <SYMB> ALTERNATIVE
%token <SYMB> CONCAT
%token <SYMB> KLEENE
%token <SYMB> LPAR
%token <SYMB> RPAR

%type <STATE_PAIR> input regexp term factor

%%

input : regexp
      {
        nfa.set_trans(1, 0, $1->first);
        nfa.set_trans($1->second, 0, 2);
        delete $1;
        $$ = 0;
      }

regexp : term
       {
         $$ = $1;
       }
       | regexp ALTERNATIVE term
       {
         $$ = new ::std::pair< ::astl::NFA_mmap< ::astl::ASCII>::state_type,
           ::astl::NFA_mmap< ::astl::ASCII>::state_type >(nfa.new_state(), nfa.new_state());
         nfa.set_trans($$->first, 0, $1->first);
         nfa.set_trans($$->first, 0, $3->first);
         nfa.set_trans($1->second, 0, $$->second);
         nfa.set_trans($3->second, 0, $$->second);
         delete $1;
         delete $3;
       }
       ;

// accept both with explicit concat op or without
term : factor
     {
       $$ = $1;
     }
     | term factor
     {
       nfa.set_trans($1->second, 0, $2->first);
       $1->second = $2->second;
       delete $2;
       $$ = $1;
     }
     | term CONCAT factor
     {
       nfa.set_trans($1->second, 0, $3->first);
       $1->second = $3->second;
       delete $3;
       $$ = $1;
     }
     ;

factor : SYMBOL
       {
         $$ = new ::std::pair< ::astl::NFA_mmap< ::astl::ASCII>::state_type,
           ::astl::NFA_mmap< ::astl::ASCII>::state_type >(nfa.new_state(), nfa.new_state());
         nfa.set_trans($$->first, $1, $$->second);
       }
       | EPSILON
       {
         $$ = new ::std::pair< ::astl::NFA_mmap< ::astl::ASCII>::state_type,
           ::astl::NFA_mmap< ::astl::ASCII>::state_type >(nfa.new_state(), nfa.new_state());
         nfa.set_trans($$->first, 0, $$->second);
       }
       | EMPTYSET
       {
         $$ = new ::std::pair< ::astl::NFA_mmap< ::astl::ASCII>::state_type,
           ::astl::NFA_mmap< ::astl::ASCII>::state_type >(nfa.new_state(), nfa.new_state());
         // no transition
       }
       | LPAR regexp RPAR
       {
         $$ = $2;
       }
       | factor KLEENE
       {
         nfa.set_trans($1->second, 0, $1->first);
         nfa.set_trans($1->first, 0, $1->second);
         $$ = $1;
       }
       ;

%%

#include <iostream>

void yyerror( REFlexLexer *, ::astl::NFA_mmap< ::astl::ASCII> &, char const* errstr )
{
  ::std::ostringstream os;
  os << errstr << "; type \"help\" to get usage information";
  AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, false, os.str());
}



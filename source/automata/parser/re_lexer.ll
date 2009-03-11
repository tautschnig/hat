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

/*! \file automata/parser/re_lexer.ll
\brief TODO

$Id$
\author Michael Tautschnig  <mt@debian.org>
\date   Mon Mar 02 19:06:02 CET 2009
*/

#include <iostream>
#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <cerrno>
#include <cstdlib>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/parse_error.hpp>
#endif

#include <nfa_mmap.h>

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

#define yyparse REparse
#define yyerror REerror
#define yynerrs REnerrs
#define yylval RElval
#define yychar REchar

#include <automata/parser/re_parser.h>
%}

%option c++
%option noyywrap
%option prefix="RE"

WS	[ \t\n]+

%%

{WS}			/* ignore */

[a-zA-Z]  yylval.SYMB = *yytext; return SYMBOL;

\{\}      return EMPTYSET;
\"\"      return EPSILON;

\(    		return LPAR;
\)    		return RPAR;
\.        return CONCAT;
\+        return ALTERNATIVE;
\*        return KLEENE;

.			::std::cerr << "unexpected " << yytext[0] << ::std::endl; exit(1);

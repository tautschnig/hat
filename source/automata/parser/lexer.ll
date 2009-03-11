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

/*! \file automata/parser/lexer.ll
\brief TODO

$Id$
\author Michael Tautschnig  <mt@debian.org>
\date   Mon Mar 02 19:06:02 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <cerrno>
#include <cstdlib>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/parse_error.hpp>
#  define PARSE_ERR_EXCEP ::diagnostics::Parse_Error
#else
#  include <string>
#  define PARSE_ERR_EXCEP ::std::string
#endif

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
              AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP,
                  EINVAL != errno, "Invalid number" );
              AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, 
                  ERANGE != errno, "Number out of range" );
              return NUM; 
            }

[a-zA-Z~]  		yylval = *yytext; return SYMBOL; 

.			::std::cerr << "unexpected " << yytext[0] << ::std::endl; exit(1);

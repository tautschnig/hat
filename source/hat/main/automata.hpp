/* -*- Mode: C++; tab-width: 4 -*- */
/* vi: set ts=4 sw=4 noexpandtab: */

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

#ifndef HAT__MAIN__AUTOMATA_HPP
#define HAT__MAIN__AUTOMATA_HPP

/*! \file hat/main/automata.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:04:45 CET 2009
*/

#include <hat/config/config.hpp>
#include <hat/config/features.hpp>

/* command line parameters */
#ifdef HAT_HAVE_GETOPT_H
#  include <getopt.h>

static struct option long_options[] =
{
  { "help", 0, 0, 'h' },
  { "verbose", 0, 0, 'V' },
  { "version", 0, 0, 'v' },
  { "strategy", 2, 0, 's' },
  { "dont-simplify", 0, 0, 'n' },
  { "regexp", 0, 0, 'r' },
  { "print-re", 0, 0, 'p' },
  { "file", 1, 0, 'f' },
  { "vertical-chopping", 0, 0, 'c' },
  { "horizontal-chopping", 0, 0, 'C' },
  { 0, 0, 0, 0 }
};

/* usage */
#define USAGE ::std::cerr << \
"Automata to regular expression converter\n" \
"\n" \
"        -h | --help                   Display this help message\n" \
"        -v | --version                Display version info\n" \
"        -V | --verbose                Print some status info\n" \
"                                      May be given multiple times.\n" \
"        -s | --strategy=[<NAME>]      Enable strategy <NAME>\n" \
"                                      If no <NAME> is given, the list of\n" \
"                                      available strategies is printed.\n" \
"        -c | --vertical-chopping      Enable vertical chopping\n" \
"        -C | --horizontal-chopping    Enable horizontal chopping\n" \
"        -n | --dont-simplify          Don't further simplify the resulting regular expression (not recommended).\n" \
"        -r | --regexp                 Input is a regular expression instead of a finite automaton.\n" \
"        -p | --print-re               Print resulting regexp (CAUTION: may be huge).\n" \
"        -f | --file=<NAME>            Read input from file <NAME>\n" \
<< ::std::endl

/* end longopt-usage */

#else
#  include <unistd.h>

/* usage */
#  define USAGE ::std::cerr << \
"Automata to regular expression converter\n" \
"\n" \
"        -h   Display this help message\n" \
"        -v   Display version info\n" \
"        -V   Print some status info\n" \
"             May be given multiple times.\n" \
"        -s   Enable strategy <NAME>\n" \
"             If no <NAME> is given, the list of\n" \
"             available strategies is printed.\n" \
"        -c   Enable vertical chopping\n" \
"        -C   Enable horizontal chopping\n" \
"        -n   Don't further simplify the resulting regular expression (not recommended).\n" \
"        -r   Input is regular expression instead of a finite automaton.\n" \
"        -p   Print resulting regexp (CAUTION: may be huge).\n" \
"        -f   Read from file <NAME>\n" \
<< ::std::endl


/* end longopt-usage */

#endif

#define VERSION_INFO ::std::cerr << \
HAT_PACKAGE_NAME << " " << HAT_PACKAGE_VERSION << "\n" \
"\n" \
"(C) 2009 Michael Tautschnig, tautschnig@forsyte.de\n" \
"\n" \
"Licensed under the Apache License, Version 2.0 (the 'License');\n" \
"you may not use this file except in compliance with the License.\n" \
"You may obtain a copy of the License at\n" \
"\n" \
"    http://www.apache.org/licenses/LICENSE-2.0\n" \
"\n" \
"Unless required by applicable law or agreed to in writing, software\n" \
"distributed under the License is distributed on an 'AS IS' BASIS,\n" \
"WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.\n" \
"See the License for the specific language governing permissions and\n" \
"limitations under the License.\n" \
<< ::std::endl

/* end command line parameters */

HAT_NAMESPACE_BEGIN;

HAT_NAMESPACE_END;

#endif /* HAT__MAIN__AUTOMATA_HPP */

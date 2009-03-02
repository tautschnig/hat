/* -*- Mode: C++; tab-width: 4 -*- */
/* vi: set ts=4 sw=4 noexpandtab: */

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

/*! \file automata/main/main.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:03:34 CET 2009
*/

#include <automata/config/config.hpp>

/* diagnostics related stuff */
#if AUTOMATA_DEBUG__LEVEL__ >= 2
#  include <diagnostics/configuration.hpp>
#  include <diagnostics/logger/file_logger.hpp>
// #  include <diagnostics/logger/stream_logger.hpp>
// #  include <diagnostics/logger/intending_file_logger.hpp>
#  include <diagnostics/frame/type.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
void set_initial_loggers(::std::vector<Logger *> & loggers)
{
	loggers.push_back( new File_Logger("test/main.log") );
	// loggers.push_back( new Stream_Logger( ::std::cout ) );
}

DIAGNOSTICS_NAMESPACE_END;

#else
#  if AUTOMATA_DEBUG__LEVEL__ > -1
#    include <diagnostics/configuration.hpp>
#    include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Logger;

void set_initial_loggers(::std::vector<Logger *> & loggers)
{
}

DIAGNOSTICS_NAMESPACE_END;
#  endif
#endif
/* end diagnostics related stuff */

AUTOMATA_NAMESPACE_BEGIN;

extern int main( int argc, char* argv[] );

AUTOMATA_NAMESPACE_END;

int main( int argc, char* argv[] )
{
  int ret = ::automata::main( argc, argv );

  return ret;
}



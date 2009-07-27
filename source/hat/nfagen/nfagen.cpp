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

/*! \file automata/nfagen/nfagen.cpp
 * \brief TODO
 *
 * $Id: main.cpp 6 2009-03-02 18:54:09Z tautschnig $
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:03:34 CET 2009
*/

#include <automata/nfagen/nfagen.hpp>
#include <automata/config/annotations.hpp>

#include <iostream>
#include <cerrno>
#include <set>
#include <map>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/parse_error.hpp>
#  define PARSE_ERR_EXCEP ::diagnostics::Parse_Error
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#else
#  include <string>
#  define PARSE_ERR_EXCEP ::std::string
#endif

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

int main( int argc, char* argv[] )
{
	int verbose(0);
	int option(-1);
#ifdef AUTOMATA_HAVE_GETOPT_H
	int opt_index(0);
#endif
	long nin(-1), kin(-1);
	float d(-1);

	while( ( option = 
#ifdef AUTOMATA_HAVE_GETOPT_H
				getopt_long( argc, argv, "hvVn:k:d:", long_options, &opt_index )
#else
				getopt( argc, argv, "hvVn:k:d:" )
#endif
		   ) != -1 )
	{
		switch( option )
		{
			case 'h':
				USAGE;
				return 0;
			case 'v':
				VERSION_INFO;
				return 0;
			case 'V':
				++verbose;
				break;
			case 'n':
				AUTOMATA_DEBUG_ASSERT(::diagnostics::Violated_Invariance, optarg);
				errno = 0;
              	nin = strtol(optarg, 0, 10);
              	AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, EINVAL != errno, "Invalid number");
              	AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, ERANGE != errno, "Number out of range");
				break;
			case 'k':
				AUTOMATA_DEBUG_ASSERT(::diagnostics::Violated_Invariance, optarg);
				errno = 0;
              	kin = strtol(optarg, 0, 10);
              	AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, EINVAL != errno, "Invalid number");
              	AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, ERANGE != errno, "Number out of range");
				break;
			case 'd':
				AUTOMATA_DEBUG_ASSERT(::diagnostics::Violated_Invariance, optarg);
				errno = 0;
              	d = strtof(optarg, 0);
              	AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, ERANGE != errno, "Number out of range");
				break;
			default:
				::std::cerr << "Unknown option -- try " << argv[ 0 ] << " -h" <<
					::std::endl;
				return 1;
		}
	}
              	
	AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, nin > 0 && nin < INT_MAX, "Number of states out of range");
	AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, kin > 0 && kin <= 26, "Number of symbols out of range");
	AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, (nin * nin * kin) > 0 && ((nin * nin * kin) / (8*sizeof(char))) < UINT_MAX, "Number of states and symbols too large");
	AUTOMATA_PROD_CHECK1(PARSE_ERR_EXCEP, d > 0 && d <= 1, "Density out of range");

	srandomdev();

	// init
	::std::set< long > trans;

	// step 1: connected states
	::std::set< long > visited;
	visited.insert(1);
	::std::multimap< long, long > not_visited;
	for (long n(2); n <= nin; ++n) not_visited.insert(::std::make_pair(random(), n));

	for (::std::multimap< long, long >::const_iterator n_v_iter(not_visited.begin());
			n_v_iter != not_visited.end(); ++n_v_iter) {
		::std::set< long >::size_type v_idx(random()%visited.size());
		::std::set< long >::const_iterator v_iter(visited.begin());
		while (v_idx-- > 0) ++v_iter;

		trans.insert(((*v_iter - 1) * nin * kin) + ((n_v_iter->second - 1) * kin) + (random()%kin));

		visited.insert(n_v_iter->second);
	}

	// step 2: reach desired density
	unsigned t(nin - 1);
	::std::multimap< long, long > no_trans;
	::std::set< long >::const_iterator t_iter(trans.begin());
	for (long idx(0); idx < (nin * nin * kin); ++idx) {
		if (trans.end() == t_iter || idx < *t_iter)
			no_trans.insert(::std::make_pair(random(), idx));
		else ++t_iter;
	}
	
	for (::std::multimap< long, long >::const_iterator n_t_iter(no_trans.begin());
			n_t_iter != no_trans.end() && (t < static_cast<float>(nin * nin * kin) * d);
			++n_t_iter, ++t)
		trans.insert(n_t_iter->second);

	// final states
	::std::vector< int > final(nin);
	for (::std::vector< int >::iterator iter(final.begin()); iter != final.end(); ++iter)
		*iter = random() % 2;

	// print the automaton
	::std::cout << "(START) |- 0" << ::std::endl;
	for (::std::set< long >::const_iterator iter(trans.begin()); iter != trans.end(); ++iter) {
		long const src(*iter / (nin * kin));
		long const dest((*iter - (src * nin * kin)) / kin);
		char const sym(*iter - (src * nin * kin) - (dest * kin));
		::std::cout << src << " " << static_cast<char>('a' + sym) << " " << dest << ::std::endl;
	}
	::std::vector< int >::size_type f(0);
	for (::std::vector< int >::iterator iter(final.begin()); iter != final.end(); ++iter, ++f)
		if (*iter != 0)
			::std::cout << f << " -| (FINAL)" << ::std::endl;

	return 0;
}



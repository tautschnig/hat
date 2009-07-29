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

/*! \file hat/main/automata.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:04:32 CET 2009
*/

#include <hat/main/automata.hpp>
#include <hat/config/annotations.hpp>
#include <cerrno>

#include <hat/regexp/regexp_index.hpp>
#include <hat/regexp/atomic_regexp.hpp>
#include <hat/main/algorithms.hpp>

#include <hat/regexp/simplify_visitor.hpp>
#include <hat/regexp/statistics_visitor.hpp>

#include <hat/cursors/state_degree_cursor.hpp>
#include <hat/cursors/delgado_morais.hpp>
#include <hat/cursors/independent_set_cursor.hpp>
#include <hat/cursors/balanced_3_separator_cursor.hpp>
#include <hat/cursors/random_cursor.hpp>

#if HAT_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/parse_error.hpp>
#  define PARSE_ERR_EXCEP ::diagnostics::Parse_Error
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#else
#  include <string>
#  define PARSE_ERR_EXCEP ::std::string
#endif

#if HAT_DEBUG__LEVEL__ >= 2
#	include <diagnostics/memory.hpp>
#endif

/* parser */
#include <FlexLexer.h>
#undef yyFlexLexer
#define yyFlexLexer REFlexLexer
#include <FlexLexer.h>
#undef yyFlexLexer

extern int yyparse( yyFlexLexer *, ::astl::NFA_mmap< ::astl::ASCII> &);
extern int REparse( REFlexLexer *, ::astl::NFA_mmap< ::astl::ASCII> &);
// extern int yydebug;
/* end parser */

HAT_NAMESPACE_BEGIN;

typedef enum {
	NULL_STRATEGY,
	STRATEGY_0A,
	STRATEGY_0B,
	STRATEGY_DM,
	STRATEGY_IS,
	STRATEGY_B3,
	STRATEGY_RA,
	STRATEGY_I2
} strategy_t;

int main(int argc, char * argv[])
{
	HAT_AUDIT_PROCEDURE_GUARD( "" );

#if HAT_DEBUG__LEVEL__ >= 2
	// as long as the cache is not used, memory must be balanced here
	TEST_MEMORY_LOG_ENTER;
	TEST_MEMORY_BALANCE_ENTER(::diagnostics::TYPE_FAILED_ASSERTION);
#endif
  
	int verbose(0);
	strategy_t strategy(NULL_STRATEGY);
	bool simplify(true);
	bool re_parser(false);
	bool print_re(false);
	int option(-1);
  	::std::ifstream * ifile(0);
	bool vert_chop(false), hor_chop(false);
#ifdef HAT_HAVE_GETOPT_H
	int opt_index(0);
#endif

	typedef ::std::map< ::std::string, ::std::pair< const char*, strategy_t > > strategy_map_t;
	strategy_map_t strategies;
	strategies.insert(::std::make_pair("0A", ::std::make_pair(
					"Offline state sorting by in-degree * out-degree",
					STRATEGY_0A)));
	strategies.insert(::std::make_pair("0B", ::std::make_pair(
					"State sorting by in-degree * out-degree with online updates",
					STRATEGY_0B)));
	strategies.insert(::std::make_pair("DM", ::std::make_pair(
					"Delgado-Morais CIAA 2004",
					STRATEGY_DM)));
	strategies.insert(::std::make_pair("IS", ::std::make_pair(
					"Online: Independent set",
					STRATEGY_IS)));
	strategies.insert(::std::make_pair("B3", ::std::make_pair(
					"Offline: Balanced 3-separators",
					STRATEGY_B3)));
	strategies.insert(::std::make_pair("RA", ::std::make_pair(
					"Random elimination ordering",
					STRATEGY_RA)));
	strategies.insert(::std::make_pair("I2", ::std::make_pair(
					"Online: Independent set with Delgado-Morais weights",
					STRATEGY_I2)));

	while( ( option = 
#ifdef HAT_HAVE_GETOPT_H
				getopt_long( argc, argv, "hvVs::nrpf:cC", long_options, &opt_index )
#else
				getopt( argc, argv, "hvVs::nrpf:cC" )
#endif
		   ) != -1 )
	{
		switch( option )
		{
			case 'h':
				USAGE;
				delete ifile;
				return 0;
			case 'v':
				VERSION_INFO;
				delete ifile;
				return 0;
			case 'V':
				++verbose;
				break;
			case 's':
				if( ! optarg )
				{
					::std::cerr << "Available strategies:" << ::std::endl;
					for (strategy_map_t::const_iterator iter(strategies.begin()); iter != strategies.end(); ++iter)
						::std::cerr << "\t" << iter->first << "\t  " << iter->second.first << ::std::endl;
					::std::cerr << ::std::endl;
					delete ifile;
					return 0;
				} else {
					strategy_map_t::const_iterator entry(strategies.find(::std::string(optarg)));
					if(strategies.end() == entry) {
						::std::cerr << "No such strategy as " << optarg << ::std::endl;
						delete ifile;
						return 1;
					}
					else
						strategy = entry->second.second;
				}
				break;
			case 'n':
				simplify = false;
				break;
			case 'r':
				re_parser = true;
				break;
			case 'p':
				print_re = true;
				break;
			case 'f':
				if( ! optarg || 0 == ::strcmp( optarg, "-" ) )
				{
					break;
				}
				if( ifile )
				{
					::std::cerr << "Only one file can be given at a time - " <<
						optarg << " ignored." << ::std::endl;
					break;
				}
				ifile = new ::std::ifstream( optarg );
				if( ! ifile->is_open() )
				{
					::std::cerr << "Failed to open " << optarg << ::std::endl;
					delete ifile;
					return 1;
				}
				break;
			case 'c':
				vert_chop = true;
				::std::cerr << "Chopping is not yet implemented" << ::std::endl;
				return 1;
				break;
			case 'C':
				hor_chop = true;
				::std::cerr << "Chopping is not yet implemented" << ::std::endl;
				return 1;
				break;
			default:
				::std::cerr << "Unknown option -- try " << argv[ 0 ] << " -h" <<
					::std::endl;
				delete ifile;
				return 1;
		}
	}

	if (NULL_STRATEGY == strategy) {
		::std::cerr << "No strategy given -- try " << argv[ 0 ] << " -h" <<
			::std::endl;
		USAGE;
		delete ifile;
		return 0;
	}

	// the automaton that will be read from stdin
	::astl::NFA_mmap< ::astl::ASCII> nfa;
	try
	{
		// parse the input
		int parse_error( 0 );
		// reset errno, readline for some reason sets this to EINVAL
		errno = 0;
		if (!re_parser) {
			// new lexer
			yyFlexLexer lexer;
			// set the stream as the input to the parser
			lexer.switch_streams(ifile?ifile:&(::std::cin), &(::std::cerr));
			// yyparse returns 0 iff there was no error
			parse_error = yyparse(&lexer, nfa);
		} else {
			// new lexer
			REFlexLexer lexer;
			// set the stream as the input to the parser
			lexer.switch_streams(ifile?ifile:&(::std::cin), &(::std::cerr));
			// yyparse returns 0 iff there was no error
			parse_error = REparse(&lexer, nfa);
		}
		delete ifile;
		// yyerror is defined such as to throw an exception in case of
		// errors
		HAT_AUDIT_ASSERT(::diagnostics::Violated_Invariance, 0 == parse_error);
	}
	catch( PARSE_ERR_EXCEP const& e )
	{
#if HAT_DEBUG__LEVEL__ > -1
		::std::cerr << e.what() << ::std::endl;
#else
		::std::cerr << e << ::std::endl;
#endif
		delete ifile;
		return 1;
	}

	Regexp_Index ri;
	NFA_Mmap_Backedge< Regexp_Index > re_nfa;

	NFA_To_RE_NFA conversion(nfa, re_nfa, ri);
	conversion.convert(true); // true: merge i -a-> j, i -b-> j as i -(a+b)-> j

	::std::cout << "#States: " << re_nfa.state_count() << ::std::endl;
	::std::cout << "Alphabet size: " << conversion.get_alphabet_size() << ::std::endl;
	::std::cout << "#Transitions: " << re_nfa.trans_count() << ::std::endl;

	if (verbose > 1) {
		Automaton_Printer< NFA_Mmap_Backedge< Regexp_Index > > p(re_nfa);
		::std::cout << p << ::std::endl;
	}

	{
		// R_{ijk}
		// add an emptyset transition to make sure there is at least one
		// transition from the initial to the final state
		re_nfa.set_trans(1, ri.to_index(Emptyset::Factory::instance().create()), 2);
		
		State_Elimination_Cursor< NFA_Mmap_Backedge< Regexp_Index > > * sdc(0);
		switch (strategy) {
			case STRATEGY_0A: 
				sdc = new State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, false >(re_nfa, ri);
				break;
			case STRATEGY_0B:
				sdc = new State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, true >(re_nfa, ri);
				break;
			case STRATEGY_DM:
				sdc = new Delgado_Morais< NFA_Mmap_Backedge< Regexp_Index > >(re_nfa, ri);
				break;
			case STRATEGY_IS:
				sdc = new Independent_Set_Cursor< NFA_Mmap_Backedge< Regexp_Index > >(re_nfa, ri);
				break;
			case STRATEGY_B3:
				sdc = new Balanced_3_Separator_Cursor< NFA_Mmap_Backedge< Regexp_Index > >(re_nfa, ri);
				break;
			case STRATEGY_RA:
				sdc = new Random_Cursor< NFA_Mmap_Backedge< Regexp_Index > >(re_nfa, ri);
				break;
			case STRATEGY_I2:
				sdc = new Independent_Set_With_DM_Cursor< NFA_Mmap_Backedge< Regexp_Index > >(re_nfa, ri);
				break;
			case NULL_STRATEGY:
				HAT_AUDIT_ASSERT(::diagnostics::Violated_Invariance, false);
				return 1;
		}

		Rijk r(re_nfa, ri, *sdc);
		r.rijk(simplify, verbose > 0);

		delete sdc;
	}

	if (verbose > 1) {
		Automaton_Printer< NFA_Mmap_Backedge< Regexp_Index > > p(re_nfa);
		::std::cout << p << ::std::endl;
	}

	{
		HAT_AUDIT_ASSERT(::diagnostics::Violated_Invariance, 1 == re_nfa.trans_count());
		HAT_AUDIT_ASSERT(::diagnostics::Violated_Invariance, 1 == re_nfa.delta2(1).size());
		Regexp * final_re(ri.to_regexp(re_nfa.delta2(1).begin()->first));
		Regexp * simplified_final_re(final_re);
		if (simplify) {
			(verbose) && ::std::cerr << "Simplifying final RE ";
			Simplify_Visitor v;
			final_re->accept(&v);
			simplified_final_re = v.swap(0);
			(verbose) && ::std::cerr << "." << ::std::flush;
			while (v.has_simplifications()) {
				v.reset();
				simplified_final_re->accept(&v);
				simplified_final_re = v.swap(v.has_simplifications()?simplified_final_re:0);
				(verbose) && ::std::cerr << "." << ::std::flush;
			}
			(verbose) && ::std::cerr << ::std::endl;
		}

		(print_re) && ::std::cout << "Regular expression: " << *simplified_final_re << ::std::endl;
		Statistics_Visitor stat;
		simplified_final_re->accept(&stat);
		::std::cout << "Letters: " << stat.get_num_letters() << ::std::endl;
		::std::cout << "Concatenations: " << stat.get_num_concat() << ::std::endl;
		::std::cout << "Alternatives: " << stat.get_num_alternatives() << ::std::endl;
		::std::cout << "Kleene stars: " << stat.get_num_kleene() << ::std::endl;
		
		simplified_final_re->destroy();
	}

#if HAT_DEBUG__LEVEL__ >= 2
	TEST_MEMORY_BALANCE_EXIT;
	TEST_MEMORY_LOG_EXIT;
#endif

	return 0;
}

HAT_NAMESPACE_END;


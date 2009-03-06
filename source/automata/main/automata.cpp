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

/*! \file automata/main/automata.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:04:32 CET 2009
*/

#include <automata/main/automata.hpp>
#include <automata/config/annotations.hpp>
#include <cerrno>
#include <diagnostics/basic_exceptions/parse_error.hpp>
#include <diagnostics/basic_exceptions/violated_invariance.hpp>
#include <nfa_mmap.h>
#include <automata/regexp/regexp_index.hpp>
#include <automata/regexp/atomic_regexp.hpp>
#include <automata/regexp/alternative_regexp.hpp>
#include <automata/regexp/concat_regexp.hpp>
#include <automata/regexp/kleene_regexp.hpp>
#include <automata/cursors/state_degree_cursor.hpp>
#include <automata/cursors/nfa_mmap_backedge.hpp>
#include <automata/regexp/simplify_visitor.hpp>
#include <automata/regexp/statistics_visitor.hpp>

#if AUTOMATA_DEBUG__LEVEL__ >= 2
#	include <diagnostics/memory.hpp>
#endif

/* parser */
#include <FlexLexer.h>

extern int yyparse( yyFlexLexer *, ::astl::NFA_mmap< ::astl::ASCII> &);
// extern int yydebug;
/* end parser */

AUTOMATA_NAMESPACE_BEGIN;

int main(int argc, char * argv[])
{
	AUTOMATA_AUDIT_PROCEDURE_GUARD( "" );

#if AUTOMATA_DEBUG__LEVEL__ >= 2
	// as long as the cache is not used, memory must be balanced here
	TEST_MEMORY_LOG_ENTER;
	TEST_MEMORY_BALANCE_ENTER(::diagnostics::TYPE_FAILED_ASSERTION);
#endif
  
	int verbose(0);
	int strategy(-1);
	int option(-1);
#ifdef AUTOMATA_HAVE_GETOPT_H
	int opt_index(0);
#endif

#define STRATEGY_0A 1
#define STRATEGY_0B 2
	typedef ::std::map< ::std::string, ::std::pair< const char*, int > > strategy_map_t;
	strategy_map_t strategies;
	strategies.insert(::std::make_pair("0A", ::std::make_pair(
					"offline state sorting by in-degree * out-degree",
					STRATEGY_0A)));
	strategies.insert(::std::make_pair("0B", ::std::make_pair(
					"state sorting by in-degree * out-degree with online updates",
					STRATEGY_0B)));

	while( ( option = 
#ifdef AUTOMATA_HAVE_GETOPT_H
				getopt_long( argc, argv, "hvVs::", long_options, &opt_index )
#else
				getopt( argc, argv, "hvVs::" )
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
			case 's':
				if( ! optarg )
				{
					::std::cerr << "Available strategies:" << ::std::endl;
					for (strategy_map_t::const_iterator iter(strategies.begin()); iter != strategies.end(); ++iter)
						::std::cerr << "\t" << iter->first << "\t  " << iter->second.first << ::std::endl;
					::std::cerr << ::std::endl;
					return 0;
				} else {
					strategy_map_t::const_iterator entry(strategies.find(::std::string(optarg)));
					if(strategies.end() == entry) {
						::std::cerr << "No such strategy as " << optarg << ::std::endl;
						return 1;
					}
					else
						strategy = entry->second.second;
				}
				break;
			default:
				::std::cerr << "Unknown option -- try " << argv[ 0 ] << " -h" <<
					::std::endl;
				return 1;
		}
	}

	if (-1 == strategy) {
		USAGE;
		return 0;
	}

	// the automaton that will be read from stdin
	::astl::NFA_mmap< ::astl::ASCII> nfa;
	try
	{
		// new lexer
		yyFlexLexer lexer;
		// set the stream as the input to the parser
		lexer.switch_streams(&(::std::cin), &(::std::cerr));
		// parse the input
		int parse_error( 0 );
		// reset errno, readline for some reason sets this to EINVAL
		errno = 0;
		// yyparse returns 0 iff there was no error
		parse_error = yyparse(&lexer, nfa);
		// yyerror is defined such as to throw an exception in case of
		// errors
		AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, 0 == parse_error);
	}
	catch( ::diagnostics::Parse_Error const& e )
	{
		::std::cerr << e.what() << ::std::endl;
		return 1;
	}

	
	Regexp_Index ri;
	NFA_Mmap_Backedge< Regexp_Index > re_nfa;
	::std::set<char> input_alphabet;

	{
		// convert the automaton to an automaton over regular expressions
		typedef ::astl::transition_cursor< ::astl::NFA_mmap< ::astl::ASCII> > transition_cursor_t;
		typedef ::astl::stack_cursor< transition_cursor_t > stack_cursor_t;
		transition_cursor_t tc(nfa, 1);
		tc.first();
		stack_cursor_t sc(tc);
		::astl::dfirst_cursor< stack_cursor_t,
			::astl::set_marker< ::astl::NFA_mmap< ::astl::ASCII>::state_type > >  first(sc), last;
		// our parser guarantees that the initial state is 1 and the (only)
		// final state is 2
		re_nfa.initial().insert(re_nfa.new_state());
		re_nfa.final(re_nfa.new_state()) = 1;
		while (first != last) {
			do {
				while (re_nfa.state_count() < first.src() ||
						re_nfa.state_count() < first.aim()) re_nfa.new_state();
				AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, !first.aim_final() || first.aim() == 2);
				Regexp * re(0);
				if (0==first.letter()) re = Epsilon::Factory::instance().create();
				else {
					input_alphabet.insert(first.letter());
					re = Atomic_Regexp<char>::Factory::instance().create(first.letter());
				}
				re_nfa.set_trans(first.src(), ri.to_index(re), first.aim());
			} while (first.forward());

			while (!first.forward());
		}
	}

	::std::cout << "#States: " << re_nfa.state_count() << ::std::endl;
	::std::cout << "Alphabet size: " << input_alphabet.size() << ::std::endl;
	::std::cout << "#Transitions: " << re_nfa.trans_count() << ::std::endl;

	if (verbose > 0) {
		// print the automaton that we read
		typedef ::astl::transition_cursor< NFA_Mmap_Backedge< Regexp_Index > > transition_cursor_t;
		typedef ::astl::stack_cursor< transition_cursor_t > stack_cursor_t;
		transition_cursor_t tc(re_nfa, 1);
		tc.first();
		stack_cursor_t sc(tc);
		::astl::dfirst_cursor< stack_cursor_t,
			::astl::set_marker< NFA_Mmap_Backedge< Regexp_Index >::state_type > >  first(sc), last;
		while (first != last) {
			do {
				if (1==first.src()) ::std::cout << 'I';
				else ::std::cout << (first.src() - 3);
				::std::cout << "-" << *(ri.to_regexp(first.letter())) << "->";
				if (first.aim_final()) ::std::cout << 'F';
				else ::std::cout << (first.aim() - 3);
				::std::cout << ::std::endl;
			} while (first.forward());

			while (!first.forward());
		}
	}

	{
		// R_{ijk}
		// add an emptyset transition to make sure there is at least one
		// transition from the initial to the final state
		re_nfa.set_trans(1, ri.to_index( Emptyset::Factory::instance().create()), 2);
		
		State_Degree_Cursor_Interface< NFA_Mmap_Backedge< Regexp_Index > > * sdc(0);
		switch (strategy) {
			case STRATEGY_0A: 
				sdc = new State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, false >(re_nfa);
				break;
			case STRATEGY_0B:
				sdc = new State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, true >(re_nfa);
				break;
			default:
				AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, false);
				return 1;
		}
		do {
			// skip initial and final state
			if (1==sdc->src() || re_nfa.final(sdc->src())) continue;

			NFA_Mmap_Backedge< Regexp_Index >::edges_type in_edges(re_nfa.delta2_backwards(sdc->src()));
			NFA_Mmap_Backedge< Regexp_Index >::edges_type out_edges(re_nfa.delta2(sdc->src()));
			// identify local loops
			Regexp * loop_re( Epsilon::Factory::instance().create() );
			for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(in_edges.begin());
					iter != in_edges.end(); ) {
				if (iter->second == sdc->src()) {
					loop_re = Alternative_Regexp::Factory::instance().create(loop_re, ri.to_regexp(iter->first));
					NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter_bak(iter);
					++iter;
					re_nfa.del_trans(iter_bak->second, iter_bak->first, iter_bak->second);
					sdc->del_trans(iter_bak->second, iter_bak->second);
				} else {
					++iter;
				}
			}
			// no outgoing edges anymore?
			if (out_edges.empty()) {
				loop_re->destroy();
				for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(in_edges.begin());
						iter != in_edges.end(); ) {
					NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter_bak(iter);
					++iter;
					re_nfa.del_trans(iter_bak->second, iter_bak->first, sdc->src());
					sdc->del_trans(iter_bak->second, sdc->src());
				}
				re_nfa.del_state(sdc->src());
				continue;
			}
			
			loop_re = Kleene_Regexp::Factory::instance().create(loop_re);
			loop_re->incr_ref_count(); // make sure loop_re does not get destroyed when destroying in_edge_re
			// no local loops, do forall inedges, forall outedges
			for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(in_edges.begin());
					iter != in_edges.end(); ) {
				Regexp * in_edge_re( Concat_Regexp::Factory::instance().create(
							ri.to_regexp(iter->first), loop_re));
				in_edge_re->incr_ref_count(); // make sure in_edge_re does not get destroyed by simplifications
				for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter2(out_edges.begin());
						iter2 != out_edges.end(); ) {
					Regexp * edge_r( Concat_Regexp::Factory::instance().create(
								in_edge_re, ri.to_regexp(iter2->first)));
					Simplify_Visitor v;
					do {
						v.reset();
						edge_r->accept(&v);
						edge_r = v.swap(edge_r);
					} while (v.has_simplifications());
					re_nfa.set_trans(iter->second, ri.to_index(edge_r), iter2->second);
					sdc->add_trans(iter->second, iter2->second);
					NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter2_bak(iter2);
					++iter2;
					re_nfa.del_trans(sdc->src(), iter2_bak->first, iter2_bak->second);
					sdc->del_trans(sdc->src(), iter2_bak->second);
				}
				NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter_bak(iter);
				++iter;
				re_nfa.del_trans(iter_bak->second, iter_bak->first, sdc->src());
				sdc->del_trans(iter_bak->second, sdc->src());
				in_edge_re->decr_ref_count();
				in_edge_re->destroy();
			}

			loop_re->decr_ref_count();
			loop_re->destroy();
			re_nfa.del_state(sdc->src());
		} while (sdc->forward());

		delete sdc;
	}

	if (verbose > 1) {
		// print the final automaton
		typedef ::astl::transition_cursor< NFA_Mmap_Backedge< Regexp_Index > > transition_cursor_t;
		typedef ::astl::stack_cursor< transition_cursor_t > stack_cursor_t;
		transition_cursor_t tc(re_nfa, 1);
		tc.first();
		stack_cursor_t sc(tc);
		::astl::dfirst_cursor< stack_cursor_t,
			::astl::set_marker< NFA_Mmap_Backedge< Regexp_Index >::state_type > >  first(sc), last;
		while (first != last) {
			do {
				if (1==first.src()) ::std::cout << 'I';
				else ::std::cout << (first.src() - 3);
				::std::cout << "-" << *(ri.to_regexp(first.letter())) << "->";
				if (first.aim_final()) ::std::cout << 'F';
				else ::std::cout << (first.aim() - 3);
				::std::cout << ::std::endl;
			} while (first.forward());

			while (!first.forward());
		}
	}

	{
		// build the final regexp
		typedef ::astl::transition_cursor< NFA_Mmap_Backedge< Regexp_Index > > transition_cursor_t;
		typedef ::astl::stack_cursor< transition_cursor_t > stack_cursor_t;
		transition_cursor_t tc(re_nfa, 1);
		tc.first();
		stack_cursor_t sc(tc);
		::astl::dfirst_cursor< stack_cursor_t,
			::astl::set_marker< NFA_Mmap_Backedge< Regexp_Index >::state_type > >  first(sc), last;
		Regexp * final_re(0);
		while (first != last) {
			do {
				if (!final_re) final_re = ri.to_regexp(first.letter());
				else final_re =
					Alternative_Regexp::Factory::instance().create(final_re,
							ri.to_regexp(first.letter()));
			} while (first.forward());

			while (!first.forward());
		}
		
		Simplify_Visitor v;
		final_re->accept(&v);
		Regexp * simplified_final_re(v.swap(0));
		while (v.has_simplifications()) {
			v.reset();
			simplified_final_re->accept(&v);
			simplified_final_re = v.swap(simplified_final_re);
		}

		::std::cout << "Regular expression: " << *simplified_final_re << ::std::endl;
		Statistics_Visitor stat;
		simplified_final_re->accept(&stat);
		::std::cout << "Letters: " << stat.get_num_letters() << ::std::endl;
		::std::cout << "Concatenations: " << stat.get_num_concat() << ::std::endl;
		::std::cout << "Alternatives: " << stat.get_num_alternatives() << ::std::endl;
		::std::cout << "Kleene stars: " << stat.get_num_kleene() << ::std::endl;
		
		simplified_final_re->destroy();
	}

#if AUTOMATA_DEBUG__LEVEL__ >= 2
	TEST_MEMORY_BALANCE_EXIT;
	TEST_MEMORY_LOG_EXIT;
#endif

	return 0;
}

AUTOMATA_NAMESPACE_END;


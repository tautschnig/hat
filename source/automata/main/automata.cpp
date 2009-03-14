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

#include <automata/cursors/nfa_mmap_backedge.hpp>

#include <automata/regexp/regexp_index.hpp>
#include <automata/regexp/atomic_regexp.hpp>
#include <automata/regexp/alternative_regexp.hpp>
#include <automata/regexp/concat_regexp.hpp>
#include <automata/regexp/kleene_regexp.hpp>

#include <automata/regexp/simplify_visitor.hpp>
#include <automata/regexp/statistics_visitor.hpp>

#include <automata/cursors/state_degree_cursor.hpp>
#include <automata/cursors/delgado_morais.hpp>
#include <automata/cursors/independent_set_cursor.hpp>
#include <automata/cursors/balanced_3_separator_cursor.hpp>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/parse_error.hpp>
#  define PARSE_ERR_EXCEP ::diagnostics::Parse_Error
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#else
#  include <string>
#  define PARSE_ERR_EXCEP ::std::string
#endif

#if AUTOMATA_DEBUG__LEVEL__ >= 2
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
	bool simplify(true);
	bool re_parser(false);
	bool print_re(false);
	int option(-1);
  	::std::ifstream * ifile(0);
#ifdef AUTOMATA_HAVE_GETOPT_H
	int opt_index(0);
#endif

#define STRATEGY_0A 1
#define STRATEGY_0B 2
#define STRATEGY_DM 3
#define STRATEGY_IS 4
#define STRATEGY_B3 5
	typedef ::std::map< ::std::string, ::std::pair< const char*, int > > strategy_map_t;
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

	while( ( option = 
#ifdef AUTOMATA_HAVE_GETOPT_H
				getopt_long( argc, argv, "hvVs::nrpf:", long_options, &opt_index )
#else
				getopt( argc, argv, "hvVs::nrpf:" )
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
			default:
				::std::cerr << "Unknown option -- try " << argv[ 0 ] << " -h" <<
					::std::endl;
				delete ifile;
				return 1;
		}
	}

	if (-1 == strategy) {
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
		AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, 0 == parse_error);
	}
	catch( PARSE_ERR_EXCEP const& e )
	{
#if AUTOMATA_DEBUG__LEVEL__ > -1
		::std::cerr << e.what() << ::std::endl;
#else
		::std::cerr << e << ::std::endl;
#endif
		delete ifile;
		return 1;
	}

	Regexp_Index ri;
	NFA_Mmap_Backedge< Regexp_Index > re_nfa;
	::std::set<char> input_alphabet;

	{
		// convert the automaton to an automaton over regular expressions
		// our parser guarantees that the initial state is 1 and the (only)
		// final state is 2
		re_nfa.initial().insert(re_nfa.new_state());
		re_nfa.final(re_nfa.new_state()) = 1;
		for (::astl::NFA_mmap< ::astl::ASCII >::const_iterator iter(nfa.begin());
				iter != nfa.end(); ++iter) {
			while (re_nfa.state_count() < *iter) re_nfa.new_state();
			::astl::NFA_mmap< ::astl::ASCII >::edges_type out_edges(nfa.delta2(*iter));
			for (::astl::NFA_mmap< ::astl::ASCII >::edges_type::const_iterator out_iter(out_edges.begin());
					out_iter != out_edges.end(); ++out_iter) {
				while (re_nfa.state_count() < out_iter->second) re_nfa.new_state();

				AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, !first.aim_final() || first.aim() == 2);
				Regexp * re(0);
				if (0==out_iter->first) re = Epsilon::Factory::instance().create();
				else {
					input_alphabet.insert(out_iter->first);
					re = Atomic_Regexp<char>::Factory::instance().create(out_iter->first);
				}
				////////// check for multiple src-aim edges and replace them by
				////////// a single regexp
				::std::set<Regexp *, Regexp_Lt_Compare> alt_candidates;
				NFA_Mmap_Backedge< Regexp_Index >::edges_type alt_edges(re_nfa.delta2(*iter));
				for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator alt_iter(alt_edges.begin());
						alt_iter != alt_edges.end(); ) {
					if (alt_iter->second != out_iter->second) { ++alt_iter; continue; }
					alt_candidates.insert(ri.to_regexp(alt_iter->first));
					NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator alt_iter_bak(alt_iter);
					++alt_iter;
					re_nfa.del_trans(*iter, alt_iter_bak->first, alt_iter_bak->second);
				}
				if (!alt_candidates.empty()) {
					alt_candidates.insert(re);
					Regexp * edge_r(Alternative_Regexp::Factory::instance().create(alt_candidates));
					re_nfa.set_trans(*iter, ri.to_index(edge_r), out_iter->second);
				} else {
					re_nfa.set_trans(*iter, ri.to_index(re), out_iter->second);
				}
			}
		}
	}

	::std::cout << "#States: " << re_nfa.state_count() << ::std::endl;
	::std::cout << "Alphabet size: " << input_alphabet.size() << ::std::endl;
	::std::cout << "#Transitions: " << re_nfa.trans_count() << ::std::endl;

	if (verbose > 1) {
		// print the automaton that we read
		for (NFA_Mmap_Backedge< Regexp_Index >::const_iterator iter(re_nfa.begin());
				iter != re_nfa.end(); ++iter) {
			NFA_Mmap_Backedge< Regexp_Index >::edges_type out_edges(re_nfa.delta2(*iter));
			for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator out_iter(out_edges.begin());
					out_iter != out_edges.end(); ++out_iter) {
				if (1==*iter) ::std::cout << 'I';
				else ::std::cout << (*iter - 3);
				::std::cout << "-" << *(ri.to_regexp(out_iter->first)) << "->";
				if (2==out_iter->second) ::std::cout << 'F';
				else ::std::cout << (out_iter->second - 3);
				::std::cout << ::std::endl;
				
			}
		}
	}

	{
		// R_{ijk}
		// add an emptyset transition to make sure there is at least one
		// transition from the initial to the final state
		re_nfa.set_trans(1, ri.to_index(Emptyset::Factory::instance().create()), 2);
		
		State_Elimination_Cursor< NFA_Mmap_Backedge< Regexp_Index > > * sdc(0);
		switch (strategy) {
			case STRATEGY_0A: 
				sdc = new State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, false >(re_nfa);
				break;
			case STRATEGY_0B:
				sdc = new State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, true >(re_nfa);
				break;
			case STRATEGY_DM:
				sdc = new Delgado_Morais< NFA_Mmap_Backedge< Regexp_Index > >(re_nfa, ri);
				break;
			case STRATEGY_IS:
				sdc = new Independent_Set_Cursor< NFA_Mmap_Backedge< Regexp_Index > >(re_nfa);
				break;
			case STRATEGY_B3:
				sdc = new Balanced_3_Separator_Cursor< NFA_Mmap_Backedge< Regexp_Index > >(re_nfa, ri);
				break;
			default:
				AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, false);
				return 1;
		}
		do {
			// skip initial and final state
			if (1==sdc->src() || re_nfa.final(sdc->src())) continue;
			
			(verbose) && ::std::cerr << "Eliminating state " << sdc->src() << " (" << (re_nfa.state_count() - 2) << " states left)" << ::std::endl;

			NFA_Mmap_Backedge< Regexp_Index >::edges_type in_edges(re_nfa.delta2_backwards(sdc->src()));
			NFA_Mmap_Backedge< Regexp_Index >::edges_type out_edges(re_nfa.delta2(sdc->src()));
			// identify local loops
			::std::set<Regexp *, Regexp_Lt_Compare> candidates;
			candidates.insert(Emptyset::Factory::instance().create());
			for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(in_edges.begin());
					iter != in_edges.end(); ) {
				if (iter->second == sdc->src()) {
					candidates.insert(ri.to_regexp(iter->first));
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

			Regexp * loop_re_stared = Kleene_Regexp::Factory::instance().create(
					Alternative_Regexp::Factory::instance().create(candidates));
			if (simplify) {
				Simplify_Visitor v;
				do {
					v.reset();
					loop_re_stared->accept(&v);
					loop_re_stared = v.swap(v.has_simplifications()?loop_re_stared:0);
				} while (v.has_simplifications());
			}
			loop_re_stared->incr_ref_count(); // make sure loop_re does not get destroyed when destroying in_edge_re
			// no local loops, do forall inedges, forall outedges
			for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(in_edges.begin());
					iter != in_edges.end(); ) {
				Regexp * in_edge_re( Concat_Regexp::Factory::instance().create(
							ri.to_regexp(iter->first), loop_re_stared));
				/*if (simplify) {
					//::std::cerr << "Simplify: " << *in_edge_re << ::std::flush;
					Simplify_Visitor v;
					do {
						v.reset();
						in_edge_re->accept(&v);
						in_edge_re = v.swap(v.has_simplifications()?in_edge_re:0);
						//::std::cerr << " -> " << *in_edge_re << ::std::flush;
					} while (v.has_simplifications());
					//::std::cerr << ::std::endl;
				}*/
				in_edge_re->incr_ref_count(); // make sure in_edge_re does not get destroyed by simplifications
				for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter2(out_edges.begin());
						iter2 != out_edges.end(); ++iter2) {
					// first find all edges from iter->second to iter2->second
					::std::set<Regexp *, Regexp_Lt_Compare> alt_candidates;
					NFA_Mmap_Backedge< Regexp_Index >::edges_type alt_edges(re_nfa.delta2(iter->second));
					for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter3(alt_edges.begin());
							iter3 != alt_edges.end(); ) {
						if (iter3->second != iter2->second) { ++iter3; continue; }
						alt_candidates.insert(ri.to_regexp(iter3->first));
						NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter3_bak(iter3);
						++iter3;
						re_nfa.del_trans(iter->second, iter3_bak->first, iter3_bak->second);
						sdc->del_trans(iter->second, iter3_bak->second);
					}
					alt_candidates.insert(Concat_Regexp::Factory::instance().create(
								in_edge_re, ri.to_regexp(iter2->first)));
					Regexp * edge_r(Alternative_Regexp::Factory::instance().create(alt_candidates));
					/*if (simplify) {
						//::std::cerr << "Simplify: " << *edge_r << ::std::flush;
						Simplify_Visitor v;
						do {
							v.reset();
							edge_r->accept(&v);
							edge_r = v.swap(v.has_simplifications()?edge_r:0);
							//::std::cerr << " -> " << *edge_r << ::std::flush;
						} while (v.has_simplifications());
						//::std::cerr << ::std::endl;
					}*/
					re_nfa.set_trans(iter->second, ri.to_index(edge_r), iter2->second);
					sdc->add_trans(iter->second, iter2->second);
				}
				
				NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter_bak(iter);
				++iter;
				
				re_nfa.del_trans(iter_bak->second, iter_bak->first, sdc->src());
				sdc->del_trans(iter_bak->second, sdc->src());
				
				in_edge_re->decr_ref_count();
				in_edge_re->destroy();

			}

			loop_re_stared->decr_ref_count();
			loop_re_stared->destroy();
			for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(out_edges.begin());
					iter != out_edges.end(); ) {
				NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter_bak(iter);
				++iter;
				re_nfa.del_trans(sdc->src(), iter_bak->first, iter_bak->second);
				sdc->del_trans(sdc->src(), iter_bak->second);
			}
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
		AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, 1 == re_nfa.trans_count());
		AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, 1 == re_nfa.delta2(1).size());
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

#if AUTOMATA_DEBUG__LEVEL__ >= 2
	TEST_MEMORY_BALANCE_EXIT;
	TEST_MEMORY_LOG_EXIT;
#endif

	return 0;
}

AUTOMATA_NAMESPACE_END;


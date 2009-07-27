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

/*! \file automata/main/full_loop.t.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 16 16:17:05 CET 2009
*/

#include <diagnostics/unittest.hpp>
#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/cursors/nfa_mmap_backedge.hpp>
#include <automata/main/algorithms.hpp>
#include <automata/regexp/regexp_index.hpp>
#include <automata/regexp/atomic_regexp.hpp>

#include <automata/cursors/state_degree_cursor.hpp>
#include <automata/cursors/delgado_morais.hpp>
#include <automata/cursors/independent_set_cursor.hpp>
#include <automata/cursors/balanced_3_separator_cursor.hpp>
#include <automata/cursors/random_cursor.hpp>

#include <automata/regexp/simplify_visitor.hpp>
#include <astl/include/set_operation.h>
#include <astl/include/determinize.h>
#include <astl/include/stream.h>
#include <astl/include/minimize.h>
#include <astl/include/dfa_map.h>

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

#define TEST_COMPONENT_NAME Full_Loop
#define TEST_COMPONENT_NAMESPACE automata

AUTOMATA_NAMESPACE_BEGIN;

/** @cond */
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
/** @endcond */
using namespace ::diagnostics::unittest;

template <typename Cursor>
void check_consistency(char const * fname) {
	// the automaton that will be read from stdin
	::astl::NFA_mmap< ::astl::ASCII> nfa;
	{
		::std::ifstream ifile(fname);
		// reset errno, readline for some reason sets this to EINVAL
		errno = 0;
		// new lexer
		yyFlexLexer lexer;
		// set the stream as the input to the parser
		lexer.switch_streams(&ifile, &(::std::cerr));
		// yyparse returns 0 iff there was no error
		TEST_ASSERT(0 == yyparse(&lexer, nfa));
	}
	// create NFA over regular expressions
	Regexp_Index ri;
	NFA_Mmap_Backedge< Regexp_Index > re_nfa;
	NFA_To_RE_NFA conversion(nfa, re_nfa, ri);
	conversion.convert(true); // true: merge i -a-> j, i -b-> j as i -(a+b)-> j
	// apply R_ijk
	re_nfa.set_trans(1, ri.to_index(Emptyset::Factory::instance().create()), 2);
	Cursor sdc(re_nfa, ri);
	Rijk r(re_nfa, ri, sdc);
	r.rijk(true, false);
	// finalize
	TEST_ASSERT(1 == re_nfa.trans_count());
	TEST_ASSERT(1 == re_nfa.delta2(1).size());
	Regexp * final_re(ri.to_regexp(re_nfa.delta2(1).begin()->first));
	// simplify final regular exp
	Simplify_Visitor v;
	final_re->accept(&v);
	Regexp * simplified_final_re(v.swap(0));
	while (v.has_simplifications()) {
		v.reset();
		simplified_final_re->accept(&v);
		simplified_final_re = v.swap(v.has_simplifications()?simplified_final_re:0);
	}
	
	// the automaton that will be read from the RE
	::astl::NFA_mmap< ::astl::ASCII> nfa2;
	{
		// turn the RE into an automaton
		::std::ostringstream os;
		os << *simplified_final_re;
		// os << ".\\epsilon"; -> ok
		// os << ".a"; -> not ok
		::std::istringstream is(os.str());
		// reset errno, readline for some reason sets this to EINVAL
		errno = 0;
		// new lexer
		REFlexLexer lexer;
		// set the stream as the input to the parser
		lexer.switch_streams(&is, &(::std::cerr));
		// yyparse returns 0 iff there was no error
		TEST_ASSERT(0 == REparse(&lexer, nfa2));
	}

	// prepare for comparing the automata: determinization cursors with
	// epsilon-skip, take symmetric difference of these
	::astl::DFA_map< ::astl::ASCII > det, min_det;
	det.initial(clone(det, ::astl::dfirst_markc(
				::astl::async_forwarddc(nfa, 0))));
	::astl::brzozowski(det, min_det);
	
	::astl::DFA_map< ::astl::ASCII > det2, min_det2;
	det2.initial(clone(det2, ::astl::dfirst_markc(
				::astl::async_forwarddc(nfa2, 0))));
	::astl::brzozowski(det2, min_det2);
	
	/*
	Automaton_Printer< ::astl::NFA_mmap< ::astl::ASCII > > p(nfa);
	::std::cerr << p << ::std::endl;
	::astl::dump(::std::cerr, ::astl::dfirst_markc(min_det));
	::std::cerr << ::std::endl;
	::astl::dump(::std::cerr, ::astl::dfirst_markc(min_det2));
	::std::cerr << ::std::endl;
	::astl::dump(::std::cerr, ::astl::dfirst_markc(
				::astl::sym_diffc(::astl::forwardc(min_det),
					::astl::forwardc(min_det2))));
					*/
	::astl::DFA_map< ::astl::ASCII > final_diff, min_final_diff;
	final_diff.initial(clone(final_diff, ::astl::dfirst_markc(
				::astl::sym_diffc(::astl::forwardc(min_det),
					::astl::forwardc(min_det2)))));
	::astl::brzozowski(final_diff, min_final_diff);
	TEST_ASSERT_RELATION(0, ==, min_final_diff.state_count());
}

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the 0A state elimination approach
 *
 */
void test_0A( Test_Data & data )
{
	check_consistency<State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, false > >("test/aut1");
	check_consistency<State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, false > >("test/Min(POI_4[1,20]).txt");
}

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the 0B state elimination approach
 *
 */
void test_0B( Test_Data & data )
{
	check_consistency<State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, true > >("test/aut1");
	check_consistency<State_Degree_Cursor< NFA_Mmap_Backedge< Regexp_Index >, true > >("test/Min(POI_4[1,20]).txt");
}

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the DM state elimination approach
 *
 */
void test_DM( Test_Data & data )
{
	check_consistency<Delgado_Morais< NFA_Mmap_Backedge< Regexp_Index > > >("test/aut1");
	check_consistency<Delgado_Morais< NFA_Mmap_Backedge< Regexp_Index > > >("test/Min(POI_4[1,20]).txt");
}

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the IS state elimination approach
 *
 */
void test_IS( Test_Data & data )
{
	check_consistency<Independent_Set_Cursor< NFA_Mmap_Backedge< Regexp_Index > > >("test/aut1");
	check_consistency<Independent_Set_Cursor< NFA_Mmap_Backedge< Regexp_Index > > >("test/Min(POI_4[1,20]).txt");
}

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the B3 state elimination approach
 *
 */
void test_B3( Test_Data & data )
{
	check_consistency<Balanced_3_Separator_Cursor< NFA_Mmap_Backedge< Regexp_Index > > >("test/aut1");
	check_consistency<Balanced_3_Separator_Cursor< NFA_Mmap_Backedge< Regexp_Index > > >("test/Min(POI_4[1,20]).txt");
	//takes too long to minimize
	//check_consistency<Balanced_3_Separator_Cursor< NFA_Mmap_Backedge< Regexp_Index > > >("test/10_10_430.aut");
}

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the RA state elimination approach
 *
 */
void test_RA( Test_Data & data )
{
	check_consistency<Random_Cursor< NFA_Mmap_Backedge< Regexp_Index > > >("test/aut1");
	check_consistency<Random_Cursor< NFA_Mmap_Backedge< Regexp_Index > > >("test/Min(POI_4[1,20]).txt");
}

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the IS state elimination approach with DM weights
 *
 */
void test_I2( Test_Data & data )
{
	check_consistency<Independent_Set_With_DM_Cursor< NFA_Mmap_Backedge< Regexp_Index > > >("test/aut1");
	check_consistency<Independent_Set_With_DM_Cursor< NFA_Mmap_Backedge< Regexp_Index > > >("test/Min(POI_4[1,20]).txt");
}

/** @cond */
TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
/** @endcond */

AUTOMATA_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE( &test_0A, LEVEL_PROD );
TEST_NORMAL_CASE( &test_0B, LEVEL_PROD );
TEST_NORMAL_CASE( &test_DM, LEVEL_PROD );
TEST_NORMAL_CASE( &test_IS, LEVEL_PROD );
TEST_NORMAL_CASE( &test_B3, LEVEL_PROD );
TEST_NORMAL_CASE( &test_RA, LEVEL_PROD );
TEST_NORMAL_CASE( &test_I2, LEVEL_PROD );
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;


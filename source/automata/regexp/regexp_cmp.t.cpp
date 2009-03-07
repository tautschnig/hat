//* -*- Mode: C++; tab-width: 4 -*- */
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

/*! \file automata/regexp/regexp_cmp.t.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:11:18 CET 2009
*/

#include <diagnostics/unittest.hpp>
#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/regexp/regexp_leq_visitor.hpp>
#include <automata/regexp/regexp_lt_visitor.hpp>

#define TEST_COMPONENT_NAME Regexp_Cmp
#define TEST_COMPONENT_NAMESPACE automata

AUTOMATA_NAMESPACE_BEGIN;

/** @cond */
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
/** @endcond */
using namespace ::diagnostics::unittest;

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the comparison function
 *
 */
void test_comparison( Test_Data & data )
{
	::automata::Atomic_Regexp<char>::Factory & atfactory(::automata::Atomic_Regexp<char>::Factory::instance());
	::automata::Alternative_Regexp::Factory & alfactory(::automata::Alternative_Regexp::Factory::instance());
	::automata::Concat_Regexp::Factory & confactory(::automata::Concat_Regexp::Factory::instance());
	::automata::Kleene_Regexp::Factory & klfactory(::automata::Kleene_Regexp::Factory::instance());
	::automata::Atomic_Regexp_Interface * a(atfactory.create('a'));
	::automata::Atomic_Regexp_Interface * b(atfactory.create('b'));
	::automata::Concat_Regexp * a_b(confactory.create(a, b));
	::automata::Concat_Regexp * a_b2(confactory.create(a, b));

	Regexp_Leq_Visitor leq;
	TEST_ASSERT(leq(a, b));
	TEST_ASSERT(!leq(a_b, a));
	TEST_ASSERT(leq(a_b, a_b2));
	TEST_ASSERT(leq(a_b2, a_b));

	::automata::Alternative_Regexp * aORb(alfactory.create(a, b));

	TEST_ASSERT(*aORb <= *a_b);
	
	::automata::Kleene_Regexp * aSTAR(klfactory.create(a));

	TEST_ASSERT(*aORb <= *aSTAR);

	::automata::Atomic_Regexp_Interface * c(atfactory.create('c'));
	::automata::Concat_Regexp * b_c(confactory.create(b, c));
	::automata::Kleene_Regexp * bSTAR(klfactory.create(b));
	::automata::Concat_Regexp * a_bSTAR(confactory.create(a, bSTAR));

	TEST_ASSERT(*a_bSTAR <= *b_c);
	TEST_ASSERT(!(*b_c <= *a_bSTAR));

	Regexp_Lt_Visitor lt;
	TEST_ASSERT(!lt(a, a));
	TEST_ASSERT(!lt(a_b, a_b2));
}


/** @cond */
TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
/** @endcond */

AUTOMATA_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE( &test_comparison, LEVEL_PROD );
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;


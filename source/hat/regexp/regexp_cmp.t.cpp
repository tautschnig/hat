//* -*- Mode: C++; tab-width: 4 -*- */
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

/*! \file hat/regexp/regexp_cmp.t.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:11:18 CET 2009
*/

#include <diagnostics/unittest.hpp>
#include <hat/config/config.hpp>
#include <hat/config/annotations.hpp>

#include <hat/regexp/regexp_leq_visitor.hpp>
#include <hat/regexp/regexp_lt_visitor.hpp>

#define TEST_COMPONENT_NAME Regexp_Cmp
#define TEST_COMPONENT_NAMESPACE hat

HAT_NAMESPACE_BEGIN;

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
	::hat::Atomic_Regexp<char>::Factory & atfactory(::hat::Atomic_Regexp<char>::Factory::instance());
	::hat::Alternative_Regexp::Factory & alfactory(::hat::Alternative_Regexp::Factory::instance());
	::hat::Concat_Regexp::Factory & confactory(::hat::Concat_Regexp::Factory::instance());
	::hat::Kleene_Regexp::Factory & klfactory(::hat::Kleene_Regexp::Factory::instance());
	::hat::Atomic_Regexp_Interface * a(atfactory.create('a'));
	::hat::Atomic_Regexp_Interface * b(atfactory.create('b'));
	::hat::Concat_Regexp * a_b(confactory.create(a, b));
	::hat::Concat_Regexp * a_b2(confactory.create(a, b));

	Regexp_Leq_Visitor leq;
	TEST_ASSERT(leq(a, b));
	TEST_ASSERT(!leq(a_b, a));
	TEST_ASSERT(leq(a_b, a_b2));
	TEST_ASSERT(leq(a_b2, a_b));

	::hat::Alternative_Regexp * aORb(alfactory.create(a, b));

	TEST_ASSERT(*aORb <= *a_b);
	
	::hat::Kleene_Regexp * aSTAR(klfactory.create(a));

	TEST_ASSERT(*aORb <= *aSTAR);

	::hat::Atomic_Regexp_Interface * c(atfactory.create('c'));
	::hat::Concat_Regexp * b_c(confactory.create(b, c));
	::hat::Kleene_Regexp * bSTAR(klfactory.create(b));
	::hat::Concat_Regexp * a_bSTAR(confactory.create(a, bSTAR));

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

HAT_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE( &test_comparison, LEVEL_PROD );
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;


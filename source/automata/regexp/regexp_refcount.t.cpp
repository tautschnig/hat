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

/*! \file automata/regexp/regexp_refcount.t.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:11:47 CET 2009
*/

#include <diagnostics/unittest.hpp>
#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/regexp/atomic_regexp.hpp>
#include <automata/regexp/alternative_regexp.hpp>
#include <automata/regexp/concat_regexp.hpp>
#include <automata/regexp/kleene_regexp.hpp>

#define TEST_COMPONENT_NAME Regexp_Refcount
#define TEST_COMPONENT_NAMESPACE automata

AUTOMATA_NAMESPACE_BEGIN;

/** @cond */
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
/** @endcond */
using namespace ::diagnostics::unittest;

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the regexp refcounting consistency
 *
 */
void test_refcount( Test_Data & data )
{
	::automata::Atomic_Regexp<char>::Factory & atfactory(::automata::Atomic_Regexp<char>::Factory::instance());
	::automata::Alternative_Regexp::Factory & alfactory(::automata::Alternative_Regexp::Factory::instance());
	//::automata::Concat_Regexp::Factory & confactory(::automata::Concat_Regexp::Factory::instance());
	::automata::Kleene_Regexp::Factory & klfactory(::automata::Kleene_Regexp::Factory::instance());
	
	::automata::Atomic_Regexp_Interface * a(atfactory.create('a'));
	::automata::Atomic_Regexp_Interface * b(atfactory.create('b'));
	
	::automata::Kleene_Regexp * aSTAR(klfactory.create(a));
	
	::automata::Alternative_Regexp * aSTARORb(alfactory.create(aSTAR, b));

	TEST_ASSERT(!aSTAR->destroy());
	::automata::Kleene_Regexp * bSTAR(klfactory.create(b));
	::automata::Alternative_Regexp * bSTARORb(alfactory.create(bSTAR, b));
	TEST_ASSERT(!(bSTARORb <= aSTARORb));
}


/** @cond */
TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
/** @endcond */

AUTOMATA_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE( &test_refcount, LEVEL_PROD );
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;


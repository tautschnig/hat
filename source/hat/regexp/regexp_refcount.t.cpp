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

/*! \file hat/regexp/regexp_refcount.t.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:11:47 CET 2009
*/

#include <diagnostics/unittest.hpp>
#include <hat/config/config.hpp>
#include <hat/config/annotations.hpp>

#include <hat/regexp/atomic_regexp.hpp>
#include <hat/regexp/alternative_regexp.hpp>
#include <hat/regexp/concat_regexp.hpp>
#include <hat/regexp/kleene_regexp.hpp>

#define TEST_COMPONENT_NAME Regexp_Refcount
#define TEST_COMPONENT_NAMESPACE hat

HAT_NAMESPACE_BEGIN;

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
	::hat::Atomic_Regexp<char>::Factory & atfactory(::hat::Atomic_Regexp<char>::Factory::instance());
	::hat::Alternative_Regexp::Factory & alfactory(::hat::Alternative_Regexp::Factory::instance());
	//::hat::Concat_Regexp::Factory & confactory(::hat::Concat_Regexp::Factory::instance());
	::hat::Kleene_Regexp::Factory & klfactory(::hat::Kleene_Regexp::Factory::instance());
	
	::hat::Atomic_Regexp_Interface * a(atfactory.create('a'));
	::hat::Atomic_Regexp_Interface * b(atfactory.create('b'));
	
	::hat::Kleene_Regexp * aSTAR(klfactory.create(a));
	
	::hat::Alternative_Regexp * aSTARORb(alfactory.create(aSTAR, b));

	TEST_ASSERT(!aSTAR->destroy());
	::hat::Kleene_Regexp * bSTAR(klfactory.create(b));
	::hat::Alternative_Regexp * bSTARORb(alfactory.create(bSTAR, b));
	TEST_ASSERT(!(bSTARORb <= aSTARORb));
}


/** @cond */
TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
/** @endcond */

HAT_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE( &test_refcount, LEVEL_PROD );
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;


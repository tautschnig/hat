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

/*! \file automata/regexp/regexp_simplify.t.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:11:47 CET 2009
*/

#include <diagnostics/unittest.hpp>
#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/regexp/simplify_visitor.hpp>
#include <automata/regexp/atomic_regexp.hpp>
#include <automata/regexp/alternative_regexp.hpp>
#include <automata/regexp/concat_regexp.hpp>
#include <automata/regexp/kleene_regexp.hpp>

#define TEST_COMPONENT_NAME Regexp_Simplify
#define TEST_COMPONENT_NAMESPACE automata

AUTOMATA_NAMESPACE_BEGIN;

/** @cond */
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
/** @endcond */
using namespace ::diagnostics::unittest;

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the regexp lt comparison
 *
 */
void test_lt_operator( Test_Data & data )
{
	::automata::Atomic_Regexp<char>::Factory & atfactory(::automata::Atomic_Regexp<char>::Factory::instance());
	::automata::Kleene_Regexp::Factory & klfactory(::automata::Kleene_Regexp::Factory::instance());
	
	::automata::Atomic_Regexp_Interface * a(atfactory.create('a'));
	::automata::Atomic_Regexp_Interface * b(atfactory.create('b'));
	
	::automata::Kleene_Regexp * aSTAR(klfactory.create(a));
	::automata::Kleene_Regexp * aSTAR2(klfactory.create(a));
	
	::std::set< Regexp *, Regexp_Lt_Compare > elements;
	
	TEST_ASSERT(elements.insert(a).second);
	TEST_ASSERT(elements.insert(b).second);
	TEST_ASSERT(!elements.insert(a).second);
	
	TEST_ASSERT(elements.insert(aSTAR).second);
	TEST_ASSERT(!elements.insert(aSTAR2).second);
}

////////////////////////////////////////////////////////////////////////////////
/**
 * @test A test of the regexp simplification
 *
 */
void test_simplify( Test_Data & data )
{
	::automata::Atomic_Regexp<char>::Factory & atfactory(::automata::Atomic_Regexp<char>::Factory::instance());
	::automata::Alternative_Regexp::Factory & alfactory(::automata::Alternative_Regexp::Factory::instance());
	::automata::Concat_Regexp::Factory & confactory(::automata::Concat_Regexp::Factory::instance());
	::automata::Kleene_Regexp::Factory & klfactory(::automata::Kleene_Regexp::Factory::instance());
	
	::automata::Atomic_Regexp_Interface * a(atfactory.create('a'));
	::automata::Atomic_Regexp_Interface * b(atfactory.create('b'));
	
	::automata::Kleene_Regexp * aSTAR(klfactory.create(a));
	::automata::Kleene_Regexp * aSTARSTAR(klfactory.create(aSTAR));
	
	::automata::Kleene_Regexp * aSTAR2(klfactory.create(a));
	::automata::Alternative_Regexp * aSTARORb(alfactory.create(aSTAR2, b));
	::automata::Kleene_Regexp * aSTARORbSTAR(klfactory.create(aSTARORb));
	
	::automata::Alternative_Regexp * aORb(alfactory.create(a, b));
	::automata::Kleene_Regexp * aORbSTAR(klfactory.create(aORb));
	
	::automata::Alternative_Regexp * aORa(alfactory.create(a, a));
	
	::automata::Kleene_Regexp * aSTAR3(klfactory.create(a));
	::automata::Kleene_Regexp * bSTAR(klfactory.create(b));
	::automata::Concat_Regexp * aSTAR_bSTAR(confactory.create(aSTAR3, bSTAR));
	::automata::Kleene_Regexp * aSTAR_bSTARSTAR(klfactory.create(aSTAR_bSTAR));

	::automata::Epsilon * eps(::automata::Epsilon::Factory::instance().create());
	::automata::Alternative_Regexp * aOReps(alfactory.create(a, eps));
	::automata::Kleene_Regexp * aORepsSTAR(klfactory.create(aOReps));
	
	::automata::Emptyset * empty(::automata::Emptyset::Factory::instance().create());
	::automata::Kleene_Regexp * emptySTAR(klfactory.create(empty));

	::automata::Alternative_Regexp * aOReps2(alfactory.create(a, eps));
	::automata::Alternative_Regexp * aORaOReps(alfactory.create(a, aOReps2));
	
	::automata::Alternative_Regexp * aORa2(alfactory.create(a, a));
	::automata::Alternative_Regexp * bORaORa(alfactory.create(b, aORa2));

	::automata::Alternative_Regexp * epsORa(alfactory.create(eps, a));
	::automata::Alternative_Regexp * aORepsORa(alfactory.create(a, epsORa));
	::automata::Alternative_Regexp * bORaORepsORa(alfactory.create(b, aORepsORa));
	::automata::Alternative_Regexp * bORbORaORepsORa(alfactory.create(b, bORaORepsORa));
	::automata::Kleene_Regexp * bORbORaORepsORaSTAR(klfactory.create(bORbORaORepsORa));

	::automata::Alternative_Regexp * aORb2(alfactory.create(a, b));
	::automata::Alternative_Regexp * bORaORb(alfactory.create(b, aORb2));
	::automata::Kleene_Regexp * bORaORbSTAR(klfactory.create(bORaORb));
	::automata::Concat_Regexp * a_bORaORbSTAR(confactory.create(a, bORaORbSTAR));

	::automata::Alternative_Regexp * aORb3(alfactory.create(a, b));
	::automata::Kleene_Regexp * aORbSTAR2(klfactory.create(aORb3));
	::automata::Concat_Regexp * a_aORbSTAR(confactory.create(a, aORbSTAR2));

	::automata::Alternative_Regexp * emptyORa(alfactory.create(empty, a));

	{
		Simplify_Visitor simp;
		::std::cout << *aSTARSTAR << ::std::endl;
		TEST_ASSERT(!(*aSTARSTAR <= *aSTAR));
		aSTARSTAR->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*s <= *aSTAR);
		::std::cout << *s << ::std::endl;
		s->destroy();
	}

	{
		Simplify_Visitor simp;
		::std::cout << *aSTARORbSTAR << ::std::endl;
		TEST_ASSERT(!(*aSTARORbSTAR <= *aORbSTAR));
		aSTARORbSTAR->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*s <= *aORbSTAR);
		::std::cout << *s << ::std::endl;
		s->destroy();
	}

	{
		Simplify_Visitor simp;
		::std::cout << *aORa << ::std::endl;
		TEST_ASSERT(!(*aORa <= *a));
		aORa->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*s <= *a);
		::std::cout << *s << ::std::endl;
		s->destroy();
	}

	{
		Simplify_Visitor simp;
		::std::cout << *aSTAR_bSTARSTAR << ::std::endl;
		TEST_ASSERT(!(*aSTAR_bSTARSTAR <= *aORbSTAR));
		aSTAR_bSTARSTAR->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * intermed(simp.swap(0));
		simp.reset();
		intermed->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*s <= *aORbSTAR);
		::std::cout << *s << ::std::endl;
		intermed->destroy();
		s->destroy();
	}
	
	{
		Simplify_Visitor simp;
		::std::cout << *aORepsSTAR << ::std::endl;
		TEST_ASSERT(!(*aORepsSTAR <= *aSTAR));
		aORepsSTAR->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*s <= *aSTAR);
		::std::cout << *s << ::std::endl;
		s->destroy();
	}
	
	{
		Simplify_Visitor simp;
		::std::cout << *emptySTAR << ::std::endl;
		TEST_ASSERT(!(*emptySTAR <= *eps));
		emptySTAR->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*s <= *eps);
		::std::cout << *s << ::std::endl;
		s->destroy();
	}
	
	{
		Simplify_Visitor simp;
		::std::cout << *aORaOReps << ::std::endl;
		TEST_ASSERT(!(*aORaOReps <= *aOReps2));
		aORaOReps->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*s <= *aOReps2);
		::std::cout << *s << ::std::endl;
		s->destroy();
	}
	
	{
		Simplify_Visitor simp;
		::std::cout << *bORaORa << ::std::endl;
		TEST_ASSERT(!(*bORaORa <= *aORb));
		bORaORa->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*s <= *aORb);
		TEST_ASSERT(!(*s <= *b));
		::std::cout << *s << ::std::endl;
		s->destroy();
	}
	
	{
		Simplify_Visitor simp;
		::std::cout << *bORbORaORepsORaSTAR << ::std::endl;
		TEST_ASSERT(!(*bORbORaORepsORaSTAR <= *aORbSTAR));
		bORbORaORepsORaSTAR->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		simp.reset();
		s->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		s = simp.swap(s);
		simp.reset();
		s->accept(&simp);
		TEST_ASSERT(*s <= *aORbSTAR);
		TEST_ASSERT(!(*s <= *bSTAR));
		::std::cout << *s << ::std::endl;
		TEST_ASSERT(!simp.has_simplifications());
		s->destroy();
	}
	
	{
		Simplify_Visitor simp;
		::std::cout << *a_bORaORbSTAR << ::std::endl;
		a_bORaORbSTAR->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		::std::cout << *s << ::std::endl;
		simp.reset();
		s->accept(&simp);
		TEST_ASSERT(!simp.has_simplifications());
		s->destroy();
	}
	
	{
		Simplify_Visitor simp;
		::std::cout << *a_aORbSTAR << ::std::endl;
		a_aORbSTAR->accept(&simp);
		TEST_ASSERT(!simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*a_aORbSTAR <= *s);
		::std::cout << *s << ::std::endl;
		s->destroy();
	}
	
	{
		Simplify_Visitor simp;
		::std::cout << *emptyORa << ::std::endl;
		TEST_ASSERT(!(*emptyORa <= *a));
		emptyORa->accept(&simp);
		TEST_ASSERT(simp.has_simplifications());
		Regexp * s(simp.swap(0));
		TEST_ASSERT(*s <= *a);
		::std::cout << *s << ::std::endl;
		s->destroy();
	}
}


/** @cond */
TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
/** @endcond */

AUTOMATA_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE( &test_lt_operator, LEVEL_PROD );
TEST_NORMAL_CASE( &test_simplify, LEVEL_PROD );
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;


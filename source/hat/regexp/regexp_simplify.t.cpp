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

/*! \file hat/regexp/regexp_simplify.t.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:11:47 CET 2009
*/

#include <diagnostics/unittest.hpp>
#include <hat/config/config.hpp>
#include <hat/config/annotations.hpp>

#include <hat/regexp/simplify_visitor.hpp>
#include <hat/regexp/atomic_regexp.hpp>
#include <hat/regexp/alternative_regexp.hpp>
#include <hat/regexp/concat_regexp.hpp>
#include <hat/regexp/kleene_regexp.hpp>

#define TEST_COMPONENT_NAME Regexp_Simplify
#define TEST_COMPONENT_NAMESPACE hat

HAT_NAMESPACE_BEGIN;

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
	::hat::Atomic_Regexp<char>::Factory & atfactory(::hat::Atomic_Regexp<char>::Factory::instance());
	::hat::Kleene_Regexp::Factory & klfactory(::hat::Kleene_Regexp::Factory::instance());
	
	::hat::Atomic_Regexp_Interface * a(atfactory.create('a'));
	::hat::Atomic_Regexp_Interface * b(atfactory.create('b'));
	
	::hat::Kleene_Regexp * aSTAR(klfactory.create(a));
	::hat::Kleene_Regexp * aSTAR2(klfactory.create(a));
	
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
	::hat::Atomic_Regexp<char>::Factory & atfactory(::hat::Atomic_Regexp<char>::Factory::instance());
	::hat::Alternative_Regexp::Factory & alfactory(::hat::Alternative_Regexp::Factory::instance());
	::hat::Concat_Regexp::Factory & confactory(::hat::Concat_Regexp::Factory::instance());
	::hat::Kleene_Regexp::Factory & klfactory(::hat::Kleene_Regexp::Factory::instance());
	
	::hat::Atomic_Regexp_Interface * a(atfactory.create('a'));
	::hat::Atomic_Regexp_Interface * b(atfactory.create('b'));
	
	::hat::Kleene_Regexp * aSTAR(klfactory.create(a));
	::hat::Kleene_Regexp * aSTARSTAR(klfactory.create(aSTAR));
	
	::hat::Kleene_Regexp * aSTAR2(klfactory.create(a));
	::hat::Alternative_Regexp * aSTARORb(alfactory.create(aSTAR2, b));
	::hat::Kleene_Regexp * aSTARORbSTAR(klfactory.create(aSTARORb));
	
	::hat::Alternative_Regexp * aORb(alfactory.create(a, b));
	::hat::Kleene_Regexp * aORbSTAR(klfactory.create(aORb));
	
	::hat::Alternative_Regexp * aORa(alfactory.create(a, a));
	
	::hat::Kleene_Regexp * aSTAR3(klfactory.create(a));
	::hat::Kleene_Regexp * bSTAR(klfactory.create(b));
	::hat::Concat_Regexp * aSTAR_bSTAR(confactory.create(aSTAR3, bSTAR));
	::hat::Kleene_Regexp * aSTAR_bSTARSTAR(klfactory.create(aSTAR_bSTAR));

	::hat::Epsilon * eps(::hat::Epsilon::Factory::instance().create());
	::hat::Alternative_Regexp * aOReps(alfactory.create(a, eps));
	::hat::Kleene_Regexp * aORepsSTAR(klfactory.create(aOReps));
	
	::hat::Emptyset * empty(::hat::Emptyset::Factory::instance().create());
	::hat::Kleene_Regexp * emptySTAR(klfactory.create(empty));

	::hat::Alternative_Regexp * aOReps2(alfactory.create(a, eps));
	::hat::Alternative_Regexp * aORaOReps(alfactory.create(a, aOReps2));
	
	::hat::Alternative_Regexp * aORa2(alfactory.create(a, a));
	::hat::Alternative_Regexp * bORaORa(alfactory.create(b, aORa2));

	::hat::Alternative_Regexp * epsORa(alfactory.create(eps, a));
	::hat::Alternative_Regexp * aORepsORa(alfactory.create(a, epsORa));
	::hat::Alternative_Regexp * bORaORepsORa(alfactory.create(b, aORepsORa));
	::hat::Alternative_Regexp * bORbORaORepsORa(alfactory.create(b, bORaORepsORa));
	::hat::Kleene_Regexp * bORbORaORepsORaSTAR(klfactory.create(bORbORaORepsORa));

	::hat::Alternative_Regexp * aORb2(alfactory.create(a, b));
	::hat::Alternative_Regexp * bORaORb(alfactory.create(b, aORb2));
	::hat::Kleene_Regexp * bORaORbSTAR(klfactory.create(bORaORb));
	::hat::Concat_Regexp * a_bORaORbSTAR(confactory.create(a, bORaORbSTAR));

	::hat::Alternative_Regexp * aORb3(alfactory.create(a, b));
	::hat::Kleene_Regexp * aORbSTAR2(klfactory.create(aORb3));
	::hat::Concat_Regexp * a_aORbSTAR(confactory.create(a, aORbSTAR2));

	::hat::Alternative_Regexp * emptyORa(alfactory.create(empty, a));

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

HAT_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE( &test_lt_operator, LEVEL_PROD );
TEST_NORMAL_CASE( &test_simplify, LEVEL_PROD );
TEST_SUITE_END;

STREAM_TEST_SYSTEM_MAIN;


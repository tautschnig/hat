/* -*- Mode: C++; tab-width: 4 -*- */
/* vi: set ts=4 sw=4 noexpandtab: */

#include <diagnostics/unittest.hpp>
#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/regexp/regexp_leq_visitor.hpp>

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


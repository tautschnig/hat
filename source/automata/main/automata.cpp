/* -*- Mode: C++; tab-width: 4 -*- */
/* vi: set ts=4 sw=4 noexpandtab: */

#include <automata/main/automata.hpp>
#include <automata/config/annotations.hpp>
#include <cerrno>
#include <diagnostics/basic_exceptions/parse_error.hpp>
#include <nfa_mmap.h>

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

	// new lexer
	yyFlexLexer lexer;
	// set the stream as the input to the parser
	lexer.switch_streams(&(::std::cin), &(::std::cerr));
	// parse the input
	int parse_error( 0 );
	try
	{
		// the automaton that will be read from stdin
		::astl::NFA_mmap< ::astl::ASCII> nfa;
		// reset errno, readline for some reason sets this to EINVAL
		errno = 0;
		// yyparse returns 0 iff there was no error
		parse_error = yyparse(&lexer, nfa);
		// yyerror is defined such as to throw an exception in case of
		// errors
		AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, 0 == parse_error);
		// print the automaton that we read
		for (::astl::NFA_mmap< ::astl::ASCII>::const_iterator iter(nfa.begin());
				iter != nfa.end(); ++iter) {
			::astl::NFA_mmap< ::astl::ASCII>::edges_type const& edges(nfa.delta2(*iter));
			for (::astl::NFA_mmap< ::astl::ASCII>::edges_type::const_iterator iter2(edges.begin());
					iter2 != edges.end(); ++iter2) {
				if (1==*iter) ::std::cout << 'I';
				else ::std::cout << (*iter - 3);
				::std::cout << "-" << iter2->first << "->";
				if (2==iter2->second) ::std::cout << 'F';
				else ::std::cout << (iter2->second - 3);
				::std::cout << ::std::endl;
			}
		}
	}
	catch( ::diagnostics::Parse_Error const& e )
	{
		::std::cerr << e.what() << ::std::endl;
	}

#if AUTOMATA_DEBUG__LEVEL__ >= 2
	TEST_MEMORY_BALANCE_EXIT;
	TEST_MEMORY_LOG_EXIT;
#endif

	return 0;
}

AUTOMATA_NAMESPACE_END;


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

#ifndef AUTOMATA__MAIN__ALGORITHMS_HPP
#define AUTOMATA__MAIN__ALGORITHMS_HPP

/*! \file automata/main/algorithms.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 16 16:43:25 CET 2009
*/

#include <automata/config/config.hpp>

#include <automata/cursors/nfa_mmap_backedge.hpp>

#include <iostream>

AUTOMATA_NAMESPACE_BEGIN;

template <typename NFA>
class Automaton_Printer {
	typedef Automaton_Printer<NFA> Self;

	public:
	Automaton_Printer(NFA const& nfa);

	::std::ostream & operator<<(::std::ostream & os) const;

	private:
	NFA const& m_nfa;
	
	Automaton_Printer(Self const& rhs);
	Self operator=(Self const& rhs);
};

template <typename NFA>
::std::ostream & operator<<(::std::ostream & os, Automaton_Printer<NFA> const& p) {
	return p.operator<<(os);
}

template <typename NFA>
Automaton_Printer<NFA>::Automaton_Printer(NFA const& nfa) :
	m_nfa(nfa) {
}

template <typename NFA>
::std::ostream & Automaton_Printer<NFA>::operator<<(::std::ostream & os) const {
	for (typename NFA::const_iterator iter(m_nfa.begin()); iter != m_nfa.end(); ++iter) {
		typename NFA::edges_type out_edges(m_nfa.delta2(*iter));
		for (typename NFA::edges_type::const_iterator out_iter(out_edges.begin());
				out_iter != out_edges.end(); ++out_iter) {
			if (1==*iter) os << 'I';
			else os << (*iter - 3);
			os << "-" << out_iter->first << "->";
			if (2==out_iter->second) os << 'F';
			else os << (out_iter->second - 3);
			os << ::std::endl;
		}
	}

	return os;
}

class Regexp_Index;

class NFA_To_RE_NFA {
	typedef NFA_To_RE_NFA Self;

	public:
	NFA_To_RE_NFA(::astl::NFA_mmap< ::astl::ASCII > const& nfa,
			NFA_Mmap_Backedge< Regexp_Index > & re_nfa,
			Regexp_Index & ri);

	void convert(bool merge);
	size_t get_alphabet_size() const;

	private:
	::astl::NFA_mmap< ::astl::ASCII > const& m_nfa;
	NFA_Mmap_Backedge< Regexp_Index > & m_re_nfa;
	Regexp_Index & m_ri;
	::std::set<char> m_input_alphabet;

	NFA_To_RE_NFA(Self const& rhs);
	Self operator=(Self const& rhs);
};

template <typename NFA>
class State_Elimination_Cursor;

class Rijk {
	typedef Rijk Self;

	public:
	Rijk(NFA_Mmap_Backedge< Regexp_Index > & nfa,
			Regexp_Index & ri,
			State_Elimination_Cursor< NFA_Mmap_Backedge< Regexp_Index > > & cursor);

	void rijk(bool simplify, bool verbose);

	private:
	NFA_Mmap_Backedge< Regexp_Index > & m_nfa;
	Regexp_Index & m_ri;
	State_Elimination_Cursor< NFA_Mmap_Backedge< Regexp_Index > > & m_cursor;

	Rijk(Self const& rhs);
	Self operator=(Self const& rhs);
};

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__MAIN__ALGORITHMS_HPP */


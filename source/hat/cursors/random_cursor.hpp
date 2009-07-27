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

#ifndef AUTOMATA__CURSORS__RANDOM_CURSOR_HPP
#define AUTOMATA__CURSORS__RANDOM_CURSOR_HPP

/*! \file automata/cursors/random_cursor.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 23 12:30:54 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/cursors/state_elimination_cursor.hpp>
#include <astl/include/concept.h>
#include <vector>
#include <cstdlib>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

class Regexp_Index;

template <typename NFA>
class Random_Cursor : public ::astl::cursor_concept, public State_Elimination_Cursor<NFA> {
		typedef Random_Cursor<NFA> Self;
	public:
		typedef typename NFA::char_type char_type;
		typedef typename NFA::state_type state_type;
		typedef typename NFA::tag_type tag_type;

		explicit Random_Cursor(NFA const& nfa, Regexp_Index const&);
  
		/** Returns the identifier of the state that this cursor points to */
		state_type src() const; 
		
		/** Returns @c true if this cursor points to the sink state @c
		  DFA::null_state */ 
		bool sink() const;

		/** Returns the identifier of the sink state @c DFA::null_state */
		state_type sink_state() const;

		/** Moves along the outgoing transition labeled with @c a if defined,
		  otherwise moves to sink state and returns @c false */
		bool forward();

		/** Returns @c true if the state that this cursor points to is final */
		bool src_final() const;

		/** Returns the data attached to the state that this cursor points to */
		const tag_type& src_tag() const;

		/** Returns @c true if any outgoing transition labeled with @c a
		  exists */
		bool exists(const char_type &a) const;

		/** Update the cursor in case of changes to the transition relation */
		void add_trans(state_type const src, state_type const aim);
		void del_trans(state_type const src, state_type const aim);

		/*! \brief Destructor
		*/
		virtual ~Random_Cursor();

	private:
		NFA const& m_nfa;
		::std::vector< typename NFA::state_type > m_state_order;
		typename ::std::vector< typename NFA::state_type >::const_iterator m_q_iter;

		Random_Cursor(const Self& rhs);
		Self& operator=(const Self& rhs);


};

template <typename NFA>
Random_Cursor<NFA>::Random_Cursor(NFA const& nfa, Regexp_Index const&) :
m_nfa(nfa) {
	for (typename NFA::const_iterator iter(m_nfa.begin()); iter != m_nfa.end(); ++iter)
		m_state_order.push_back(*iter);

	::srandom(0); // reproducible results
	for (typename ::std::vector< typename NFA::state_type >::iterator iter(m_state_order.begin());
			iter != m_state_order.end(); ++iter) {

		typename ::std::vector< typename NFA::state_type >::iterator target(
				m_state_order.begin() + (::random() % m_state_order.size()));
		typename NFA::state_type tmp(*target);
		*target = *iter;
		*iter = tmp;
	}

	m_q_iter = m_state_order.begin();
}

template <typename NFA>
typename Random_Cursor<NFA>::state_type Random_Cursor<NFA>::src() const {
	return *m_q_iter;
}

template <typename NFA>
bool Random_Cursor<NFA>::sink() const {
	return NFA::null_state == *m_q_iter;
}

template <typename NFA>
typename Random_Cursor<NFA>::state_type Random_Cursor<NFA>::sink_state() const {
	return NFA::null_state;
}

template <typename NFA>
bool Random_Cursor<NFA>::forward() {
	if (m_q_iter == m_state_order.end()) return false;
	++m_q_iter;
	return m_q_iter != m_state_order.end();
}

template <typename NFA>
bool Random_Cursor<NFA>::src_final() const {
	return m_nfa.final(*m_q_iter);
}

template <typename NFA>
typename Random_Cursor<NFA>::tag_type const& Random_Cursor<NFA>::src_tag() const {
	return m_nfa.tag(*m_q_iter);
}

template <typename NFA>
bool Random_Cursor<NFA>::exists(Random_Cursor<NFA>::char_type const& a) const {
	return m_nfa.delta1(*m_q_iter, a) != NFA::null_state;
}
	
template <typename NFA>
void Random_Cursor<NFA>::add_trans(state_type const src, state_type const aim) {
}

template <typename NFA>
void Random_Cursor<NFA>::del_trans(state_type const src, state_type const aim) {
}

template <typename NFA>
Random_Cursor<NFA>::~Random_Cursor() {
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__CURSORS__RANDOM_CURSOR_HPP */


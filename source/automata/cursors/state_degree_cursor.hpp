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

#ifndef AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_HPP
#define AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_HPP

/*! \file automata/cursors/state_degree_cursor.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Tue Mar 03 00:24:19 CET 2009
*/

#include <automata/config/config.hpp>
#include <concept.h>
#include <map>

AUTOMATA_NAMESPACE_BEGIN;

template <typename NFA>
class State_Degree_Cursor : public ::astl::cursor_concept {
		typedef State_Degree_Cursor<NFA> Self;
	public:
		typedef typename NFA::char_type char_type;
		typedef typename NFA::state_type state_type;
		typedef typename NFA::tag_type tag_type;

		explicit State_Degree_Cursor(NFA const& nfa);
  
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

		/*! \brief Destructor
		*/
		virtual ~State_Degree_Cursor();

	private:
		NFA const& m_nfa;
		::std::multimap< int, typename NFA::state_type > m_state_degrees;
		typename ::std::multimap< int, typename NFA::state_type >::const_iterator m_q_iter;

		State_Degree_Cursor(const Self& rhs);
		Self& operator=(const Self& rhs);


};

template <typename NFA>
State_Degree_Cursor<NFA>::State_Degree_Cursor(NFA const& nfa) :
m_nfa(nfa) {
	typedef ::std::map< typename NFA::state_type, ::std::pair< int, int > > in_out_deg_t;
	in_out_deg_t in_out_deg;
	for (typename NFA::const_iterator iter(m_nfa.begin()); iter != m_nfa.end(); ++iter) {
		typename in_out_deg_t::iterator entry1(in_out_deg.find(*iter));
		if (entry1 == in_out_deg.end()) entry1 = in_out_deg.insert(
				::std::make_pair(*iter, ::std::make_pair(0, 0))).first;
		for (typename NFA::edges_type::const_iterator iter2(m_nfa.delta2(*iter).begin());
				iter2 != m_nfa.delta2(*iter).end(); ++iter2) {
			typename in_out_deg_t::iterator entry2(in_out_deg.find(iter2->second));
			if (entry2 == in_out_deg.end()) entry2 = in_out_deg.insert(
					::std::make_pair(iter2->second, ::std::make_pair(0, 0))).first;
			++(entry1->second.first);
			++(entry2->second.second);
			
		}
	}

	for (typename in_out_deg_t::const_iterator iter(in_out_deg.begin());
			iter != in_out_deg.end(); ++iter) {
		m_state_degrees.insert(::std::make_pair(iter->second.first * iter->second.second,
					iter->first));
	}

	m_q_iter = m_state_degrees.begin();
}

template <typename NFA>
typename State_Degree_Cursor<NFA>::state_type State_Degree_Cursor<NFA>::src() const {
	return m_q_iter->second;
}

template <typename NFA>
bool State_Degree_Cursor<NFA>::sink() const {
	return NFA::null_state == m_q_iter->second;
}

template <typename NFA>
typename State_Degree_Cursor<NFA>::state_type State_Degree_Cursor<NFA>::sink_state() const {
	return NFA::null_state;
}

template <typename NFA>
bool State_Degree_Cursor<NFA>::forward() {
	if (m_q_iter != m_state_degrees.end()) ++m_q_iter;
	return m_q_iter != m_state_degrees.end();
}

template <typename NFA>
bool State_Degree_Cursor<NFA>::src_final() const {
	return m_nfa.final(m_q_iter->second);
}

template <typename NFA>
typename State_Degree_Cursor<NFA>::tag_type const& State_Degree_Cursor<NFA>::src_tag() const {
	return m_nfa.tag(m_q_iter->second);
}

template <typename NFA>
bool State_Degree_Cursor<NFA>::exists(State_Degree_Cursor<NFA>::char_type const& a) const {
	return m_nfa.delta1(m_q_iter->second, a) != NFA::null_state;
}

template <typename NFA>
State_Degree_Cursor<NFA>::~State_Degree_Cursor() {
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_HPP */


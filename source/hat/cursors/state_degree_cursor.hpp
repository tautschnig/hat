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
#include <automata/config/annotations.hpp>

#include <automata/cursors/state_elimination_cursor.hpp>
#include <astl/include/concept.h>
#include <map>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

class Regexp_Index;

template <typename NFA, bool online = false>
class State_Degree_Cursor : public ::astl::cursor_concept, public State_Elimination_Cursor<NFA> {
		typedef State_Degree_Cursor<NFA, online> Self;
	public:
		typedef typename NFA::char_type char_type;
		typedef typename NFA::state_type state_type;
		typedef typename NFA::tag_type tag_type;

		explicit State_Degree_Cursor(NFA const& nfa, Regexp_Index const&);
  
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
		virtual ~State_Degree_Cursor();

	private:
		NFA const& m_nfa;
		::std::multimap< int, typename NFA::state_type > m_state_degrees;
		::std::map< typename NFA::state_type, typename ::std::multimap< int, typename NFA::state_type >::iterator > m_reverse_map;
		typename ::std::multimap< int, typename NFA::state_type >::iterator m_q_iter;
	
		typedef ::std::map< typename NFA::state_type, ::std::pair< int, int > > in_out_deg_t;
		in_out_deg_t m_in_out_deg;

		State_Degree_Cursor(const Self& rhs);
		Self& operator=(const Self& rhs);


};

template <typename NFA, bool online>
State_Degree_Cursor<NFA,online>::State_Degree_Cursor(NFA const& nfa, Regexp_Index const&) :
m_nfa(nfa) {
	for (typename NFA::const_iterator iter(m_nfa.begin()); iter != m_nfa.end(); ++iter) {
		typename in_out_deg_t::iterator entry1(m_in_out_deg.find(*iter));
		if (entry1 == m_in_out_deg.end()) entry1 = m_in_out_deg.insert(
				::std::make_pair(*iter, ::std::make_pair(0, 0))).first;
		for (typename NFA::edges_type::const_iterator iter2(m_nfa.delta2(*iter).begin());
				iter2 != m_nfa.delta2(*iter).end(); ++iter2) {
			typename in_out_deg_t::iterator entry2(m_in_out_deg.find(iter2->second));
			if (entry2 == m_in_out_deg.end()) entry2 = m_in_out_deg.insert(
					::std::make_pair(iter2->second, ::std::make_pair(0, 0))).first;
			++(entry1->second.second);
			++(entry2->second.first);
			
		}
	}

	for (typename in_out_deg_t::const_iterator iter(m_in_out_deg.begin());
			iter != m_in_out_deg.end(); ++iter) {
		m_reverse_map.insert(::std::make_pair(iter->first,
					m_state_degrees.insert(::std::make_pair(iter->second.first *
							iter->second.second, iter->first))));
	}

	m_q_iter = m_state_degrees.begin();
}

template <typename NFA, bool online>
typename State_Degree_Cursor<NFA,online>::state_type State_Degree_Cursor<NFA,online>::src() const {
	return m_q_iter->second;
}

template <typename NFA, bool online>
bool State_Degree_Cursor<NFA,online>::sink() const {
	return NFA::null_state == m_q_iter->second;
}

template <typename NFA, bool online>
typename State_Degree_Cursor<NFA,online>::state_type State_Degree_Cursor<NFA,online>::sink_state() const {
	return NFA::null_state;
}

template <typename NFA, bool online>
bool State_Degree_Cursor<NFA,online>::forward() {
	if (m_q_iter == m_state_degrees.end()) return false;

	if (!online) {
		++m_q_iter;
	} else {
		m_reverse_map.erase(m_q_iter->second);
		m_state_degrees.erase(m_q_iter);
		m_q_iter = m_state_degrees.begin();
	}

	return m_q_iter != m_state_degrees.end();
}

template <typename NFA, bool online>
bool State_Degree_Cursor<NFA,online>::src_final() const {
	return m_nfa.final(m_q_iter->second);
}

template <typename NFA, bool online>
typename State_Degree_Cursor<NFA,online>::tag_type const& State_Degree_Cursor<NFA,online>::src_tag() const {
	return m_nfa.tag(m_q_iter->second);
}

template <typename NFA, bool online>
bool State_Degree_Cursor<NFA,online>::exists(State_Degree_Cursor<NFA,online>::char_type const& a) const {
	return m_nfa.delta1(m_q_iter->second, a) != NFA::null_state;
}
	
template <typename NFA, bool online>
void State_Degree_Cursor<NFA,online>::add_trans(state_type const src, state_type const aim) {
	if (!online) return;

	typename in_out_deg_t::iterator io_entry_src(m_in_out_deg.find(src));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_src != m_in_out_deg.end());
	++(io_entry_src->second.second);
	typename in_out_deg_t::iterator io_entry_aim(m_in_out_deg.find(aim));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_aim != m_in_out_deg.end());
	++(io_entry_aim->second.first);

	typename ::std::map< typename NFA::state_type, typename ::std::multimap< int, typename NFA::state_type >::iterator 
		>::iterator rev_entry_src(m_reverse_map.find(src));
	if(rev_entry_src != m_reverse_map.end()) {
		m_state_degrees.erase(rev_entry_src->second);
		if (m_q_iter == rev_entry_src->second) {
			rev_entry_src->second = m_state_degrees.insert(::std::make_pair(io_entry_src->second.first *
								io_entry_src->second.second, src));
			m_q_iter = rev_entry_src->second;
		} else {
			rev_entry_src->second = m_state_degrees.insert(::std::make_pair(io_entry_src->second.first *
								io_entry_src->second.second, src));
		}
	}
	
	typename ::std::map< typename NFA::state_type, typename ::std::multimap< int, typename NFA::state_type >::iterator 
		>::iterator rev_entry_aim(m_reverse_map.find(aim));
	if(rev_entry_aim != m_reverse_map.end()) {
		m_state_degrees.erase(rev_entry_aim->second);
		if (m_q_iter == rev_entry_aim->second) {
			rev_entry_aim->second = m_state_degrees.insert(::std::make_pair(io_entry_aim->second.first *
								io_entry_aim->second.second, aim));
			m_q_iter = rev_entry_aim->second;
		} else {
			rev_entry_aim->second = m_state_degrees.insert(::std::make_pair(io_entry_aim->second.first *
								io_entry_aim->second.second, aim));
		}
	}
}

template <typename NFA, bool online>
void State_Degree_Cursor<NFA,online>::del_trans(state_type const src, state_type const aim) {
	if (!online) return;

	typename in_out_deg_t::iterator io_entry_src(m_in_out_deg.find(src));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_src != m_in_out_deg.end());
	--(io_entry_src->second.second);
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Violated_Invariance, io_entry_src->second.second >= 0);
	typename in_out_deg_t::iterator io_entry_aim(m_in_out_deg.find(aim));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_aim != m_in_out_deg.end());
	--(io_entry_aim->second.first);
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Violated_Invariance, io_entry_aim->second.first >= 0);

	typename ::std::map< typename NFA::state_type, typename ::std::multimap< int, typename NFA::state_type >::iterator 
		>::iterator rev_entry_src(m_reverse_map.find(src));
	if(rev_entry_src != m_reverse_map.end()) {
		m_state_degrees.erase(rev_entry_src->second);
		if (m_q_iter == rev_entry_src->second) {
			rev_entry_src->second = m_state_degrees.insert(::std::make_pair(io_entry_src->second.first *
								io_entry_src->second.second, src));
			m_q_iter = rev_entry_src->second;
		} else {
			rev_entry_src->second = m_state_degrees.insert(::std::make_pair(io_entry_src->second.first *
								io_entry_src->second.second, src));
		}
	}
	
	typename ::std::map< typename NFA::state_type, typename ::std::multimap< int, typename NFA::state_type >::iterator 
		>::iterator rev_entry_aim(m_reverse_map.find(aim));
	if(rev_entry_aim != m_reverse_map.end()) {
		m_state_degrees.erase(rev_entry_aim->second);
		if (m_q_iter == rev_entry_aim->second) {
			rev_entry_aim->second = m_state_degrees.insert(::std::make_pair(io_entry_aim->second.first *
								io_entry_aim->second.second, aim));
			m_q_iter = rev_entry_aim->second;
		} else {
			rev_entry_aim->second = m_state_degrees.insert(::std::make_pair(io_entry_aim->second.first *
								io_entry_aim->second.second, aim));
		}
	}
}

template <typename NFA, bool online>
State_Degree_Cursor<NFA,online>::~State_Degree_Cursor() {
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_HPP */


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

#ifndef AUTOMATA__CURSORS__INDEPENDENT_SET_CURSOR_HPP
#define AUTOMATA__CURSORS__INDEPENDENT_SET_CURSOR_HPP

/*! \file automata/cursors/independent_set_cursor.hpp
 * \brief 
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Tue Mar 10 01:04:55 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/cursors/state_elimination_cursor.hpp>
#include <astl/include/concept.h>
#include <map>
#include <set>
#include <automata/cursors/delgado_morais.hpp>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

class Regexp_Index;

template <typename NFA>
class Independent_Set_Cursor : public ::astl::cursor_concept, public State_Elimination_Cursor<NFA> {
		typedef Independent_Set_Cursor<NFA> Self;
	public:
		typedef typename NFA::char_type char_type;
		typedef typename NFA::state_type state_type;
		typedef typename NFA::tag_type tag_type;

		Independent_Set_Cursor(NFA const& nfa, Regexp_Index const&);
  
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
		virtual ~Independent_Set_Cursor();

	protected:
		Independent_Set_Cursor(NFA const& nfa);
		
		NFA const& m_nfa;

		::std::set< typename NFA::state_type > m_independent_set;
		::std::multimap< uint64_t, typename NFA::state_type > m_remaining_states;
		::std::map< typename NFA::state_type, typename ::std::multimap< uint64_t, typename NFA::state_type >::iterator > m_reverse_map;
		typename ::std::set< typename NFA::state_type >::iterator m_q_iter;
	
		void compute_is();
	
	private:
		typedef ::std::map< typename NFA::state_type, uint64_t > in_out_deg_t;
		in_out_deg_t m_in_out_deg;

		void update(state_type const& v, uint64_t val);

		Independent_Set_Cursor(const Self& rhs);
		Self& operator=(const Self& rhs);


};

template <typename NFA>
void Independent_Set_Cursor<NFA>::compute_is() {
	m_independent_set.clear();
	
	::std::set<typename NFA::state_type> neighbours;
	for (typename ::std::multimap<uint64_t, typename NFA::state_type>::iterator iter(m_remaining_states.begin());
			iter != m_remaining_states.end();)
	{
		if (neighbours.find(iter->second) != neighbours.end()) { ++iter; continue; }
		
		typename NFA::state_type v(iter->second);
		m_independent_set.insert(v);
		m_reverse_map.erase(v);
		m_remaining_states.erase(iter++);
		
		typename NFA::edges_type in_edges(m_nfa.delta2_backwards(v));
		typename NFA::edges_type out_edges(m_nfa.delta2(v));
		for (typename NFA::edges_type::const_iterator iter2(out_edges.begin());
				iter2 != out_edges.end(); ++iter2)
			neighbours.insert(iter2->second);
		for (typename NFA::edges_type::const_iterator iter3(in_edges.begin());
				iter3 != in_edges.end(); ++iter3)
			neighbours.insert(iter3->second);
	}

	/*::std::cerr << "IS is: ";
	for (typename ::std::set< typename NFA::state_type>::const_iterator iter(m_independent_set.begin());
			iter != m_independent_set.end(); ++iter)
		::std::cerr << *iter << ", ";
	::std::cerr << ::std::endl;*/
}

template <typename NFA>
Independent_Set_Cursor<NFA>::Independent_Set_Cursor(NFA const& nfa, Regexp_Index const&)
: m_nfa(nfa) {
	
	for (typename NFA::const_iterator iter(m_nfa.begin()); iter != m_nfa.end(); ++iter) {
		typename in_out_deg_t::iterator entry1(m_in_out_deg.find(*iter));
		if (entry1 == m_in_out_deg.end()) entry1 = m_in_out_deg.insert(
				::std::make_pair(*iter, 0)).first;
		for (typename NFA::edges_type::const_iterator iter2(m_nfa.delta2(*iter).begin());
				iter2 != m_nfa.delta2(*iter).end(); ++iter2) {
			typename in_out_deg_t::iterator entry2(m_in_out_deg.find(iter2->second));
			if (entry2 == m_in_out_deg.end()) entry2 = m_in_out_deg.insert(
					::std::make_pair(iter2->second, 0)).first;
			++(entry1->second);
			++(entry2->second);
			
		}
	}

	for (typename in_out_deg_t::const_iterator iter(m_in_out_deg.begin());
			iter != m_in_out_deg.end(); ++iter) {
		if (1 == iter->first || 2 == iter->first) continue; // skip initial/final states
		m_reverse_map.insert(::std::make_pair(iter->first,
					m_remaining_states.insert(::std::make_pair(iter->second, iter->first))));
	}

	compute_is();
	m_q_iter = m_independent_set.begin();
}

template <typename NFA>
Independent_Set_Cursor<NFA>::Independent_Set_Cursor(NFA const& nfa)
: m_nfa(nfa) {
}

template <typename NFA>
typename Independent_Set_Cursor<NFA>::state_type Independent_Set_Cursor<NFA>::src() const {
	return *m_q_iter;
}

template <typename NFA>
bool Independent_Set_Cursor<NFA>::sink() const {
	return NFA::null_state == *m_q_iter;
}

template <typename NFA>
typename Independent_Set_Cursor<NFA>::state_type Independent_Set_Cursor<NFA>::sink_state() const {
	return NFA::null_state;
}

template <typename NFA>
bool Independent_Set_Cursor<NFA>::forward() {
	if (m_q_iter == m_independent_set.end()) return false;
	if (++m_q_iter != m_independent_set.end()) return true;
	if (m_remaining_states.empty()) return false;
	
	compute_is();
	m_q_iter = m_independent_set.begin();
	return true;
}

template <typename NFA>
bool Independent_Set_Cursor<NFA>::src_final() const {
	return m_nfa.final(*m_q_iter);
}

template <typename NFA>
typename Independent_Set_Cursor<NFA>::tag_type const& Independent_Set_Cursor<NFA>::src_tag() const {
	return m_nfa.tag(*m_q_iter);
}

template <typename NFA>
bool Independent_Set_Cursor<NFA>::exists(Independent_Set_Cursor<NFA>::char_type const& a) const {
	return m_nfa.delta1(*m_q_iter, a) != NFA::null_state;
}

template <typename NFA>
void Independent_Set_Cursor<NFA>::update(Independent_Set_Cursor<NFA>::state_type const& v, uint64_t val) {
	typename ::std::map< typename NFA::state_type, typename ::std::multimap< uint64_t, typename NFA::state_type >::iterator 
		>::iterator rev_entry(m_reverse_map.find(v));
	if(rev_entry != m_reverse_map.end()) {
		m_remaining_states.erase(rev_entry->second);
		rev_entry->second = m_remaining_states.insert(::std::make_pair(val, v));
	}
}
	
template <typename NFA>
void Independent_Set_Cursor<NFA>::add_trans(state_type const src, state_type const aim) {
	typename in_out_deg_t::iterator io_entry_src(m_in_out_deg.find(src));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_src != m_in_out_deg.end());
	typename in_out_deg_t::iterator io_entry_aim(m_in_out_deg.find(aim));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_aim != m_in_out_deg.end());
	++(io_entry_src->second);
	++(io_entry_aim->second);

	update(src, io_entry_src->second);
	if (src != aim) update(aim, io_entry_aim->second);
}

template <typename NFA>
void Independent_Set_Cursor<NFA>::del_trans(state_type const src, state_type const aim) {
	typename in_out_deg_t::iterator io_entry_src(m_in_out_deg.find(src));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_src != m_in_out_deg.end());
	typename in_out_deg_t::iterator io_entry_aim(m_in_out_deg.find(aim));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_aim != m_in_out_deg.end());
	--(io_entry_src->second);
	--(io_entry_aim->second);
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Violated_Invariance, io_entry_src->second >= 0);
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Violated_Invariance, io_entry_aim->second >= 0);

	update(src, io_entry_src->second);
	if (src != aim) update(aim, io_entry_aim->second);
}

template <typename NFA>
Independent_Set_Cursor<NFA>::~Independent_Set_Cursor() {
}

template <typename NFA>
class Independent_Set_With_DM_Cursor : public Independent_Set_Cursor<NFA> {
		typedef Independent_Set_With_DM_Cursor<NFA> Self;
	public:
		typedef typename NFA::char_type char_type;
		typedef typename NFA::state_type state_type;
		typedef typename NFA::tag_type tag_type;

		Independent_Set_With_DM_Cursor(NFA const& nfa, Regexp_Index const&);
  
		/** Update the cursor in case of changes to the transition relation */
		void add_trans(state_type const src, state_type const aim);
		void del_trans(state_type const src, state_type const aim);

		/*! \brief Destructor
		*/
		virtual ~Independent_Set_With_DM_Cursor();

	private:
		Regexp_Index const& m_ri;

		void update(state_type const& v, uint64_t val);

		Independent_Set_With_DM_Cursor(const Self& rhs);
		Self& operator=(const Self& rhs);


};

template <typename NFA>
Independent_Set_With_DM_Cursor<NFA>::Independent_Set_With_DM_Cursor(NFA const& nfa, Regexp_Index const& ri)
: Independent_Set_Cursor<NFA>(nfa), m_ri(ri) {
	
	// use Delgado-Morais for sorting
	{
		Statistics_Visitor stat;

		for (typename NFA::const_iterator iter(this->m_nfa.begin()); iter != this->m_nfa.end(); ++iter) {
			if (1 == *iter || 2 == *iter) continue; // skip initial/final states
			this->m_reverse_map.insert(::std::make_pair(*iter,
						this->m_remaining_states.insert(::std::make_pair(Delgado_Morais<NFA>::compute_d_m(
									this->m_nfa, *iter, m_ri, stat), *iter))));
		}
	}

	this->compute_is();
	this->m_q_iter = this->m_independent_set.begin();
}

template <typename NFA>
void Independent_Set_With_DM_Cursor<NFA>::update(Independent_Set_With_DM_Cursor<NFA>::state_type const& v, uint64_t val) {
	typename ::std::map< typename NFA::state_type, typename ::std::multimap< uint64_t, typename NFA::state_type >::iterator 
		>::iterator rev_entry(this->m_reverse_map.find(v));
	if(rev_entry != this->m_reverse_map.end()) {
		this->m_remaining_states.erase(rev_entry->second);
		rev_entry->second = this->m_remaining_states.insert(::std::make_pair(val, v));
	}
}
	
template <typename NFA>
void Independent_Set_With_DM_Cursor<NFA>::add_trans(state_type const src, state_type const aim) {
	Statistics_Visitor stat;
	update(src, Delgado_Morais<NFA>::compute_d_m(this->m_nfa, src, m_ri, stat));
	if (src != aim) update(aim, Delgado_Morais<NFA>::compute_d_m(this->m_nfa, aim, m_ri, stat));
}

template <typename NFA>
void Independent_Set_With_DM_Cursor<NFA>::del_trans(state_type const src, state_type const aim) {
	Statistics_Visitor stat;
	update(src, Delgado_Morais<NFA>::compute_d_m(this->m_nfa, src, m_ri, stat));
	if (src != aim) update(aim, Delgado_Morais<NFA>::compute_d_m(this->m_nfa, aim, m_ri, stat));
}

template <typename NFA>
Independent_Set_With_DM_Cursor<NFA>::~Independent_Set_With_DM_Cursor() {
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__CURSORS__INDEPENDENT_SET_CURSOR_HPP */


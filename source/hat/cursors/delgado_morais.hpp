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

#ifndef AUTOMATA__CURSORS__DELGADO_MORAIS_HPP
#define AUTOMATA__CURSORS__DELGADO_MORAIS_HPP

/*! \file automata/cursors/delgado_morais.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Sat Mar 07 23:24:13 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/cursors/state_elimination_cursor.hpp>
#include <astl/include/concept.h>
#include <map>
#include <automata/regexp/regexp_index.hpp>
#include <automata/regexp/statistics_visitor.hpp>
#include <automata/regexp/regexp.hpp>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

template <typename NFA>
class Delgado_Morais : public ::astl::cursor_concept, public State_Elimination_Cursor<NFA> {
		typedef Delgado_Morais<NFA> Self;
	public:
		typedef typename NFA::char_type char_type;
		typedef typename NFA::state_type state_type;
		typedef typename NFA::tag_type tag_type;

		Delgado_Morais(NFA const& nfa, Regexp_Index const& ri);
  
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
		
		static uint64_t compute_d_m(NFA const& nfa, state_type const& v, Regexp_Index const& ri, Statistics_Visitor & stat);

		/*! \brief Destructor
		*/
		virtual ~Delgado_Morais();

	private:
		NFA const& m_nfa;
		Regexp_Index const& m_ri;

		::std::multimap< uint64_t, typename NFA::state_type > m_state_degrees;
		::std::map< typename NFA::state_type, typename ::std::multimap< uint64_t, typename NFA::state_type >::iterator > m_reverse_map;
		typename ::std::multimap< uint64_t, typename NFA::state_type >::iterator m_q_iter;
	
		void update(state_type const& v, uint64_t val);

		Delgado_Morais(const Self& rhs);
		Self& operator=(const Self& rhs);


};

template <typename NFA>
uint64_t Delgado_Morais<NFA>::compute_d_m(NFA const& nfa, typename NFA::state_type const& v, Regexp_Index const& ri, Statistics_Visitor & stat) {
	uint64_t W_loop(0);
	uint64_t W_in(0);
	uint64_t W_out(0);

	size_t in(0);
	size_t out(0);
			
	typename NFA::edges_type in_edges(nfa.delta2_backwards(v));
	typename NFA::edges_type out_edges(nfa.delta2(v));

	for (typename NFA::edges_type::const_iterator iter(out_edges.begin());
			iter != out_edges.end(); ++iter) {
		if (v == iter->second) {
			// add to loop weight
			ri.to_regexp(iter->first)->accept(&stat);
			W_loop += stat.get_num_letters();
			continue;
		}

		ri.to_regexp(iter->first)->accept(&stat);
		W_out += stat.get_num_letters();
		++out;
	}

	for (typename NFA::edges_type::const_iterator iter(in_edges.begin());
			iter != in_edges.end(); ++iter) {
		if (v == iter->second) {
			continue;
		}

		ri.to_regexp(iter->first)->accept(&stat);
		W_in += stat.get_num_letters();
		++in;
	}

	if (0 == in || 0 == out) return 0;
	return (W_in * (out - 1)) + (W_out * (in - 1)) + (W_loop * ((in * out) - 1));
}

template <typename NFA>
Delgado_Morais<NFA>::Delgado_Morais(NFA const& nfa, Regexp_Index const& ri)
: m_nfa(nfa), m_ri(ri) {
	Statistics_Visitor stat;
	
	for (typename NFA::const_iterator iter(m_nfa.begin()); iter != m_nfa.end(); ++iter) {
		m_reverse_map.insert(::std::make_pair(*iter,
					m_state_degrees.insert(::std::make_pair(compute_d_m(m_nfa, *iter,
								m_ri, stat), *iter))));
	}

	m_q_iter = m_state_degrees.begin();
}

template <typename NFA>
typename Delgado_Morais<NFA>::state_type Delgado_Morais<NFA>::src() const {
	return m_q_iter->second;
}

template <typename NFA>
bool Delgado_Morais<NFA>::sink() const {
	return NFA::null_state == m_q_iter->second;
}

template <typename NFA>
typename Delgado_Morais<NFA>::state_type Delgado_Morais<NFA>::sink_state() const {
	return NFA::null_state;
}

template <typename NFA>
bool Delgado_Morais<NFA>::forward() {
	if (m_q_iter == m_state_degrees.end()) return false;

	m_reverse_map.erase(m_q_iter->second);
	m_state_degrees.erase(m_q_iter);
	m_q_iter = m_state_degrees.begin();
	
	return m_q_iter != m_state_degrees.end();
}

template <typename NFA>
bool Delgado_Morais<NFA>::src_final() const {
	return m_nfa.final(m_q_iter->second);
}

template <typename NFA>
typename Delgado_Morais<NFA>::tag_type const& Delgado_Morais<NFA>::src_tag() const {
	return m_nfa.tag(m_q_iter->second);
}

template <typename NFA>
bool Delgado_Morais<NFA>::exists(Delgado_Morais<NFA>::char_type const& a) const {
	return m_nfa.delta1(m_q_iter->second, a) != NFA::null_state;
}

template <typename NFA>
void Delgado_Morais<NFA>::update(Delgado_Morais<NFA>::state_type const& v, uint64_t val) {
	typename ::std::map< typename NFA::state_type, typename ::std::multimap< uint64_t, typename NFA::state_type >::iterator 
		>::iterator rev_entry(m_reverse_map.find(v));
	if(rev_entry != m_reverse_map.end()) {
		m_state_degrees.erase(rev_entry->second);
		if (m_q_iter == rev_entry->second) {
			rev_entry->second = m_state_degrees.insert(::std::make_pair(val, v));
			m_q_iter = rev_entry->second;
		} else {
			rev_entry->second = m_state_degrees.insert(::std::make_pair(val, v));
		}
	}
}
	
template <typename NFA>
void Delgado_Morais<NFA>::add_trans(state_type const src, state_type const aim) {
	Statistics_Visitor stat;
	update(src, compute_d_m(m_nfa, src, m_ri, stat));
	if (src != aim) update(aim, compute_d_m(m_nfa, aim, m_ri, stat));
}

template <typename NFA>
void Delgado_Morais<NFA>::del_trans(state_type const src, state_type const aim) {
	Statistics_Visitor stat;
	update(src, compute_d_m(m_nfa, src, m_ri, stat));
	if (src != aim) update(aim, compute_d_m(m_nfa, aim, m_ri, stat));
}

template <typename NFA>
Delgado_Morais<NFA>::~Delgado_Morais() {
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__CURSORS__DELGADO_MORAIS_HPP */


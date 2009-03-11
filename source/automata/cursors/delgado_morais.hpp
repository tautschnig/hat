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

		/*! \brief Destructor
		*/
		virtual ~Delgado_Morais();

	private:
		NFA const& m_nfa;
		Regexp_Index const& m_ri;

		::std::multimap< uint64_t, typename NFA::state_type > m_state_degrees;
		::std::map< typename NFA::state_type, typename ::std::multimap< uint64_t, typename NFA::state_type >::iterator > m_reverse_map;
		typename ::std::multimap< uint64_t, typename NFA::state_type >::iterator m_q_iter;
	
		typedef ::std::map< typename NFA::state_type, ::std::pair< int, int > > in_out_deg_t;
		in_out_deg_t m_in_out_deg;

		uint64_t compute_d_m(state_type const& v, int in, int out, Statistics_Visitor & stat) const;
		void update(state_type const& v, uint64_t val);

		Delgado_Morais(const Self& rhs);
		Self& operator=(const Self& rhs);


};

template <typename NFA>
uint64_t Delgado_Morais<NFA>::compute_d_m(Delgado_Morais<NFA>::state_type const& v, int in, int out, Statistics_Visitor & stat) const {
	uint64_t sum(0);
	if (0 == in || 0 == out) return 0;
	
	uint64_t W_loop(0);
			
	typename NFA::edges_type in_edges(m_nfa.delta2_backwards(v));
	typename NFA::edges_type out_edges(m_nfa.delta2(v));

	for (typename NFA::edges_type::const_iterator iter(out_edges.begin());
			iter != out_edges.end(); ++iter) {
		if (v == iter->second) {
			// add to loop weight
			m_ri.to_regexp(iter->first)->accept(&stat);
			W_loop += stat.get_num_letters();
			continue;
		}

		if (1 >= in) continue;
		m_ri.to_regexp(iter->first)->accept(&stat);
		sum += (in - 1) * stat.get_num_letters();
	}

	for (typename NFA::edges_type::const_iterator iter(in_edges.begin());
			iter != in_edges.end(); ++iter) {
		if (v == iter->second) {
			continue;
		}

		if (1 >= out) continue;
		m_ri.to_regexp(iter->first)->accept(&stat);
		sum += (out - 1) * stat.get_num_letters();
	}

	sum += W_loop * ((in * out) - 1);
	// ::std::cerr << "Finalizing " << v << ": in=" << in << " out=" << out << " Wloop=" << W_loop << ::std::endl;
	// ::std::cerr << "New weight of " << v << " is " << sum << ::std::endl;
	return sum;
}

template <typename NFA>
Delgado_Morais<NFA>::Delgado_Morais(NFA const& nfa, Regexp_Index const& ri)
: m_nfa(nfa), m_ri(ri) {
	Statistics_Visitor stat;
	
	for (typename NFA::const_iterator iter(m_nfa.begin()); iter != m_nfa.end(); ++iter) {
		typename in_out_deg_t::iterator entry1(m_in_out_deg.find(*iter));
		if (entry1 == m_in_out_deg.end()) entry1 = m_in_out_deg.insert(
				::std::make_pair(*iter, ::std::make_pair(0, 0))).first;
		for (typename NFA::edges_type::const_iterator iter2(m_nfa.delta2(*iter).begin());
				iter2 != m_nfa.delta2(*iter).end(); ++iter2) {
			if (*iter == iter2->second) continue; // no loops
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
					m_state_degrees.insert(::std::make_pair(compute_d_m(iter->first,
								iter->second.first, iter->second.second, stat),
							iter->first))));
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
	
	typename in_out_deg_t::iterator io_entry_src(m_in_out_deg.find(src));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_src != m_in_out_deg.end());
	typename in_out_deg_t::iterator io_entry_aim(m_in_out_deg.find(aim));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_aim != m_in_out_deg.end());
	if (src != aim) {
		++(io_entry_src->second.second);
		++(io_entry_aim->second.first);
	}

	update(src, compute_d_m(src, io_entry_src->second.first, io_entry_src->second.second, stat));
	if (src != aim) update(aim, compute_d_m(aim, io_entry_aim->second.first, io_entry_aim->second.second, stat));
}

template <typename NFA>
void Delgado_Morais<NFA>::del_trans(state_type const src, state_type const aim) {
	Statistics_Visitor stat;
	
	typename in_out_deg_t::iterator io_entry_src(m_in_out_deg.find(src));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_src != m_in_out_deg.end());
	typename in_out_deg_t::iterator io_entry_aim(m_in_out_deg.find(aim));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, io_entry_aim != m_in_out_deg.end());
	if (src != aim) {
		--(io_entry_src->second.second);
		--(io_entry_aim->second.first);
	}
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Violated_Invariance, io_entry_src->second.second >= 0);
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Violated_Invariance, io_entry_aim->second.first >= 0);

	update(src, compute_d_m(src, io_entry_src->second.first, io_entry_src->second.second, stat));
	if (src != aim) update(aim, compute_d_m(aim, io_entry_aim->second.first, io_entry_aim->second.second, stat));
}

template <typename NFA>
Delgado_Morais<NFA>::~Delgado_Morais() {
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__CURSORS__DELGADO_MORAIS_HPP */


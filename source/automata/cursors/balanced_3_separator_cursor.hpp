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

#ifndef AUTOMATA__CURSORS__BALANCED_3_SEPARATOR_CURSOR_HPP
#define AUTOMATA__CURSORS__BALANCED_3_SEPARATOR_CURSOR_HPP

/*! \file automata/cursors/balanced_3_separator_cursor.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Wed Mar 11 13:20:55 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/cursors/state_elimination_cursor.hpp>
#include <astl/include/concept.h>
#include <map>
#include <set>
#include <list>
#include <vector>
#include <iostream>

extern "C" {
#include <planar/subsetRem.h>
}

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

template <typename NFA>
class Balanced_3_Separator_Cursor : public ::astl::cursor_concept, public State_Elimination_Cursor<NFA> {
		typedef Balanced_3_Separator_Cursor<NFA> Self;
	public:
		typedef typename NFA::char_type char_type;
		typedef typename NFA::state_type state_type;
		typedef typename NFA::tag_type tag_type;

		Balanced_3_Separator_Cursor(NFA const& nfa);
  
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
		virtual ~Balanced_3_Separator_Cursor();

	private:
		NFA const& m_nfa;

		::std::list< typename NFA::state_type > m_state_permutation;
		typename ::std::list< typename NFA::state_type >::iterator m_q_iter;

		Balanced_3_Separator_Cursor(const Self& rhs);
		Self& operator=(const Self& rhs);


};

template <typename NFA>
Balanced_3_Separator_Cursor<NFA>::Balanced_3_Separator_Cursor(NFA const& nfa)
: m_nfa(nfa) {

	::std::set< typename NFA::state_type > planarity_unknown;
	for (typename NFA::const_iterator iter(m_nfa.begin()); iter != m_nfa.end(); ++iter) {
		if (1 == *iter || 2 == *iter) continue; // skip initial/final states
		planarity_unknown.insert(*iter);
	}

	while (!planarity_unknown.empty()) {
		typedef ::std::map< typename NFA::state_type, ::std::set< typename NFA::state_type > > in_out_deg_t;
		in_out_deg_t in_out_deg;

		for (typename ::std::set< typename NFA::state_type >::const_iterator iter(planarity_unknown.begin());
				iter != planarity_unknown.end(); ++iter) {
			typename in_out_deg_t::iterator entry1(in_out_deg.find(*iter));
			if (entry1 == in_out_deg.end()) entry1 = in_out_deg.insert(
					::std::make_pair(*iter, ::std::set< typename NFA::state_type >())).first;
			for (typename NFA::edges_type::const_iterator iter2(m_nfa.delta2(*iter).begin());
					iter2 != m_nfa.delta2(*iter).end(); ++iter2) {
				if (*iter == iter2->second) continue; // no loops
				if (planarity_unknown.end() == planarity_unknown.find(iter2->second)) continue; // only consider remaining subset
				typename in_out_deg_t::iterator entry2(in_out_deg.find(iter2->second));
				if (entry2 == in_out_deg.end()) entry2 = in_out_deg.insert(
						::std::make_pair(iter2->second, ::std::set< typename NFA::state_type >())).first;
				entry1->second.insert(iter2->second);
				entry2->second.insert(*iter);
			}
		}

		Vertex * G(initGraph(m_nfa.state_count()));
		for (typename in_out_deg_t::const_iterator iter(in_out_deg.begin());
				iter != in_out_deg.end(); ++iter) {
			G[iter->first-1].degree = iter->second.size();
			G[iter->first-1].adjVerts = (int*)malloc(sizeof(int)*G[iter->first-1].degree);
			size_t i(0);
			for (typename ::std::set< typename NFA::state_type >::const_iterator adj_iter(iter->second.begin());
					adj_iter != iter->second.end(); ++adj_iter, ++i)
				G[iter->first-1].adjVerts[i] = *adj_iter - 1;
		}

		initMembers(G, m_nfa.state_count());
		initAdjLists(G, m_nfa.state_count());
		subsetRemove(G, m_nfa.state_count(), 0);

		::std::set< typename NFA::state_type > planar;
		for (typename in_out_deg_t::const_iterator iter(in_out_deg.begin());
				iter != in_out_deg.end(); ++iter) {
			if (KNOWN == G[iter->first-1].member) {
				planar.insert(iter->first);
				planarity_unknown.erase(iter->first);
			}
		}
		killGraph(G, m_nfa.state_count());

		// ::std::cerr << "Planar subset has size " << planar.size() << ::std::endl;
		::std::list< typename NFA::state_type > state_permuation_local;

		while (planar.size() > 2) {
			// compute balanced 3 separator
			// outer: for each subset X of V having size at most 3
			//   run a BFS on G[V \setminus X] to determine CCs
			//   for each(connected component C of G[V \setminus X])
			//     if |C| > 1/2 |V\setminus X| then
			//       X is not a 3 separator.
			//       break outer;
			//     fi
			//   rof
			// rof
			::std::set< typename NFA::state_type > candidate;
			for (typename ::std::set< typename NFA::state_type >::const_iterator i1(planar.begin());
					i1 != planar.end() && 1 != candidate.size(); ++i1) {
				for (typename ::std::set< typename NFA::state_type >::const_iterator i2((++i1)--);
						i2 != planar.end() && 1 != candidate.size(); ++i2) {
					for (typename ::std::set< typename NFA::state_type >::const_iterator i3((++i2)--);
							i3 != planar.end() && 1 != candidate.size(); ++i3) {
						int Xstart(0);
						if (i1 != planar.begin()) Xstart = 6;
						else if (i2 != ++planar.begin()) Xstart = 5;
						else if (i3 != ++(++planar.begin())) Xstart = 2;
						for (int Xc(Xstart); Xc < 7 && 1 != candidate.size(); ++Xc) {
							::std::set< typename NFA::state_type > separator;
							::std::vector< int > seen(m_nfa.state_count(), 0);
							switch (Xc) {
								case 0:
									if (i1 != planar.begin()) continue;
									// ::std::cerr << "Trying sep " << *i1 << ::std::endl;
									separator.insert(*i1);
									seen[*i1-1] = 1;
									break;
								case 1:
									// ::std::cerr << "Trying sep " << *i2 << ::std::endl;
									separator.insert(*i2);
									seen[*i2-1] = 1;
									break;
								case 2:
									// ::std::cerr << "Trying sep " << *i3 << ::std::endl;
									separator.insert(*i3);
									seen[*i3-1] = 1;
									break;
								case 3:
									if (!candidate.empty() && candidate.size() <= 2) continue;
									// ::std::cerr << "Trying sep " << *i1 << "," << *i2 << ::std::endl;
									separator.insert(*i1);
									seen[*i1-1] = 1;
									separator.insert(*i2);
									seen[*i2-1] = 1;
									break;
								case 4:
									if (!candidate.empty() && candidate.size() <= 2) continue;
									// ::std::cerr << "Trying sep " << *i1 << "," << *i3 << ::std::endl;
									separator.insert(*i1);
									seen[*i1-1] = 1;
									separator.insert(*i3);
									seen[*i3-1] = 1;
									break;
								case 5:
									if (!candidate.empty() && candidate.size() <= 2) continue;
									// ::std::cerr << "Trying sep " << *i2 << "," << *i3 << ::std::endl;
									separator.insert(*i2);
									seen[*i2-1] = 1;
									separator.insert(*i3);
									seen[*i3-1] = 1;
									break;
								default:
									if (!candidate.empty() && candidate.size() <= 3) continue;
									// ::std::cerr << "Trying sep " << *i1 << "," << *i2 << "," << *i3 << ::std::endl;
									separator.insert(*i1);
									seen[*i1-1] = 1;
									separator.insert(*i2);
									seen[*i2-1] = 1;
									separator.insert(*i3);
									seen[*i3-1] = 1;
									break;
							}

							::std::list< typename NFA::state_type > queue;
							bool ok(true);
							for (typename ::std::set< typename NFA::state_type >::const_iterator bfs_root(planar.begin());
									bfs_root != planar.end() && ok; ++bfs_root) {
								if (seen[*bfs_root-1]) continue;
								queue.push_back(*bfs_root);
								size_t CC_size(0);
								while (!queue.empty()) {
									if (seen[queue.front()-1]) { // we might have duplicates on the queue
										queue.pop_front();
										continue;
									}
									seen[queue.front()-1] = 1;
									++CC_size;
									typename in_out_deg_t::const_iterator entry(in_out_deg.find(queue.front()));
									queue.pop_front();
									for (typename ::std::set< typename NFA::state_type >::const_iterator adj(entry->second.begin());
											adj != entry->second.end(); ++adj) {
										if (0 == seen[*adj-1] && planar.end() != planar.find(*adj)) queue.push_back(*adj);
									}
								}
								if (CC_size > (planar.size() - separator.size())/2) ok = false;
							}
							if (ok) {
								candidate.swap(separator);
								break;
							}
						}
					}
				}
			}
			// ::std::cerr << "Separator: ";
			while (!candidate.empty()) {
				// ::std::cerr << *(--candidate.end()) << ",";
				planar.erase(*(--candidate.end()));
				state_permuation_local.push_front(*(--candidate.end()));
				candidate.erase(--(candidate.end()));
			}
			// ::std::cerr << ::std::endl;
		}


		while (!planar.empty()) {
			state_permuation_local.push_front(*(--planar.end()));
			planar.erase(--(planar.end()));
		}

		while (!state_permuation_local.empty()) {
			m_state_permutation.push_back(state_permuation_local.front());
			state_permuation_local.pop_front();
		}
	}
	
	m_q_iter = m_state_permutation.begin();
}

template <typename NFA>
typename Balanced_3_Separator_Cursor<NFA>::state_type Balanced_3_Separator_Cursor<NFA>::src() const {
	return *m_q_iter;
}

template <typename NFA>
bool Balanced_3_Separator_Cursor<NFA>::sink() const {
	return NFA::null_state == *m_q_iter;
}

template <typename NFA>
typename Balanced_3_Separator_Cursor<NFA>::state_type Balanced_3_Separator_Cursor<NFA>::sink_state() const {
	return NFA::null_state;
}

template <typename NFA>
bool Balanced_3_Separator_Cursor<NFA>::forward() {
	if (m_q_iter != m_state_permutation.end()) ++m_q_iter;
	return m_q_iter != m_state_permutation.end();
}

template <typename NFA>
bool Balanced_3_Separator_Cursor<NFA>::src_final() const {
	return m_nfa.final(*m_q_iter);
}

template <typename NFA>
typename Balanced_3_Separator_Cursor<NFA>::tag_type const& Balanced_3_Separator_Cursor<NFA>::src_tag() const {
	return m_nfa.tag(*m_q_iter);
}

template <typename NFA>
bool Balanced_3_Separator_Cursor<NFA>::exists(Balanced_3_Separator_Cursor<NFA>::char_type const& a) const {
	return m_nfa.delta1(*m_q_iter, a) != NFA::null_state;
}

template <typename NFA>
void Balanced_3_Separator_Cursor<NFA>::add_trans(state_type const src, state_type const aim) {
}

template <typename NFA>
void Balanced_3_Separator_Cursor<NFA>::del_trans(state_type const src, state_type const aim) {
}

template <typename NFA>
Balanced_3_Separator_Cursor<NFA>::~Balanced_3_Separator_Cursor() {
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__CURSORS__BALANCED_3_SEPARATOR_CURSOR_HPP */


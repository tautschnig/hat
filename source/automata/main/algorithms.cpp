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

/*! \file automata/main/algorithms.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 16 16:43:25 CET 2009
*/

#include <automata/main/algorithms.hpp>
#include <automata/config/annotations.hpp>

#include <automata/regexp/regexp_index.hpp>
#include <automata/regexp/atomic_regexp.hpp>
#include <automata/regexp/concat_regexp.hpp>
#include <automata/regexp/alternative_regexp.hpp>
#include <automata/regexp/kleene_regexp.hpp>

#include <automata/regexp/simplify_visitor.hpp>

#include <automata/cursors/state_elimination_cursor.hpp>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

NFA_To_RE_NFA::NFA_To_RE_NFA(::astl::NFA_mmap< ::astl::ASCII > const& nfa,
		NFA_Mmap_Backedge< Regexp_Index > & re_nfa,
		Regexp_Index & ri) :
	m_nfa(nfa), m_re_nfa(re_nfa), m_ri(ri) {
}

void NFA_To_RE_NFA::convert(bool merge) {
	// convert the automaton to an automaton over regular expressions
	// our parser guarantees that the initial state is 1 and the (only)
	// final state is 2
	m_re_nfa.initial().insert(m_re_nfa.new_state());
	m_re_nfa.final(m_re_nfa.new_state()) = 1;
	for (::astl::NFA_mmap< ::astl::ASCII >::const_iterator iter(m_nfa.begin());
			iter != m_nfa.end(); ++iter) {
		while (m_re_nfa.state_count() < *iter) m_re_nfa.new_state();
		::astl::NFA_mmap< ::astl::ASCII >::edges_type out_edges(m_nfa.delta2(*iter));
		for (::astl::NFA_mmap< ::astl::ASCII >::edges_type::const_iterator out_iter(out_edges.begin());
				out_iter != out_edges.end(); ++out_iter) {
			while (m_re_nfa.state_count() < out_iter->second) m_re_nfa.new_state();

			AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, !first.aim_final() || first.aim() == 2);
			Regexp * re(0);
			if (0==out_iter->first) re = Epsilon::Factory::instance().create();
			else {
				m_input_alphabet.insert(out_iter->first);
				re = Atomic_Regexp<char>::Factory::instance().create(out_iter->first);
			}
			////////// check for multiple src-aim edges and replace them by
			////////// a single regexp
			::std::set<Regexp *, Regexp_Lt_Compare> alt_candidates;
			NFA_Mmap_Backedge< Regexp_Index >::edges_type alt_edges(m_re_nfa.delta2(*iter));
			for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator alt_iter(alt_edges.begin());
					alt_iter != alt_edges.end(); ) {
				if (alt_iter->second != out_iter->second) { ++alt_iter; continue; }
				alt_candidates.insert(m_ri.to_regexp(alt_iter->first));
				NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator alt_iter_bak(alt_iter);
				++alt_iter;
				m_re_nfa.del_trans(*iter, alt_iter_bak->first, alt_iter_bak->second);
			}
			if (merge && !alt_candidates.empty()) {
				alt_candidates.insert(re);
				Regexp * edge_r(Alternative_Regexp::Factory::instance().create(alt_candidates));
				m_re_nfa.set_trans(*iter, m_ri.to_index(edge_r), out_iter->second);
			} else {
				m_re_nfa.set_trans(*iter, m_ri.to_index(re), out_iter->second);
			}
		}
	}
}

size_t NFA_To_RE_NFA::get_alphabet_size() const {
	return m_input_alphabet.size();
}


Rijk::Rijk(NFA_Mmap_Backedge< Regexp_Index > & nfa,
			Regexp_Index & ri,
			State_Elimination_Cursor< NFA_Mmap_Backedge< Regexp_Index > > & cursor) :
	m_nfa(nfa), m_ri(ri), m_cursor(cursor) {
}

void Rijk::rijk(bool simplify, bool verbose) {
	do {
		// skip initial and final state
		if (1==m_cursor.src() || m_nfa.final(m_cursor.src())) continue;

		(verbose) && ::std::cerr << "Eliminating state " << m_cursor.src() << " (" << (m_nfa.state_count() - 2) << " states left)" << ::std::endl;

		NFA_Mmap_Backedge< Regexp_Index >::edges_type in_edges(m_nfa.delta2_backwards(m_cursor.src()));
		NFA_Mmap_Backedge< Regexp_Index >::edges_type out_edges(m_nfa.delta2(m_cursor.src()));
		// identify local loops
		::std::set<Regexp *, Regexp_Lt_Compare> candidates;
		candidates.insert(Emptyset::Factory::instance().create());
		for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(in_edges.begin());
				iter != in_edges.end(); ) {
			if (iter->second == m_cursor.src()) {
				candidates.insert(m_ri.to_regexp(iter->first));
				NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter_bak(iter);
				++iter;
				m_nfa.del_trans(iter_bak->second, iter_bak->first, iter_bak->second);
				m_cursor.del_trans(iter_bak->second, iter_bak->second);
			} else {
				++iter;
			}
		}
		// no outgoing edges anymore?
		if (out_edges.empty()) {
			for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(in_edges.begin());
					iter != in_edges.end(); ) {
				NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter_bak(iter);
				++iter;
				m_nfa.del_trans(iter_bak->second, iter_bak->first, m_cursor.src());
				m_cursor.del_trans(iter_bak->second, m_cursor.src());
			}
			m_nfa.del_state(m_cursor.src());
			continue;
		}

		Regexp * loop_re_stared = Kleene_Regexp::Factory::instance().create(
				Alternative_Regexp::Factory::instance().create(candidates));
		if (simplify) {
			Simplify_Visitor v;
			do {
				v.reset();
				loop_re_stared->accept(&v);
				loop_re_stared = v.swap(v.has_simplifications()?loop_re_stared:0);
			} while (v.has_simplifications());
		}
		loop_re_stared->incr_ref_count(); // make sure loop_re does not get destroyed when destroying in_edge_re
		// no local loops, do forall inedges, forall outedges
		for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(in_edges.begin());
				iter != in_edges.end(); ) {
			Regexp * in_edge_re( Concat_Regexp::Factory::instance().create(
						m_ri.to_regexp(iter->first), loop_re_stared));
			/*if (simplify) {
			//::std::cerr << "Simplify: " << *in_edge_re << ::std::flush;
			Simplify_Visitor v;
			do {
			v.reset();
			in_edge_re->accept(&v);
			in_edge_re = v.swap(v.has_simplifications()?in_edge_re:0);
			//::std::cerr << " -> " << *in_edge_re << ::std::flush;
			} while (v.has_simplifications());
			//::std::cerr << ::std::endl;
			}*/
			in_edge_re->incr_ref_count(); // make sure in_edge_re does not get destroyed by simplifications
			for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter2(out_edges.begin());
					iter2 != out_edges.end(); ++iter2) {
				// first find all edges from iter->second to iter2->second
				::std::set<Regexp *, Regexp_Lt_Compare> alt_candidates;
				NFA_Mmap_Backedge< Regexp_Index >::edges_type alt_edges(m_nfa.delta2(iter->second));
				for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter3(alt_edges.begin());
						iter3 != alt_edges.end(); ) {
					if (iter3->second != iter2->second) { ++iter3; continue; }
					alt_candidates.insert(m_ri.to_regexp(iter3->first));
					NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter3_bak(iter3);
					++iter3;
					m_nfa.del_trans(iter->second, iter3_bak->first, iter3_bak->second);
					m_cursor.del_trans(iter->second, iter3_bak->second);
				}
				alt_candidates.insert(Concat_Regexp::Factory::instance().create(
							in_edge_re, m_ri.to_regexp(iter2->first)));
				Regexp * edge_r(Alternative_Regexp::Factory::instance().create(alt_candidates));
				/*if (simplify) {
				//::std::cerr << "Simplify: " << *edge_r << ::std::flush;
				Simplify_Visitor v;
				do {
				v.reset();
				edge_r->accept(&v);
				edge_r = v.swap(v.has_simplifications()?edge_r:0);
				//::std::cerr << " -> " << *edge_r << ::std::flush;
				} while (v.has_simplifications());
				//::std::cerr << ::std::endl;
				}*/
				m_nfa.set_trans(iter->second, m_ri.to_index(edge_r), iter2->second);
				m_cursor.add_trans(iter->second, iter2->second);
			}

			NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter_bak(iter);
			++iter;

			m_nfa.del_trans(iter_bak->second, iter_bak->first, m_cursor.src());
			m_cursor.del_trans(iter_bak->second, m_cursor.src());

			in_edge_re->decr_ref_count();
			in_edge_re->destroy();

		}

		loop_re_stared->decr_ref_count();
		loop_re_stared->destroy();
		for (NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter(out_edges.begin());
				iter != out_edges.end(); ) {
			NFA_Mmap_Backedge< Regexp_Index >::edges_type::const_iterator iter_bak(iter);
			++iter;
			m_nfa.del_trans(m_cursor.src(), iter_bak->first, iter_bak->second);
			m_cursor.del_trans(m_cursor.src(), iter_bak->second);
		}
		m_nfa.del_state(m_cursor.src());

	} while (m_cursor.forward());
}

AUTOMATA_NAMESPACE_END;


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

/*! \file automata/regexp/simplify_visitor.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:08:36 CET 2009
*/

#include <automata/regexp/simplify_visitor.hpp>
#include <automata/config/annotations.hpp>

#include <diagnostics/basic_exceptions/violated_invariance.hpp>
#include <diagnostics/basic_exceptions/not_implemented.hpp>

#include <automata/regexp/atomic_regexp.hpp>
#include <automata/regexp/alternative_regexp.hpp>
#include <automata/regexp/concat_regexp.hpp>
#include <automata/regexp/kleene_regexp.hpp>

AUTOMATA_NAMESPACE_BEGIN;

Simplify_Visitor::Simplify_Visitor()
	: m_modified(false), m_top(0) {}

Simplify_Visitor::~Simplify_Visitor() {
	if (m_modified && m_top) m_top->destroy();
}

void Simplify_Visitor::reset() {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, m_stack.size() <= 1);
	m_stack.clear();
	m_cache.clear();
	m_reverse_cache.clear();
	if (m_modified && m_top) m_top->destroy();
	m_modified = false;
	m_top = 0;
}

bool Simplify_Visitor::cached( Regexp const * r) {
	::std::map<Regexp const *, ::std::pair< Regexp *, regexp_op_t >,
		Regexp_Lt_Compare >::const_iterator entry(m_cache.find(r));
	if (m_cache.end() != entry) {
		m_top = entry->second.first;
		m_stack.push_back(entry->second.second);
		return true;
	}
	return false;
}
		
void Simplify_Visitor::update_cache(Regexp const * r) {
	cache_t::iterator entry(m_cache.find(r));
	if (m_cache.end() != entry) {
		if (entry->second.first == m_top) return;
		m_cache.erase(entry);
		::std::pair< ::std::multimap<Regexp *, cache_t::iterator>::iterator,
			::std::multimap<Regexp *, cache_t::iterator>::iterator > iters(
					m_reverse_cache.equal_range(m_top));
		for (;iters.first != iters.second && iters.first->second != entry; ++(iters.first));
		m_reverse_cache.erase(iters.first);
	}
	m_reverse_cache.insert(::std::make_pair(m_top, m_cache.insert(
					::std::make_pair(r,
						::std::make_pair(m_top, m_stack.back()))).first));
}

void Simplify_Visitor::prune_cache(Regexp * r) {
	::std::pair< ::std::multimap<Regexp *, cache_t::iterator>::iterator,
		::std::multimap<Regexp *, cache_t::iterator>::iterator > iters(
				m_reverse_cache.equal_range(r));
	for (;iters.first != iters.second;) {
		m_cache.erase(iters.first->second);
		m_reverse_cache.erase((iters.first)++);
	}
}

void Simplify_Visitor::visit( Atomic_Regexp_Interface const* n ) {
	if (cached(n)) return;
	
	m_top = n->copy();
	m_stack.push_back(n->is_emptyset()?EMPTYSET:(n->is_epsilon()?EPSILON:ATOMIC));

	update_cache(n);
}

void Simplify_Visitor::visit( Concat_Regexp const* n ) {
	if (cached(n)) return;
	
	m_stack.push_back(CONCAT);
	n->get_first()->accept(this);
	Regexp * first(m_top);
	regexp_op_t t_first(m_stack.back()); m_stack.pop_back();
	n->get_next()->accept(this);
	Regexp * next(m_top);
	regexp_op_t t_next(m_stack.back()); m_stack.pop_back();

	// check for \emptyset.r or r.\emptyset and r.\epsilon or \epsilon.r
	if (EMPTYSET == t_first || EPSILON == t_next) {
		if (next->destroy()) prune_cache(next);
		m_top = first;
		m_stack.pop_back(); m_stack.push_back(t_first);
		m_modified = true;
		update_cache(n);
		return;
	}
	if (EMPTYSET == t_next || EPSILON == t_first) {
		if (first->destroy()) prune_cache(first);
		m_top = next;
		m_stack.pop_back(); m_stack.push_back(t_next);
		m_modified = true;
		update_cache(n);
		return;
	}

	// see whether this is (r*.s*)*
	if (KLEENE == t_first && KLEENE == t_next &&
			m_stack.size() > 1 && KLEENE == *(++(m_stack.rbegin()))) {
		// make it (r* + s*)* and have that simplified in the next run
		m_top = Alternative_Regexp::Factory::instance().create(first, next);
		m_stack.pop_back(); m_stack.push_back(ALTERNATIVE);
		m_modified = true;
	} else {
		m_top = Concat_Regexp::Factory::instance().create(first, next);
	}

	update_cache(n);
}

void Simplify_Visitor::visit( Alternative_Regexp const* n ) {
	if (cached(n)) return;

	m_stack.push_back(ALTERNATIVE);
	::std::set<Regexp *, Regexp_Lt_Compare> candidates;
	::std::set<Regexp *> maybe_destroy;
	bool has_epsilon(false);
	regexp_op_t t_first(EMPTYSET);
	for (::std::set< Regexp *, Regexp_Lt_Compare >::const_iterator iter(n->get_children().begin());
			iter != n->get_children().end(); ++iter) {
		(*iter)->accept(this);
		Regexp * child(m_top);
		regexp_op_t t_child(m_stack.back()); m_stack.pop_back();
		switch (t_child) {
			case EMPTYSET:
				m_modified = true;
				if (child->destroy()) prune_cache(child);
				continue;
			case EPSILON:
				has_epsilon = true;
				if (child->destroy()) prune_cache(child);
				continue;
			case ALTERNATIVE:
				m_modified = true;
				{
					Alternative_Regexp * c(dynamic_cast<Alternative_Regexp *>(child));
					for (::std::set< Regexp *, Regexp_Lt_Compare >::const_iterator iterc(c->get_children().begin());
							iterc != c->get_children().end(); ++iterc)
						candidates.insert(*iterc);
				}
				maybe_destroy.insert(child);
				break;
			default:
				if (candidates.empty()) {
					t_first = t_child;
				} 
				// plain copy - may only result in modified object if any of the
				// above caused modifications
				candidates.insert(candidates.end(), child);
				maybe_destroy.insert(child);
		}
	}
	
	// \emptyset or \epsilon only
	if (candidates.empty()) {
		m_modified = true;
		if (!has_epsilon) {
			m_stack.pop_back(); m_stack.push_back(EMPTYSET);
			m_top = Emptyset::Factory::instance().create();
		} else {
			m_top = Epsilon::Factory::instance().create();
			m_stack.pop_back(); m_stack.push_back(EPSILON);
		}
		update_cache(n);
		return;
	}

	// check for (\epsilon + r)*
	if (has_epsilon) {
		if (KLEENE == *(++(m_stack.rbegin()))) {
			m_modified = true;
		} else {
			candidates.insert(Epsilon::Factory::instance().create());
		}
	}
	
	if (candidates.size() == 1) {
		m_modified = true;
		m_top = *candidates.begin();
		m_stack.pop_back(); m_stack.push_back(t_first);
	} else {
		m_top = Alternative_Regexp::Factory::instance().create(candidates);
	}

	m_top->incr_ref_count();
	for (::std::set<Regexp *>::iterator iter(maybe_destroy.begin());
			iter != maybe_destroy.end(); ++iter)
		if ((*iter)->destroy()) prune_cache(*iter);
	m_top->decr_ref_count();

	update_cache(n);
}

void Simplify_Visitor::visit( Kleene_Regexp const* n ) {
	if (cached(n)) return;
	
	m_stack.push_back(KLEENE);
	n->get_child()->accept(this);
	regexp_op_t t_child(m_stack.back()); m_stack.pop_back();
	// check for \emptyset*
	if (EMPTYSET == t_child) {
		if (m_top->destroy()) prune_cache(m_top);
		m_top = Epsilon::Factory::instance().create();
		m_stack.pop_back(); m_stack.push_back(EPSILON);
		m_modified = true;
		update_cache(n);
		return;
	}
	// check for \epsilon*
	if (EPSILON == t_child) {
		m_stack.pop_back(); m_stack.push_back(EPSILON);
		m_modified = true;
		update_cache(n);
		return;
	}

	// check whether we have (m_top*)* or (m_top* + s)*
	bool found(false);
	// should be const_reverse_iterator, but some STL implementations are broken
	// wrt. != and const_reverse_iterator
	for (::std::vector< regexp_op_t >::reverse_iterator riter( ++(m_stack.rbegin()) );
			riter != m_stack.rend(); ++riter) {
		switch (*riter) {
			case KLEENE:
				found = true;
				break;
			case ALTERNATIVE:
				continue;
			default:
				AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, CONCAT == *riter);
				break;
		}
		break;
	}
	if (!found) {
		m_top = Kleene_Regexp::Factory::instance().create(m_top);
	} else {
		m_stack.pop_back(); m_stack.push_back(t_child);
		m_modified = true;
	}

	update_cache(n);
}
		
void Simplify_Visitor::visit( Atomic_Regexp_Interface const* n ) const {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false);
}
void Simplify_Visitor::visit( Concat_Regexp const* n ) const {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false);
}
void Simplify_Visitor::visit( Alternative_Regexp const* n ) const {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false);
}
void Simplify_Visitor::visit( Kleene_Regexp const* n ) const {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false);
}

		
AUTOMATA_NAMESPACE_END;


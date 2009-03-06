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

bool Regexp_Lt_Compare::operator()(Regexp const * a, Regexp const* b) {
	return (*a <= *b) && !(*b <= *a);
}

bool Regexp_Lt_Compare::operator()(::std::pair<Regexp *, regexp_op_t> const& a, ::std::pair<Regexp *, regexp_op_t> const& b) {
	return this->operator()(a.first, b.first);
}
		
Simplify_Visitor::Simplify_Visitor()
	: m_modified(false), m_top(0) {}

Simplify_Visitor::~Simplify_Visitor() {
	if (m_top) m_top->destroy();
}

void Simplify_Visitor::reset() {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, m_stack.size() <= 1);
	m_stack.clear();
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, m_alternatives_eq_stack.empty());
	assert(m_alternatives_eq_stack.empty());
	m_modified = false;
	if (m_top) m_top->destroy();
	m_top = 0;
}

void Simplify_Visitor::visit( Atomic_Regexp_Interface const* n ) {
	m_top = n->copy();
	m_stack.push_back(n->is_emptyset()?EMPTYSET:(n->is_epsilon()?EPSILON:ATOMIC));
}

void Simplify_Visitor::visit( Concat_Regexp const* n ) {
	m_stack.push_back(CONCAT);
	n->get_first()->accept(this);
	Regexp * first(m_top);
	regexp_op_t t_first(m_stack.back()); m_stack.pop_back();
	n->get_next()->accept(this);
	Regexp * next(m_top);
	regexp_op_t t_next(m_stack.back()); m_stack.pop_back();

	// check for \emptyset.r or r.\emptyset and r.\epsilon or \epsilon.r
	if (EMPTYSET == t_first || EPSILON == t_next) {
		next->destroy();
		m_top = first;
		m_stack.pop_back(); m_stack.push_back(t_first);
		m_modified = true;
		return;
	}
	if (EMPTYSET == t_next || EPSILON == t_first) {
		first->destroy();
		m_top = next;
		m_stack.pop_back(); m_stack.push_back(t_next);
		m_modified = true;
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
}

void Simplify_Visitor::visit( Alternative_Regexp const* n ) {
	// prepare for recursive check for X + X
	bool our_set(false);
	if (m_stack.empty() || ALTERNATIVE != *m_stack.rbegin()) {
		our_set = true;
		m_alternatives_eq_stack.push_back(::std::set< ::std::pair<Regexp *, regexp_op_t>, Regexp_Lt_Compare >());
	}

	m_stack.push_back(ALTERNATIVE);
	n->get_left()->accept(this);
	Regexp * left(m_top);
	regexp_op_t t_left(m_stack.back()); m_stack.pop_back();
	n->get_right()->accept(this);
	Regexp * right(m_top);
	regexp_op_t t_right(m_stack.back()); m_stack.pop_back();
	// dummy rebuild, may be destroyed later on
	m_top = Alternative_Regexp::Factory::instance().create(left, right);

	// recursive check for X + X
	if (t_left != ALTERNATIVE &&
			!m_alternatives_eq_stack.back().insert(::std::make_pair(left, t_left)).second) {
		m_modified = true;
	}
	if (t_right != ALTERNATIVE &&
			!m_alternatives_eq_stack.back().insert(::std::make_pair(right, t_right)).second) {
		m_modified = true;
	}
	
	if (!our_set) return;
	
	// construct an ordered and minimal sum expression
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, !m_alternatives_eq_stack.back().empty());
	if (EMPTYSET == m_alternatives_eq_stack.back().begin()->second)
		m_alternatives_eq_stack.back().erase(m_alternatives_eq_stack.back().begin());
	// \emptyset only
	if (m_alternatives_eq_stack.back().empty()) {
		m_top->destroy();
		m_modified = true;
		m_alternatives_eq_stack.pop_back();
		m_stack.pop_back(); m_stack.push_back(EMPTYSET);
		m_top = Emptyset::Factory::instance().create();
		return;
	}

	// check for (\epsilon + r)*
	if (EPSILON == m_alternatives_eq_stack.back().begin()->second &&
			m_alternatives_eq_stack.back().size() > 1 &&
			m_stack.size() > 1 && KLEENE == *(++(m_stack.rbegin()))) {
		m_alternatives_eq_stack.back().erase(m_alternatives_eq_stack.back().begin());
		m_modified = true;
	}

	// X only?
	if (1 == m_alternatives_eq_stack.back().size()) {
		m_alternatives_eq_stack.back().begin()->first->incr_ref_count();
		m_top->destroy();
		m_alternatives_eq_stack.back().begin()->first->decr_ref_count();
		m_modified = true;
		m_top = m_alternatives_eq_stack.back().begin()->first;
		m_stack.pop_back(); m_stack.push_back(m_alternatives_eq_stack.back().begin()->second);
	} else if (m_modified) {
		Regexp * prev_m_top(m_top);
		// should be const_reverse_iterator, but some STL implementations are broken
		// wrt. != and const_reverse_iterator
		::std::set< ::std::pair< Regexp *, regexp_op_t >, Regexp_Lt_Compare >::reverse_iterator riter(
					m_alternatives_eq_stack.back().rbegin());
		m_top = Alternative_Regexp::Factory::instance().create((++riter)->first,
				m_alternatives_eq_stack.back().rbegin()->first);
		++riter;
		for (; riter != m_alternatives_eq_stack.back().rend(); ++riter) {
			m_top = Alternative_Regexp::Factory::instance().create(riter->first, m_top);
		}
		prev_m_top->destroy();
	}
		
	m_alternatives_eq_stack.pop_back();
}

void Simplify_Visitor::visit( Kleene_Regexp const* n ) {
	m_stack.push_back(KLEENE);
	n->get_child()->accept(this);
	regexp_op_t t_child(m_stack.back()); m_stack.pop_back();
	// check for \emptyset*
	if (EMPTYSET == t_child) {
		m_top->destroy();
		m_top = Epsilon::Factory::instance().create();
		m_stack.pop_back(); m_stack.push_back(EPSILON);
		m_modified = true;
		return;
	}
	// check for \epsilon*
	if (EPSILON == t_child) {
		m_stack.pop_back(); m_stack.push_back(EPSILON);
		m_modified = true;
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


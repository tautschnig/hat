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
		
struct Kleene_Check : public Regexp_Visitor {
	Kleene_Check(bool * is_kleene) : m_is_kleene(is_kleene) {}
	virtual ~Kleene_Check() {}

	virtual void visit( Atomic_Regexp_Interface const* n ) { *m_is_kleene = false; }
	virtual void visit( Concat_Regexp const* n ) { *m_is_kleene = false; }
	virtual void visit( Alternative_Regexp const* n ) { *m_is_kleene = false; }
	virtual void visit( Kleene_Regexp const* n ) { *m_is_kleene = true; }
	virtual void visit( Atomic_Regexp_Interface const* n ) const {}
	virtual void visit( Concat_Regexp const* n ) const {}
	virtual void visit( Alternative_Regexp const* n ) const {}
	virtual void visit( Kleene_Regexp const* n ) const {}

	bool * m_is_kleene;
};

struct Epsilon_Check : public Regexp_Visitor {
	Epsilon_Check(bool * is_epsilon) : m_is_epsilon(is_epsilon) {}
	virtual ~Epsilon_Check() {}

	virtual void visit( Atomic_Regexp_Interface const* n ) { *m_is_epsilon = n->is_epsilon(); }
	virtual void visit( Concat_Regexp const* n ) { *m_is_epsilon = false; }
	virtual void visit( Alternative_Regexp const* n ) { *m_is_epsilon = false; }
	virtual void visit( Kleene_Regexp const* n ) { *m_is_epsilon = false; }
	virtual void visit( Atomic_Regexp_Interface const* n ) const {}
	virtual void visit( Concat_Regexp const* n ) const {}
	virtual void visit( Alternative_Regexp const* n ) const {}
	virtual void visit( Kleene_Regexp const* n ) const {}

	bool * m_is_epsilon;
};

struct Emptyset_Check : public Regexp_Visitor {
	Emptyset_Check(bool * is_emptyset) : m_is_emptyset(is_emptyset) {}
	virtual ~Emptyset_Check() {}

	virtual void visit( Atomic_Regexp_Interface const* n ) { *m_is_emptyset = n->is_emptyset(); }
	virtual void visit( Concat_Regexp const* n ) { *m_is_emptyset = false; }
	virtual void visit( Alternative_Regexp const* n ) { *m_is_emptyset = false; }
	virtual void visit( Kleene_Regexp const* n ) { *m_is_emptyset = false; }
	virtual void visit( Atomic_Regexp_Interface const* n ) const {}
	virtual void visit( Concat_Regexp const* n ) const {}
	virtual void visit( Alternative_Regexp const* n ) const {}
	virtual void visit( Kleene_Regexp const* n ) const {}

	bool * m_is_emptyset;
};

Simplify_Visitor::Simplify_Visitor()
	: m_modified(false), m_top(0) {}

Simplify_Visitor::~Simplify_Visitor() {
	if (m_top) m_top->destroy();
}

void Simplify_Visitor::reset() {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, m_stack.empty());
	m_modified = false;
	if (m_top) m_top->destroy();
	m_top = 0;
}

void Simplify_Visitor::visit( Atomic_Regexp_Interface const* n ) {
	m_top = n->copy();
}

void Simplify_Visitor::visit( Concat_Regexp const* n ) {
	m_stack.push_back(CONCAT);
	n->get_first()->accept(this);
	Regexp * first(m_top);
	n->get_next()->accept(this);
	Regexp * next(m_top);

	// check for \emptyset.r or r.\emptyset and r.\epsilon or \epsilon.r
	bool emptyset(false), epsilon(false);
	Emptyset_Check e(&emptyset);
	Epsilon_Check eps(&epsilon);
	first->accept(&e);
	next->accept(&eps);
	if (emptyset || epsilon) {
		next->destroy();
		m_stack.pop_back();
		m_top = first;
		m_modified = true;
		return;
	}
	next->accept(&e);
	first->accept(&eps);
	if (emptyset || epsilon) {
		first->destroy();
		m_stack.pop_back();
		m_top = next;
		m_modified = true;
		return;
	}

	// see whether this is (r*.s*)*
	bool all_kleene(false);
	Kleene_Check v(&all_kleene);
	first->accept(&v);
	next->accept(&v);
	if (m_stack.size() > 1 && KLEENE == *(++(m_stack.rbegin())) && all_kleene) {
		// make it (r* + s*)* and have that simplified in the next run
		m_top = Alternative_Regexp::Factory::instance().create(first, next);
		m_modified = true;
	} else {
		m_top = Concat_Regexp::Factory::instance().create(first, next);
	}
	m_stack.pop_back();
}

void Simplify_Visitor::visit( Alternative_Regexp const* n ) {
	m_stack.push_back(ALTERNATIVE);
	n->get_left()->accept(this);
	Regexp * left(m_top);
	n->get_right()->accept(this);
	Regexp * right(m_top);
	// check for \emptyset + r or r + \emptyset
	bool emptyset(false);
	Emptyset_Check e(&emptyset);
	left->accept(&e);
	if (emptyset) {
		left->destroy();
		m_stack.pop_back();
		m_top = right;
		m_modified = true;
		return;
	}
	right->accept(&e);
	if (emptyset) {
		right->destroy();
		m_stack.pop_back();
		m_top = left;
		m_modified = true;
		return;
	}
	
	// check for (\epsilon + r)* or (r + \epsilon)*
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
	if (found) {
		bool epsilon(false);
		Epsilon_Check eps(&epsilon);
		left->accept(&eps);
		if (epsilon) {
			left->destroy();
			m_stack.pop_back();
			m_top = right;
			m_modified = true;
			return;
		}
		right->accept(&eps);
		if (epsilon) {
			right->destroy();
			m_stack.pop_back();
			m_top = left;
			m_modified = true;
			return;
		}
	}
	
	// ensure a canonical ordering
	if (*left <= *right) {
		if (*right <= *left) {
			m_top = left;
			right->destroy();
			m_modified = true;
		} else {
			m_top = Alternative_Regexp::Factory::instance().create(left, right);
		}
	} else {
		m_top = Alternative_Regexp::Factory::instance().create(right, left);
		m_modified = true;
	}
	m_stack.pop_back();
}

void Simplify_Visitor::visit( Kleene_Regexp const* n ) {
	m_stack.push_back(KLEENE);
	n->get_child()->accept(this);
	// check for \emptyset*
	bool emptyset(false);
	Emptyset_Check e(&emptyset);
	m_top->accept(&e);
	if (emptyset) {
		m_top->destroy();
		m_top = Epsilon::Factory::instance().create();
		m_stack.pop_back();
		m_modified = true;
		return;
	}
	// check for \epsilon*
	bool epsilon(false);
	Epsilon_Check eps(&epsilon);
	m_top->accept(&eps);
	if (epsilon) {
		m_stack.pop_back();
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
		m_modified = true;
	}
	m_stack.pop_back();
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


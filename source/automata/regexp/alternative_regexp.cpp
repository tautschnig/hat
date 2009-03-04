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

/*! \file automata/regexp/alternative_regexp.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:07:01 CET 2009
*/

#include <automata/regexp/alternative_regexp.hpp>
#include <automata/config/annotations.hpp>
#include <diagnostics/basic_exceptions/invalid_argument.hpp>
#include <automata/regexp/regexp_visitor.hpp>

AUTOMATA_NAMESPACE_BEGIN;

Alternative_Regexp::Alternative_Regexp(Regexp * left, Regexp * right) :
	m_left(left), m_right(right) {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Invalid_Argument, m_left != 0);
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Invalid_Argument, m_right != 0);

	m_left->incr_ref_count();
	m_right->incr_ref_count();

	if (!(*m_left <= *m_right)) {
		Regexp * tmp(m_left);
		m_left = m_right;
		m_right = tmp;
	}
}

void Alternative_Regexp::accept( Regexp_Visitor * v ) const
{
	v->visit(this);
}

void Alternative_Regexp::accept( Regexp_Visitor const * v ) const
{
	v->visit(this);
}

void Alternative_Regexp::destroy() {
	if (this->m_ref_count) return;
	m_left->decr_ref_count();
	m_left->destroy();
	m_right->decr_ref_count();
	m_right->destroy();
	Factory::instance().destroy(this);
}

Alternative_Regexp::~Alternative_Regexp() {
}
	
::std::ostream& Alternative_Regexp::operator<<(::std::ostream & os) const {
	os << "(";
	m_left->operator<<(os);
	os << "+";
	m_right->operator<<(os);
	os << ")";
	return os;
}

AUTOMATA_NAMESPACE_END;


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

/*! \file automata/regexp/concat_regexp.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:09:23 CET 2009
*/

#include <automata/regexp/concat_regexp.hpp>
#include <automata/config/annotations.hpp>
#include <diagnostics/basic_exceptions/invalid_argument.hpp>
#include <automata/regexp/regexp_visitor.hpp>

AUTOMATA_NAMESPACE_BEGIN;

Concat_Regexp::Concat_Regexp(Regexp * first, Regexp * next) :
	m_first(first), m_next(next) {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Invalid_Argument, m_first != 0);
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Invalid_Argument, m_next != 0);
	m_first->incr_ref_count();
	m_next->incr_ref_count();
}

void Concat_Regexp::accept( Regexp_Visitor * v ) const
{
	v->visit(this);
}

void Concat_Regexp::accept( Regexp_Visitor const * v ) const
{
	v->visit(this);
}

void Concat_Regexp::destroy() {
	if (this->m_ref_count) return;
	m_first->decr_ref_count();
	m_first->destroy();
	m_next->decr_ref_count();
	m_next->destroy();
	Factory::instance().destroy(this);
}

Concat_Regexp::~Concat_Regexp() {
}

::std::ostream& Concat_Regexp::operator<<(::std::ostream & os) const {
	os << "(";
	m_first->operator<<(os);
	os << ".";
	m_next->operator<<(os);
	os << ")";
	return os;
}

AUTOMATA_NAMESPACE_END;


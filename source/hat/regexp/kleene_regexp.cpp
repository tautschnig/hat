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

/*! \file automata/regexp/kleene_regexp.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:09:59 CET 2009
*/

#include <automata/regexp/kleene_regexp.hpp>
#include <automata/config/annotations.hpp>

#include <automata/regexp/regexp_visitor.hpp>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

Kleene_Regexp::Kleene_Regexp(Regexp * child) :
	m_child(child) {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Invalid_Argument, m_child != 0);
}

void Kleene_Regexp::accept( Regexp_Visitor * v ) const
{
	v->visit(this);
}

void Kleene_Regexp::accept( Regexp_Visitor const * v ) const
{
	v->visit(this);
}

bool Kleene_Regexp::destroy() {
	if (this->m_ref_count) return false;
	Factory::instance().destroy(this);
	m_child->decr_ref_count();
	m_child->destroy();
	return true;
}

Kleene_Regexp::~Kleene_Regexp() {
}
	
::std::ostream& Kleene_Regexp::operator<<(::std::ostream & os) const {
	m_child->operator<<(os);
	os << "*";
	return os;
}

AUTOMATA_NAMESPACE_END;


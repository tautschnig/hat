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

#include <automata/regexp/regexp_visitor.hpp>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

Alternative_Regexp::Alternative_Regexp(Regexp * left, Regexp * right) {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Invalid_Argument, left != 0);
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Invalid_Argument, right != 0);
}
		
Alternative_Regexp::Alternative_Regexp(::std::set<Regexp *, Regexp_Lt_Compare> & children) {
	m_children.swap(children);
}

void Alternative_Regexp::accept( Regexp_Visitor * v ) const
{
	v->visit(this);
}

void Alternative_Regexp::accept( Regexp_Visitor const * v ) const
{
	v->visit(this);
}
		
bool Alternative_Regexp::destroy() {
	if (this->m_ref_count) return false;
	Factory::instance().destroy(this);
	for (::std::set<Regexp *, Regexp_Lt_Compare>::iterator iter(m_children.begin());
			iter != m_children.end(); ++iter) {
		(*iter)->decr_ref_count();
		(*iter)->destroy();
	}
	m_children.clear();
	return true;
}

Alternative_Regexp::~Alternative_Regexp() {
}
	
::std::ostream& Alternative_Regexp::operator<<(::std::ostream & os) const {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Violated_Invariance, !m_children.empty());
	if (m_children.size() > 1) os << "(";
	::std::set<Regexp *, Regexp_Lt_Compare>::const_iterator iter(m_children.begin());
	(*iter)->operator<<(os);
	++iter;
	for(; iter != m_children.end(); ++iter)
		os << "+" << **iter;
	if (m_children.size() > 1) os << ")";
	return os;
}

AUTOMATA_NAMESPACE_END;


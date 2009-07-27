/* -*- Mode: C++; tab-width: 4 -*- */
/* vi: set ts=4 sw=4 noexpandtab: */

/*******************************************************************************
 * Hessen Automata Library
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

/*! \file hat/regexp/alternative_regexp.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:07:01 CET 2009
*/

#include <hat/regexp/alternative_regexp.hpp>
#include <hat/config/annotations.hpp>

#include <hat/regexp/regexp_visitor.hpp>

#if HAT_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#endif

HAT_NAMESPACE_BEGIN;

Alternative_Regexp::Alternative_Regexp(Regexp * left, Regexp * right) {
	HAT_AUDIT_ASSERT(::diagnostics::Invalid_Argument, left != 0);
	HAT_AUDIT_ASSERT(::diagnostics::Invalid_Argument, right != 0);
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
	HAT_AUDIT_ASSERT(::diagnostics::Violated_Invariance, !m_children.empty());
	if (m_children.size() > 1) os << "(";
	::std::set<Regexp *, Regexp_Lt_Compare>::const_iterator iter(m_children.begin());
	(*iter)->operator<<(os);
	++iter;
	for(; iter != m_children.end(); ++iter)
		os << "+" << **iter;
	if (m_children.size() > 1) os << ")";
	return os;
}

HAT_NAMESPACE_END;


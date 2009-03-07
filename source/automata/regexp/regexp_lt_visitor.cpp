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

/*! \file automata/regexp/regexp_lt_visitor.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:12:50 CET 2009
*/

#include <automata/regexp/regexp_lt_visitor.hpp>

AUTOMATA_NAMESPACE_BEGIN;

Regexp_Lt_Visitor::Regexp_Lt_Visitor() :
	m_other(0), m_lt(false) {}

Regexp_Lt_Visitor::~Regexp_Lt_Visitor() {}

bool Regexp_Lt_Visitor::operator()( Regexp const* left, Regexp const* right )
{
	return cmp_lt( left, right );
}
		
bool Regexp_Lt_Visitor::operator()( Regexp const& left, Regexp const& right )
{
	return cmp_lt( &left, &right );
}

LT_VISIT_BUILDER_1(Atomic_Regexp_Interface);
LT_VISIT_BUILDER_1(Alternative_Regexp);
LT_VISIT_BUILDER_1(Concat_Regexp);
LT_VISIT_BUILDER_1(Kleene_Regexp);
		
AUTOMATA_NAMESPACE_END;


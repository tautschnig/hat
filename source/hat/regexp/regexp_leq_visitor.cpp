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

/*! \file automata/regexp/regexp_leq_visitor.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:12:50 CET 2009
*/

#include <automata/regexp/regexp_leq_visitor.hpp>

AUTOMATA_NAMESPACE_BEGIN;

Regexp_Leq_Visitor::Regexp_Leq_Visitor() :
	m_other(0), m_leq(false) {}

Regexp_Leq_Visitor::~Regexp_Leq_Visitor() {}

bool Regexp_Leq_Visitor::operator()( Regexp const* left, Regexp const* right )
{
	return cmp_leq( left, right );
}
		
bool Regexp_Leq_Visitor::operator()( Regexp const& left, Regexp const& right )
{
	return cmp_leq( &left, &right );
}

VISIT_BUILDER_1(Atomic_Regexp_Interface);
VISIT_BUILDER_1(Alternative_Regexp);
VISIT_BUILDER_1(Concat_Regexp);
VISIT_BUILDER_1(Kleene_Regexp);
		
AUTOMATA_NAMESPACE_END;


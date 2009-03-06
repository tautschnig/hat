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

/*! \file automata/regexp/statistics_visitor.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Thu Mar 05 17:25:24 CET 2009
*/

#include <automata/regexp/statistics_visitor.hpp>

#include <automata/regexp/atomic_regexp.hpp>
#include <automata/regexp/alternative_regexp.hpp>
#include <automata/regexp/concat_regexp.hpp>
#include <automata/regexp/kleene_regexp.hpp>

AUTOMATA_NAMESPACE_BEGIN;
		
Statistics_Visitor::Statistics_Visitor()
	: m_num_letters(0), m_num_concat(0), m_num_alternatives(0), m_num_kleene(0) {}

Statistics_Visitor::~Statistics_Visitor() {
}

void Statistics_Visitor::visit( Atomic_Regexp_Interface const* n ) {
	if (!n->is_epsilon() && !n->is_emptyset()) ++m_num_letters;
}

void Statistics_Visitor::visit( Concat_Regexp const* n ) {
	n->get_first()->accept(this);
	n->get_next()->accept(this);
	++m_num_concat;
}

void Statistics_Visitor::visit( Alternative_Regexp const* n ) {
	n->get_left()->accept(this);
	n->get_right()->accept(this);
	++m_num_alternatives;
}

void Statistics_Visitor::visit( Kleene_Regexp const* n ) {
	n->get_child()->accept(this);
	++m_num_kleene;
}
		
void Statistics_Visitor::visit( Atomic_Regexp_Interface const* n ) const {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false);
}
void Statistics_Visitor::visit( Concat_Regexp const* n ) const {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false);
}
void Statistics_Visitor::visit( Alternative_Regexp const* n ) const {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false);
}
void Statistics_Visitor::visit( Kleene_Regexp const* n ) const {
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false);
}

		
AUTOMATA_NAMESPACE_END;


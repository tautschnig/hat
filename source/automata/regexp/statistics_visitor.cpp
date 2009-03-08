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
	: m_num_letters(0), m_num_concat(0), m_num_alternatives(0), m_num_kleene(0) {
		static cache_t c;
		m_cache = &c;
		//m_cache = new cache_t();
	}

Statistics_Visitor::~Statistics_Visitor() {
	m_cache->clear();
	//delete m_cache;
}
		
bool Statistics_Visitor::cached(Regexp const* r) {
	m_cache->insert(::std::make_pair((Regexp const*)0, 1));
	return true;
	/*
	cache_t::const_iterator entry(m_cache.find(r));
	if (m_cache.end() != entry) {
		m_num_letters = ::std::tr1::get<0>(entry->second);
		m_num_concat = ::std::tr1::get<1>(entry->second);
		m_num_alternatives = ::std::tr1::get<2>(entry->second);
		m_num_kleene = ::std::tr1::get<3>(entry->second);
		return true;
	}*/
	return false;
}

void Statistics_Visitor::update_cache(Regexp const* r) {
	m_cache->insert(::std::make_pair((Regexp const*)0, 1));
	/*::std::tr1::make_tuple(
					m_num_letters, m_num_concat,
					m_num_alternatives, m_num_kleene)));*/
}


void Statistics_Visitor::visit( Atomic_Regexp_Interface const* n ) {
	if (!n->is_epsilon() && !n->is_emptyset()) m_num_letters = 1;
	m_num_concat = 0;
	m_num_alternatives = 0;
	m_num_kleene = 0;
}

void Statistics_Visitor::visit( Concat_Regexp const* n ) {
	if (cached(n)) return;
	n->get_first()->accept(this);
	count_t l_num_letters = m_num_letters;
	count_t l_num_concat = m_num_concat;
	count_t l_num_alternatives = m_num_alternatives;
	count_t l_num_kleene = m_num_kleene;
	n->get_next()->accept(this);
	m_num_letters += l_num_letters;
	m_num_concat += l_num_concat;
	m_num_alternatives += l_num_alternatives;
	m_num_kleene += l_num_kleene;
	++m_num_concat;
	update_cache(n);
}

void Statistics_Visitor::visit( Alternative_Regexp const* n ) {
	if (cached(n)) return;
	count_t l_num_letters = 0;
	count_t l_num_concat = 0;
	count_t l_num_alternatives = 0;
	count_t l_num_kleene = 0;
	for (::std::set< Regexp *, Regexp_Lt_Compare >::const_iterator iter(n->get_children().begin());
			iter != n->get_children().end(); ++iter) {
		(*iter)->accept(this);
		l_num_letters += m_num_letters;
		l_num_concat += m_num_concat;
		l_num_alternatives += m_num_alternatives;
		l_num_kleene += m_num_kleene;
	}
	m_num_letters = l_num_letters;
	m_num_concat = l_num_concat;
	m_num_alternatives = l_num_alternatives;
	m_num_kleene = l_num_kleene;
	m_num_alternatives += (n->get_children().empty()?0:(n->get_children().size()-1));
	update_cache(n);
}

void Statistics_Visitor::visit( Kleene_Regexp const* n ) {
	if (cached(n)) return;
	n->get_child()->accept(this);
	++m_num_kleene;
	update_cache(n);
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


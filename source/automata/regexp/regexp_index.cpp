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

/*! \file automata/regexp/regexp_index.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:10:33 CET 2009
*/

#include <automata/regexp/regexp_index.hpp>
#include <automata/config/annotations.hpp>
#include <automata/regexp/regexp.hpp>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

Regexp_Index::Regexp_Index() /*:
m_max_index(-1)*/ {}

Regexp_Index::~Regexp_Index() {
	/*for(::std::map<Regexp *, char_type>::iterator iter(m_to_char_type.begin());
			iter != m_to_char_type.end(); ++iter)
		iter->first->decr_ref_count();*/
}

Regexp * Regexp_Index::to_regexp(char_type const& index) const {
	/*::std::map<char_type, Regexp *>::const_iterator entry(
			m_to_regexp.find(index));
	AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, entry != m_to_regexp.end());
	return entry->second;*/
	return index.m_re;
}

Regexp_Index::char_type Regexp_Index::to_index(Regexp * re) {
	/*::std::map<Regexp *, char_type>::const_iterator entry(
			m_to_char_type.find(re));
	if (entry != m_to_char_type.end()) {
		return entry->second;
	} else {
		re->incr_ref_count();
		/m_to_char_type.insert(::std::make_pair(re, ++m_max_index));
		m_to_regexp.insert(::std::make_pair(m_max_index, re));
		return m_max_index;
	}*/
	re->incr_ref_count();
	return re;
}

::std::ostream & operator<<(::std::ostream & os, Regexp_Index::Regexp_Char_Type const& r) {
	os << *r.m_re;
	return os;
}

AUTOMATA_NAMESPACE_END;


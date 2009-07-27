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

/*! \file automata/regexp/regexp.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:10:33 CET 2009
*/

#include <automata/regexp/regexp.hpp>
#include <automata/regexp/regexp_leq_visitor.hpp>
#include <automata/regexp/regexp_lt_visitor.hpp>

AUTOMATA_NAMESPACE_BEGIN;

Regexp::Regexp() :
	m_ref_count(0) {}

Regexp::~Regexp() {}

bool operator<=(Regexp const& left, Regexp const& right) {
	return Regexp_Leq_Visitor()(left, right);
}

bool Regexp_Lt_Compare::operator()(Regexp const * a, Regexp const* b) {
	return Regexp_Lt_Visitor()(a, b);
}

::std::ostream& operator<<(::std::ostream& os, Regexp const& r) {
	r.operator<<(os);
	return os;
}

AUTOMATA_NAMESPACE_END;


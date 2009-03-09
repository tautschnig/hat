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

/*! \file automata/regexp/atomic_regexp.cpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:08:02 CET 2009
*/

#include <automata/regexp/atomic_regexp.hpp>

AUTOMATA_NAMESPACE_BEGIN;

Atomic_Regexp_Interface::~Atomic_Regexp_Interface() {}

void Emptyset::accept( Regexp_Visitor * v ) const {
	v->visit(this);
}

void Emptyset::accept( Regexp_Visitor const * v ) const {
	v->visit(this);
}

Emptyset * Emptyset::copy() const {
	return Factory::instance().create();
}

bool Emptyset::destroy() {
	return false;
}

bool Emptyset::is_epsilon() const {
	return false;
}

bool Emptyset::is_emptyset() const {
	return true;
}

bool Emptyset::operator<=( Atomic_Regexp_Interface const& ) const {
	return true;
}

::std::ostream& Emptyset::operator<<(::std::ostream & os) const {
	os << "\\emptyset";
	return os;
}

Emptyset::Emptyset() {}

Emptyset::~Emptyset() {}
		
void Epsilon::accept( Regexp_Visitor * v ) const {
	v->visit(this);
}

void Epsilon::accept( Regexp_Visitor const * v ) const {
	v->visit(this);
}

Epsilon * Epsilon::copy() const {
	return Factory::instance().create();
}

bool Epsilon::destroy() {
	return false;
}

bool Epsilon::is_epsilon() const {
	return true;
}

bool Epsilon::is_emptyset() const {
	return false;
}

bool Epsilon::operator<=( Atomic_Regexp_Interface const& rhs ) const {
	return !rhs.is_emptyset();
}

::std::ostream& Epsilon::operator<<(::std::ostream & os) const {
	os << "\\epsilon";
	return os;
}

Epsilon::Epsilon() {}

Epsilon::~Epsilon() {}

AUTOMATA_NAMESPACE_END;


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

#ifndef AUTOMATA__REGEXP__REGEXP_HPP
#define AUTOMATA__REGEXP__REGEXP_HPP

/*! \file automata/regexp/regexp.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:10:47 CET 2009
*/

#include <automata/config/config.hpp>

#include <iostream>

AUTOMATA_NAMESPACE_BEGIN;

class Regexp_Visitor;

class Regexp {
		typedef Regexp Self;
	public:
		Regexp();

		/*! \{
		 * \brief Accept a visitor 
		 * \param  v Visitor
		 */
		virtual void accept( Regexp_Visitor * v ) const = 0;
		virtual void accept( Regexp_Visitor const * v ) const = 0;
		/*! \} */

		virtual void destroy() = 0;
		inline void incr_ref_count();
		inline void decr_ref_count();
		
		virtual ::std::ostream& operator<<(::std::ostream & os) const = 0;

		/*! \brief Destructor
		*/
		virtual ~Regexp();
	
	protected:
		int m_ref_count;
};

inline void Regexp::incr_ref_count() {
	++m_ref_count;
}

inline void Regexp::decr_ref_count() {
	--m_ref_count;
}

bool operator<=(Regexp const& left, Regexp const& right);

struct Regexp_Lt_Compare {
	bool operator()(Regexp const *, Regexp const*);
};

::std::ostream& operator<<(::std::ostream& os, Regexp const& r);

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__REGEXP_HPP */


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

#ifndef AUTOMATA__REGEXP__REGEXP_INDEX_HPP
#define AUTOMATA__REGEXP__REGEXP_INDEX_HPP

/*! \file automata/regexp/regexp_index.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:10:47 CET 2009
*/

#include <automata/config/config.hpp>

#include <iostream>
//#include <map>

AUTOMATA_NAMESPACE_BEGIN;

class Regexp;

class Regexp_Index {
		typedef Regexp_Index Self;
	public:
		class Regexp_Char_Type {
			public:
				// allows implicit conversion
				Regexp_Char_Type(Regexp * re)
					: m_re(re) {}
				Regexp_Char_Type(Regexp_Char_Type const& rhs)
					: m_re(rhs.m_re) {}
				Regexp * m_re;
			private:
				Regexp_Char_Type & operator=(Regexp_Char_Type const& rhs);
		};
		typedef Regexp_Char_Type char_type;

		Regexp_Index();

		Regexp * to_regexp(char_type const& index) const;
		char_type to_index(Regexp * re);
  
		static bool lt(const char_type &x, const char_type &y) {
			return x.m_re < y.m_re;
		}

		~Regexp_Index();

	private:
		/*char_type m_max_index;
		::std::map<char_type, Regexp *> m_to_regexp;
		::std::map<Regexp *, char_type> m_to_char_type;*/

		Regexp_Index(Self const& rhs);
		Self& operator=(Self const& rhs);
};

::std::ostream & operator<<(::std::ostream & os, Regexp_Index::Regexp_Char_Type const& r);

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__REGEXP_INDEX_HPP */


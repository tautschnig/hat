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

#ifndef AUTOMATA__REGEXP__ALTERNATIVE_REGEXP_HPP
#define AUTOMATA__REGEXP__ALTERNATIVE_REGEXP_HPP

/*! \file automata/regexp/alternative_regexp.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:07:27 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/regexp/regexp.hpp>
#include <automata/regexp/regexp_factory.hpp>

AUTOMATA_NAMESPACE_BEGIN;

class Alternative_Regexp : public Regexp {
		typedef Alternative_Regexp Self;
	public:
		typedef Regexp_Factory<Self> Factory;

		/*! \{
		 * \brief Accept a visitor 
		 * \param  v Visitor
		 */
		virtual void accept( Regexp_Visitor * v ) const;
		virtual void accept( Regexp_Visitor const * v ) const;
		/*! \} */

		inline Regexp const * get_left() const;
		inline Regexp const * get_right() const;

		virtual void destroy();
		
		virtual ::std::ostream& operator<<(::std::ostream & os) const;

	private:
		friend Self * Regexp_Factory<Self>::create(Regexp *, Regexp *);
		friend Regexp_Factory<Self>::~Regexp_Factory<Self>();

		Alternative_Regexp(Regexp * left, Regexp * right);

		Regexp * m_left;
		Regexp * m_right;

		Alternative_Regexp(const Self& rhs);
		Self& operator=(const Self& rhs);
		/*! \brief Destructor
		*/
		virtual ~Alternative_Regexp();
};

inline Regexp const * Alternative_Regexp::get_left() const {
	return m_left;
}

inline Regexp const * Alternative_Regexp::get_right() const {
	return m_right;
}

template <>
inline Alternative_Regexp * Regexp_Factory<Alternative_Regexp,false,int>::create(Regexp * a, Regexp * b) {
	if (!m_available.empty()) {
		::std::set<Alternative_Regexp *>::iterator last(--(m_available.end()));
		::std::set<Alternative_Regexp *>::const_iterator inserted(m_used.insert(*last).first);
		m_available.erase(last);
		(*inserted)->m_left = a;
		a->incr_ref_count();
		(*inserted)->m_right = b;
		b->incr_ref_count();
		return *inserted;
	} else {
		Alternative_Regexp * x(new Alternative_Regexp(a, b));
		m_used.insert(x);
		return x;
	}
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__ALTERNATIVE_REGEXP_HPP */


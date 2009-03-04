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

#ifndef AUTOMATA__REGEXP__CONCAT_REGEXP_HPP
#define AUTOMATA__REGEXP__CONCAT_REGEXP_HPP

/*! \file automata/regexp/concat_regexp.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:09:01 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/regexp/regexp.hpp>
#include <automata/regexp/regexp_factory.hpp>

AUTOMATA_NAMESPACE_BEGIN;

class Concat_Regexp : public Regexp {
		typedef Concat_Regexp Self;
	public:
		typedef Regexp_Factory<Self> Factory;

		/*! \{
		 * \brief Accept a visitor 
		 * \param  v Visitor
		 */
		virtual void accept( Regexp_Visitor * v ) const;
		virtual void accept( Regexp_Visitor const * v ) const;
		/*! \} */

		inline Regexp const * get_first() const;
		inline Regexp const * get_next() const;
		
		virtual void destroy();
		
		virtual ::std::ostream& operator<<(::std::ostream & os) const;

	private:
		friend Self * Regexp_Factory<Self>::create(Regexp *, Regexp *);
		friend Regexp_Factory<Self>::~Regexp_Factory<Self>();

		Concat_Regexp(Regexp * first, Regexp * next);

		Regexp * m_first, * m_next;

		Concat_Regexp(const Self& rhs);
		Self& operator=(const Self& rhs);
		
		/*! \brief Destructor
		*/
		virtual ~Concat_Regexp();
};

inline Regexp const * Concat_Regexp::get_first() const {
	return m_first;
}

inline Regexp const * Concat_Regexp::get_next() const {
	return m_next;
}

template <>
inline Concat_Regexp * Regexp_Factory<Concat_Regexp,false,int>::create(Regexp * a, Regexp * b) {
	if (!m_available.empty()) {
		::std::set<Concat_Regexp *>::iterator last(--(m_available.end()));
		::std::set<Concat_Regexp *>::const_iterator inserted(m_used.insert(*last).first);
		m_available.erase(last);
		(*inserted)->m_first = a;
		a->incr_ref_count();
		(*inserted)->m_next = b;
		b->incr_ref_count();
		return *inserted;
	} else {
		Concat_Regexp * x(new Concat_Regexp(a, b));
		m_used.insert(x);
		return x;
	}
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__CONCAT_REGEXP_HPP */


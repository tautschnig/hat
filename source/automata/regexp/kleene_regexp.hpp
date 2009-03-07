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

#ifndef AUTOMATA__REGEXP__KLEENE_REGEXP_HPP
#define AUTOMATA__REGEXP__KLEENE_REGEXP_HPP

/*! \file automata/regexp/kleene_regexp.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:09:44 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/regexp/regexp.hpp>
#include <automata/regexp/regexp_factory.hpp>

AUTOMATA_NAMESPACE_BEGIN;

class Kleene_Regexp : public Regexp {
		typedef Kleene_Regexp Self;
	public:
		typedef Regexp_Factory<Self> Factory;

		/*! \{
		 * \brief Accept a visitor 
		 * \param  v Visitor
		 */
		virtual void accept( Regexp_Visitor * v ) const;
		virtual void accept( Regexp_Visitor const * v ) const;
		/*! \} */

		inline Regexp const * get_child() const;
		
		virtual void destroy();
		
		virtual ::std::ostream& operator<<(::std::ostream & os) const;

	private:
		friend Self * Regexp_Factory<Self>::create(Regexp *);
		friend Regexp_Factory<Self>::~Regexp_Factory<Self>();

		explicit Kleene_Regexp(Regexp * child);

		Regexp * m_child;

		Kleene_Regexp(const Self& rhs);
		Self& operator=(const Self& rhs);

		/*! \brief Destructor
		*/
		virtual ~Kleene_Regexp();
};

inline Regexp const * Kleene_Regexp::get_child() const {
	return m_child;
}

template <>
inline Kleene_Regexp * Regexp_Factory<Kleene_Regexp,false,int>::create(Regexp * a) {
	if (m_available.empty()) {
		m_available.push_back(new Kleene_Regexp(a));
	}

	m_available.back()->m_child = a;
	::std::pair< ::std::set<Kleene_Regexp *, Regexp_Lt_Compare>::const_iterator, bool > inserted(
			m_used.insert(m_available.back()));
	if (inserted.second) {
		m_available.pop_back();
		a->incr_ref_count();
	}

	return *(inserted.first);
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__KLEENE_REGEXP_HPP */


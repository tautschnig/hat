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
#include <set>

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

		inline ::std::set<Regexp *, Regexp_Lt_Compare> const& get_children() const;

		virtual bool destroy();
		
		virtual ::std::ostream& operator<<(::std::ostream & os) const;

	private:
		friend Self * Regexp_Factory<Self>::create(Regexp *, Regexp *);
		friend Self * Regexp_Factory<Self>::create(::std::set<Regexp *, Regexp_Lt_Compare> &);
		friend Regexp_Factory<Self>::~Regexp_Factory<Self>();

		Alternative_Regexp(Regexp * left, Regexp * right);
		Alternative_Regexp(::std::set<Regexp *, Regexp_Lt_Compare> & children);

		::std::set<Regexp *, Regexp_Lt_Compare> m_children;

		Alternative_Regexp(const Self& rhs);
		Self& operator=(const Self& rhs);
		/*! \brief Destructor
		*/
		virtual ~Alternative_Regexp();
};

inline ::std::set<Regexp *, Regexp_Lt_Compare> const& Alternative_Regexp::get_children() const {
	return m_children;
}

template <>
inline Alternative_Regexp * Regexp_Factory<Alternative_Regexp,false,int>::create(Regexp * a, Regexp * b) {
	if (m_available.empty()) {
		m_available.push_back(new Alternative_Regexp(a, b));
	}

	m_available.back()->m_children.clear();
	m_available.back()->m_children.insert(a);
	bool b_new(m_available.back()->m_children.insert(b).second);
	::std::pair< ::std::set<Alternative_Regexp *, Regexp_Lt_Compare>::const_iterator, bool > inserted(
			m_used.insert(m_available.back()));
	if (inserted.second) {
		m_available.pop_back();
		a->incr_ref_count();
		if (b_new) b->incr_ref_count();
	}

	return *(inserted.first);
}

template <>
inline Alternative_Regexp * Regexp_Factory<Alternative_Regexp,false,int>::create(::std::set<Regexp *, Regexp_Lt_Compare> & children) {
	if (m_available.empty()) {
		m_available.push_back(new Alternative_Regexp(children));
	} else {
		m_available.back()->m_children.clear();
		m_available.back()->m_children.swap(children);
	}

	::std::pair< ::std::set<Alternative_Regexp *, Regexp_Lt_Compare>::const_iterator, bool > inserted(
			m_used.insert(m_available.back()));
	if (inserted.second) {
		m_available.pop_back();
		for (::std::set<Regexp *, Regexp_Lt_Compare>::iterator iter((*inserted.first)->m_children.begin());
				iter != (*inserted.first)->m_children.end(); ++iter) {
			(*iter)->incr_ref_count();
		}
	} else {
		for (::std::set<Regexp *, Regexp_Lt_Compare>::iterator iter(m_available.back()->m_children.begin());
				iter != m_available.back()->m_children.end(); ++iter) {
			(*iter)->destroy();
		}
		m_available.back()->m_children.clear();
	}

	return *(inserted.first);
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__ALTERNATIVE_REGEXP_HPP */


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

#ifndef AUTOMATA__REGEXP__REGEXP_FACTORY_HPP
#define AUTOMATA__REGEXP__REGEXP_FACTORY_HPP

/*! \file automata/regexp/regexp_factory.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:12:08 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <set>
#include <vector>
#include <map>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/invalid_argument.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

template <typename Element, bool reuseable=false, typename Sigma=int>
class Regexp_Factory {
	public:
		typedef Regexp_Factory<Element,reuseable,Sigma> Self;

		static Self& instance();

		Element * create(Regexp * a);
		Element * create(Regexp * a, Regexp * b);
		Element * create(::std::set<Regexp *, Regexp_Lt_Compare> & children);
		Element * create(Sigma const& a);
		Element * create();
		void destroy(Element * e);

		/*! \brief Destructor
		*/
		virtual ~Regexp_Factory();
	
	private:
		typename ::std::set<Element *, Regexp_Lt_Compare> m_used;
		typename ::std::vector<Element *> m_available;
		typename ::std::map<Sigma,Element *> m_elements;
		Element * m_element;
		Regexp_Factory();
		Regexp_Factory(const Self& rhs);
		Self& operator=(const Self& rhs);
};

template <typename Element, bool reuseable, typename Sigma>
Regexp_Factory<Element,reuseable,Sigma>& Regexp_Factory<Element,reuseable,Sigma>::instance() {
	static Self obj;
	return obj;
}

template <typename Element, bool reuseable, typename Sigma>
Regexp_Factory<Element,reuseable,Sigma>::Regexp_Factory()
: m_element(0) {}

template <typename Element, bool reuseable, typename Sigma>
Regexp_Factory<Element,reuseable,Sigma>::~Regexp_Factory() {
	for (typename ::std::set<Element *>::const_iterator iter(m_used.begin());
			iter != m_used.end(); ++iter)
		delete *iter;
	
	for (typename ::std::vector<Element *>::const_iterator iter(m_available.begin());
			iter != m_available.end(); ++iter)
		delete *iter;

	for (typename ::std::map<Sigma, Element*>::const_iterator iter(m_elements.begin());
			iter != m_elements.end(); ++iter)
		delete iter->second;

	if (m_element) delete m_element;
}

template <typename Element, bool reuseable, typename Sigma>
void Regexp_Factory<Element,reuseable,Sigma>::destroy(Element * e) {
	if (!reuseable) {
		typename ::std::set<Element *, Regexp_Lt_Compare>::const_iterator entry(m_used.find(e));
		AUTOMATA_DEBUG_ASSERT(::diagnostics::Invalid_Argument, entry != m_used.end());
		m_used.erase(entry);
		m_available.push_back(e);
	}
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__REGEXP_FACTORY_HPP */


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

#ifndef AUTOMATA__REGEXP__ATOMIC_REGEXP_HPP
#define AUTOMATA__REGEXP__ATOMIC_REGEXP_HPP

/*! \file automata/regexp/atomic_regexp.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:07:45 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/regexp/regexp.hpp>
#include <automata/regexp/regexp_visitor.hpp>
#include <automata/regexp/regexp_factory.hpp>

#include <diagnostics/basic_exceptions/not_implemented.hpp>

AUTOMATA_NAMESPACE_BEGIN;

class Atomic_Regexp_Interface : public Regexp {
		typedef Atomic_Regexp_Interface Self;
	public:

		/*! \{
		 * \brief Accept a visitor 
		 * \param  v Visitor
		 */
		virtual void accept( Regexp_Visitor * v ) const = 0;
		virtual void accept( Regexp_Visitor const * v ) const = 0;
		/*! \} */

		virtual Self * copy() const = 0;
		virtual void destroy() = 0;

		virtual bool is_epsilon() const = 0;
		virtual bool is_emptyset() const = 0;

		/*! \brief Destructor
		*/
		virtual ~Atomic_Regexp_Interface();

		virtual bool operator<=( Atomic_Regexp_Interface const& ) const = 0;

		virtual ::std::ostream& operator<<(::std::ostream & os) const = 0;
};

class Emptyset : public Atomic_Regexp_Interface {
		typedef Emptyset Self;
	
	public:
		typedef Regexp_Factory<Self, true> Factory;

		/*! \{
		 * \brief Accept a visitor 
		 * \param  v Visitor
		 */
		virtual void accept( Regexp_Visitor * v ) const;
		virtual void accept( Regexp_Visitor const * v ) const;
		/*! \} */
		
		virtual Self * copy() const;
		virtual void destroy();

		virtual bool is_epsilon() const;
		virtual bool is_emptyset() const;
		
		virtual bool operator<=( Atomic_Regexp_Interface const& ) const;
		
		virtual ::std::ostream& operator<<(::std::ostream & os) const;

	private:
		friend Self * Regexp_Factory<Self, true>::create();
		friend Regexp_Factory<Self, true>::~Regexp_Factory<Self, true>();

		Emptyset();
		
		Emptyset(const Self& rhs);
		Self& operator=(const Self& rhs);

		/*! \brief Destructor
		*/
		virtual ~Emptyset();
};

class Epsilon : public Atomic_Regexp_Interface {
		typedef Epsilon Self;
	
	public:
		typedef Regexp_Factory<Self, true> Factory;

		/*! \{
		 * \brief Accept a visitor 
		 * \param  v Visitor
		 */
		virtual void accept( Regexp_Visitor * v ) const;
		virtual void accept( Regexp_Visitor const * v ) const;
		/*! \} */
		
		virtual Self * copy() const;
		virtual void destroy();

		virtual bool is_epsilon() const;
		virtual bool is_emptyset() const;
		
		virtual bool operator<=( Atomic_Regexp_Interface const& ) const;
		
		virtual ::std::ostream& operator<<(::std::ostream & os) const;

	private:
		friend Self * Regexp_Factory<Self, true>::create();
		friend Regexp_Factory<Self, true>::~Regexp_Factory<Self, true>();

		Epsilon();
		
		Epsilon(const Self& rhs);
		Self& operator=(const Self& rhs);

		/*! \brief Destructor
		*/
		virtual ~Epsilon();
};

template <typename Element, bool reuseable, typename Sigma>
Element * Regexp_Factory<Element,reuseable,Sigma>::create() {
	if (!reuseable) {
		if (!m_available.empty()) {
			typename ::std::set<Element *>::iterator last(--(m_available.end()));
			typename ::std::set<Element *>::const_iterator inserted(m_used.insert(*last).first);
			m_available.erase(last);
			return *inserted;
		} else {
			Element * x(new Element());
			m_used.insert(x);
			return x;
		}
	} else {
		if (!m_element) {
			m_element = new Element();
		}
		return m_element;
	}
}

template <typename Sigma>
class Atomic_Regexp : public Atomic_Regexp_Interface {
		typedef Atomic_Regexp<Sigma> Self;
	
	public:
		typedef Regexp_Factory<Self, true, Sigma> Factory;

		/*! \{
		 * \brief Accept a visitor 
		 * \param  v Visitor
		 */
		virtual void accept( Regexp_Visitor * v ) const;
		virtual void accept( Regexp_Visitor const * v ) const;
		/*! \} */
		
		virtual Self * copy() const;
		virtual void destroy();

		virtual bool is_epsilon() const;
		virtual bool is_emptyset() const;
		
		virtual bool operator<=( Atomic_Regexp_Interface const& ) const;
		
		virtual ::std::ostream& operator<<(::std::ostream & os) const;

	private:
		friend Self * Regexp_Factory<Self, true, Sigma>::create(Sigma const&);
		friend Regexp_Factory<Self, true, Sigma>::~Regexp_Factory<Self, true, Sigma>();

		explicit Atomic_Regexp(Sigma const& letter);
		
		Sigma m_letter;

		Atomic_Regexp(const Self& rhs);
		Self& operator=(const Self& rhs);

		/*! \brief Destructor
		*/
		virtual ~Atomic_Regexp();
};

template <typename Sigma>
Atomic_Regexp<Sigma>::Atomic_Regexp(Sigma const& letter) :
	m_letter(letter) {}

template <typename Sigma>
Atomic_Regexp<Sigma> * Atomic_Regexp<Sigma>::copy() const {
	return Factory::instance().create(m_letter);
}

template <typename Sigma>
void Atomic_Regexp<Sigma>::destroy() {}

template <typename Sigma>
bool Atomic_Regexp<Sigma>::is_epsilon() const {
	return false;
}

template <typename Sigma>
bool Atomic_Regexp<Sigma>::is_emptyset() const {
	return false;
}

template <typename Sigma>
Atomic_Regexp<Sigma>::~Atomic_Regexp() {}

template <typename Sigma>
void Atomic_Regexp<Sigma>::accept( Regexp_Visitor * v ) const {
	v->visit( this );
}

template <typename Sigma>
void Atomic_Regexp<Sigma>::accept( Regexp_Visitor const * v ) const {
	v->visit( this );
}

template <typename Sigma>
bool Atomic_Regexp<Sigma>::operator<=(Atomic_Regexp_Interface const& rhs) const {
	if (rhs.is_emptyset() || rhs.is_epsilon()) return false;
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, dynamic_cast< Atomic_Regexp<Sigma> const* >(&rhs));
	return m_letter <= dynamic_cast< Atomic_Regexp<Sigma> const* >(&rhs)->m_letter;
}

template <typename Sigma>
::std::ostream& Atomic_Regexp<Sigma>::operator<<(::std::ostream& os) const {
	os << m_letter;
	return os;
}

template <typename Element, bool reuseable, typename Sigma>
Element * Regexp_Factory<Element,reuseable,Sigma>::create(Sigma const& a) {
	if (!reuseable) {
		if (!m_available.empty()) {
			typename ::std::set<Element *>::iterator last(--(m_available.end()));
			typename ::std::set<Element *>::const_iterator inserted(m_used.insert(*last).first);
			m_available.erase(last);
			(*inserted)->m_letter = a;
			return *inserted;
		} else {
			Element * x(new Element(a));
			m_used.insert(x);
			return x;
		}
	} else {
		typename ::std::map<Sigma, Element *>::const_iterator entry(m_elements.find(a));
		if (entry != m_elements.end()) {
			return entry->second;
		} else {
			Element * x(new Element(a));
			m_elements.insert(::std::make_pair(a, x));
			return x;
		}
	}
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__ATOMIC_REGEXP_HPP */


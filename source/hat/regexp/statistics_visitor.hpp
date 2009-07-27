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

#ifndef AUTOMATA__REGEXP__STATISTICS_VISITOR_HPP
#define AUTOMATA__REGEXP__STATISTICS_VISITOR_HPP

/*! \file automata/regexp/statistics_visitor.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Thu Mar 05 17:23:09 CET 2009
*/

#include <automata/config/config.hpp>

#include <automata/regexp/regexp_visitor.hpp>

#include <stdint.h>
#include <map>
#include <tr1/tuple>

AUTOMATA_NAMESPACE_BEGIN;

class Regexp;

class Statistics_Visitor : public Regexp_Visitor
{
	private:
		/*! \copydoc doc_self
		*/
		typedef Statistics_Visitor Self;

	public:
		typedef uint64_t count_t;
		/*! \brief Constructor
		*/
		Statistics_Visitor();

		/*! \brief Destructor
		*/
		virtual ~Statistics_Visitor();
		
		virtual void visit( Atomic_Regexp_Interface const* n );
		virtual void visit( Concat_Regexp const* n );
		virtual void visit( Alternative_Regexp const* n );
		virtual void visit( Kleene_Regexp const* n );

		inline count_t get_num_letters() const;
		inline count_t get_num_concat() const;
		inline count_t get_num_alternatives() const;
		inline count_t get_num_kleene() const;

	private:
		typedef ::std::map< Regexp const *, ::std::tr1::tuple<count_t, count_t, count_t, count_t> > cache_t;
		cache_t m_cache;

		count_t m_num_letters;
		count_t m_num_concat;
		count_t m_num_alternatives;
		count_t m_num_kleene;

		bool cached(Regexp const* r);
		void update_cache(Regexp const* r);

		virtual void visit( Atomic_Regexp_Interface const* n ) const;
		virtual void visit( Concat_Regexp const* n ) const;
		virtual void visit( Alternative_Regexp const* n ) const;
		virtual void visit( Kleene_Regexp const* n ) const;

		Statistics_Visitor( Self const& rhs );
		Self& operator=( Self const& rhs );
};
		
inline Statistics_Visitor::count_t Statistics_Visitor::get_num_letters() const {
	return m_num_letters;
}

inline Statistics_Visitor::count_t Statistics_Visitor::get_num_concat() const {
	return m_num_concat;
}

inline Statistics_Visitor::count_t Statistics_Visitor::get_num_alternatives() const {
	return m_num_alternatives;
}

inline Statistics_Visitor::count_t Statistics_Visitor::get_num_kleene() const {
	return m_num_kleene;
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__STATISTICS_VISITOR_HPP */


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

#include <vector>

AUTOMATA_NAMESPACE_BEGIN;

class Regexp;

class Statistics_Visitor : public Regexp_Visitor
{
	private:
		/*! \copydoc doc_self
		*/
		typedef Statistics_Visitor Self;

	public:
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

		inline int get_num_letters() const;
		inline int get_num_concat() const;
		inline int get_num_alternatives() const;
		inline int get_num_kleene() const;

	private:
		int m_num_letters;
		int m_num_concat;
		int m_num_alternatives;
		int m_num_kleene;

		virtual void visit( Atomic_Regexp_Interface const* n ) const;
		virtual void visit( Concat_Regexp const* n ) const;
		virtual void visit( Alternative_Regexp const* n ) const;
		virtual void visit( Kleene_Regexp const* n ) const;

		Statistics_Visitor( Self const& rhs );
		Self& operator=( Self const& rhs );
};
		
inline int Statistics_Visitor::get_num_letters() const {
	return m_num_letters;
}

inline int Statistics_Visitor::get_num_concat() const {
	return m_num_concat;
}

inline int Statistics_Visitor::get_num_alternatives() const {
	return m_num_alternatives;
}

inline int Statistics_Visitor::get_num_kleene() const {
	return m_num_kleene;
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__STATISTICS_VISITOR_HPP */


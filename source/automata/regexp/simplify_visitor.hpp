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

#ifndef AUTOMATA__REGEXP__SIMPLIFY_VISITOR_HPP
#define AUTOMATA__REGEXP__SIMPLIFY_VISITOR_HPP

/*! \file automata/regexp/simplify_visitor.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:08:21 CET 2009
*/

#include <automata/config/config.hpp>

#include <automata/regexp/regexp_visitor.hpp>

#include <vector>
#include <set>

AUTOMATA_NAMESPACE_BEGIN;

class Regexp;

typedef enum {
	EMPTYSET,
	EPSILON,
	ATOMIC,
	ALTERNATIVE,
	CONCAT,
	KLEENE
} regexp_op_t;

struct Regexp_Lt_Compare {
	
	bool operator()(Regexp const *, Regexp const*);
	bool operator()(::std::pair<Regexp *, regexp_op_t> const& a, ::std::pair<Regexp *, regexp_op_t> const& b);
};

class Simplify_Visitor : public Regexp_Visitor
{
	private:
		/*! \copydoc doc_self
		*/
		typedef Simplify_Visitor Self;

	public:
		/*! \brief Constructor
		*/
		Simplify_Visitor();

		/*! \brief Destructor
		*/
		virtual ~Simplify_Visitor();
		
		virtual void visit( Atomic_Regexp_Interface const* n );
		virtual void visit( Concat_Regexp const* n );
		virtual void visit( Alternative_Regexp const* n );
		virtual void visit( Kleene_Regexp const* n );

		inline bool has_simplifications() const;
		inline Regexp * swap(Regexp * r);
		void reset();

	private:
		bool m_modified;
		Regexp * m_top;
		::std::vector< regexp_op_t > m_stack;
		::std::vector< ::std::set< ::std::pair<Regexp *, regexp_op_t>, Regexp_Lt_Compare > > m_alternatives_eq_stack;

		virtual void visit( Atomic_Regexp_Interface const* n ) const;
		virtual void visit( Concat_Regexp const* n ) const;
		virtual void visit( Alternative_Regexp const* n ) const;
		virtual void visit( Kleene_Regexp const* n ) const;

		Simplify_Visitor( Self const& rhs );
		Self& operator=( Self const& rhs );
};
		
inline bool Simplify_Visitor::has_simplifications() const {
	return m_modified;
}

inline Regexp * Simplify_Visitor::swap(Regexp * r) {
	Regexp * ret(m_top);
	m_top = r;
	return ret;
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__SIMPLIFY_VISITOR_HPP */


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
#include <automata/regexp/regexp.hpp>

#include <vector>
#include <set>
#include <map>

AUTOMATA_NAMESPACE_BEGIN;

typedef enum {
	EMPTYSET,
	EPSILON,
	ATOMIC,
	ALTERNATIVE,
	CONCAT,
	KLEENE
} regexp_op_t;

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
		class Smart_Regexp_Ptr {
				typedef Smart_Regexp_Ptr Self;
			public:
				explicit Smart_Regexp_Ptr(Simplify_Visitor & vs);
				Smart_Regexp_Ptr(Self const& rhs);
				Self& operator=(Self const& rhs);
				void operator=(Regexp * rhs);
				Regexp * get_ptr();
				~Smart_Regexp_Ptr();
			private:
				Simplify_Visitor & m_simplify;
				Regexp * m_ptr;
		};

		bool m_modified;
		Smart_Regexp_Ptr m_top;
		::std::vector< regexp_op_t > m_stack;
		typedef ::std::map<Regexp const *, ::std::pair< Regexp *, regexp_op_t >, Regexp_Lt_Compare > cache_t;
		cache_t m_cache;
		::std::multimap<Regexp *, cache_t::iterator> m_reverse_cache;

		bool cached(Regexp const * r);
		void update_cache(Regexp const * r);
		void prune_cache(Regexp * r);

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
	Regexp * ret(m_top.get_ptr());
	ret->incr_ref_count();
	m_top = r;
	ret->decr_ref_count();
	return ret;
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__SIMPLIFY_VISITOR_HPP */


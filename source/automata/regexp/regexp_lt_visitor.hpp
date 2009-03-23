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

#ifndef AUTOMATA__REGEXP__REGEXP_LT_VISITOR_HPP
#define AUTOMATA__REGEXP__REGEXP_LT_VISITOR_HPP

/*! \file automata/regexp/regexp_lt_visitor.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:12:36 CET 2009
*/

#include <automata/config/config.hpp>
#include <automata/config/annotations.hpp>

#include <automata/regexp/regexp_visitor.hpp>
#include <automata/regexp/atomic_regexp.hpp>
#include <automata/regexp/alternative_regexp.hpp>
#include <automata/regexp/concat_regexp.hpp>
#include <automata/regexp/kleene_regexp.hpp>

#if AUTOMATA_DEBUG__LEVEL__ > -1
#  include <diagnostics/basic_exceptions/not_implemented.hpp>
#  include <diagnostics/basic_exceptions/violated_invariance.hpp>
#endif

AUTOMATA_NAMESPACE_BEGIN;

class Regexp_Lt_Visitor : public Regexp_Visitor
{
	private:
		/*! \copydoc doc_self
		*/
		typedef Regexp_Lt_Visitor Self;

	public:
		/*! \brief Constructor
		*/
		Regexp_Lt_Visitor();

		/*! \brief Destructor
		*/
		virtual ~Regexp_Lt_Visitor();

		template <typename A, typename B>
		inline bool cmp_lt( A const* a, B const* b );

		/*! \brief Compare @a a and @a b as a functor
		 *
		 * \return cmp_lt( a, b )
		*/
		bool operator()( Regexp const* a, Regexp const* b );
		
		/*! \brief Compare @a a and @a b as a functor
		 *
		 * \return cmp_lt( &a, &b )
		*/
		bool operator()( Regexp const& a, Regexp const& b );
		
		virtual void visit( Atomic_Regexp_Interface const* n );
		virtual void visit( Concat_Regexp const* n );
		virtual void visit( Alternative_Regexp const* n );
		virtual void visit( Kleene_Regexp const* n );

	protected:
		/*! \brief Compare an unidentified AST node to some other node of an AST
		*/
		template <typename T>
		class Compare_To_Visitor : public Regexp_Visitor
		{
			private:
				/*! \copydoc doc_self
				*/
				typedef Compare_To_Visitor< T > Self;
				/*! \brief The real compare object
				*/
				Regexp_Lt_Visitor & m_comparison;
				/*! \brief The other node
				*/
				T const * m_other_node;
				/*! \brief Store the result of the comparison
				*/
				bool m_inner_lt;

			public:
				/*! \brief Constructor
				 * \param cmp Comparer
				 * \param other The node to compare to
				*/
				Compare_To_Visitor( Regexp_Lt_Visitor & cmp, T const * other );

				/*! \brief Destructor
				*/
				virtual ~Compare_To_Visitor();

				inline bool is_lt() const;

				/*! \{ 
				 * \brief Visit a node of the respective type and call the appropriate
				 * compare function
				 * \param n AST node
				*/
				virtual void visit( Atomic_Regexp_Interface const* n );
				virtual void visit( Concat_Regexp const* n );
				virtual void visit( Alternative_Regexp const* n );
				virtual void visit( Kleene_Regexp const* n );
				/*! \} */

			private:
				virtual void visit( Atomic_Regexp_Interface const* n ) const;
				virtual void visit( Concat_Regexp const* n ) const;
				virtual void visit( Alternative_Regexp const* n ) const;
				virtual void visit( Kleene_Regexp const* n ) const;
				/*! \copydoc copy_constructor
				*/
				Compare_To_Visitor( Self const& rhs );
				/*! \copydoc assignment_op
				*/
				Self& operator=( Self const& rhs );
		};

	private:
		Regexp const * m_other;
		bool m_lt;
		
		virtual void visit( Atomic_Regexp_Interface const* n ) const;
		virtual void visit( Concat_Regexp const* n ) const;
		virtual void visit( Alternative_Regexp const* n ) const;
		virtual void visit( Kleene_Regexp const* n ) const;

		Regexp_Lt_Visitor( Self const& rhs );
		Self& operator=( Self const& rhs );
};

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Regexp const* a, Regexp const* b )
{
	if (a == b) return false;
	m_other = b;
	a->accept(this);
	return m_lt;
}

template <typename T>
Regexp_Lt_Visitor::Compare_To_Visitor<T>::Compare_To_Visitor(
		Regexp_Lt_Visitor & cmp, T const * other )
: m_comparison( cmp ), m_other_node( other ), m_inner_lt( false )
{
}
				
template <typename T>
Regexp_Lt_Visitor::Compare_To_Visitor<T>::~Compare_To_Visitor()
{
}
				
template <typename T>
inline bool Regexp_Lt_Visitor::Compare_To_Visitor<T>::is_lt() const
{
	return m_inner_lt;
}


/*! \brief Common code for any type of comparison
*/
#define LT_COMPARISON_BUILDER( CL ) \
template<> \
inline bool Regexp_Lt_Visitor::cmp_lt( CL const* a, Regexp const* b ) \
{ \
	Compare_To_Visitor< CL > v( *this, a ); \
	b->accept( &v ); \
	return v.is_lt(); \
} DUMMY_FUNC

#define LT_VISIT_BUILDER_1( CL ) \
void Regexp_Lt_Visitor::visit( CL const* a ) \
{ \
	m_lt = cmp_lt( a, m_other ); \
} \
\
void Regexp_Lt_Visitor::visit( CL const* a ) const \
{ \
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false); \
} DUMMY_FUNC

#define LT_VISIT_BUILDER_2( CL ) \
template <typename T> \
void Regexp_Lt_Visitor::Compare_To_Visitor<T>::visit( CL const* n ) \
{ \
	m_inner_lt = m_comparison.cmp_lt< T, CL >( m_other_node, n ); \
} \
\
template <typename T> \
void Regexp_Lt_Visitor::Compare_To_Visitor<T>::visit( CL const* a ) const \
{ \
	AUTOMATA_AUDIT_ASSERT(::diagnostics::Not_Implemented, false); \
} DUMMY_FUNC

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Atomic_Regexp_Interface const* a, Atomic_Regexp_Interface const* b )
{
	if (a == b) return false;
	return (*a <= *b) && !(*b <= *a);
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Atomic_Regexp_Interface const* a, Alternative_Regexp const* b )
{
	return true;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Atomic_Regexp_Interface const* a, Concat_Regexp const* b )
{
	return true;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Atomic_Regexp_Interface const* a, Kleene_Regexp const* b )
{
	return true;
}

LT_COMPARISON_BUILDER(Atomic_Regexp_Interface);

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Alternative_Regexp const* a, Atomic_Regexp_Interface const* b )
{
	return false;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Alternative_Regexp const* a, Alternative_Regexp const* b )
{
	if (a->get_children().size() < b->get_children().size()) return true;
	if (a->get_children().size() > b->get_children().size()) return false;
	for (::std::set< Regexp *, Regexp_Lt_Compare >::const_iterator itera(a->get_children().begin()),
			iterb(b->get_children().begin());
			itera != a->get_children().end() && iterb != b->get_children().end();
			++itera, ++iterb) {
		if (*itera == *iterb) continue;
		if (cmp_lt(*itera, *iterb)) return true;
		if (cmp_lt(*iterb, *itera)) return false;
	}
	return false;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Alternative_Regexp const* a, Concat_Regexp const* b )
{
	return true;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Alternative_Regexp const* a, Kleene_Regexp const* b )
{
	return true;
}

LT_COMPARISON_BUILDER(Alternative_Regexp);

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Concat_Regexp const* a, Atomic_Regexp_Interface const* b )
{
	return false;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Concat_Regexp const* a, Alternative_Regexp const* b )
{
	return false;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Concat_Regexp const* a, Concat_Regexp const* b )
{
	if (a->get_first() == b->get_first()) return cmp_lt(a->get_next(), b->get_next());
	if (cmp_lt(a->get_first(), b->get_first())) return true;
	return (!cmp_lt(b->get_first(), a->get_first()) && cmp_lt(a->get_next(), b->get_next()));
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Concat_Regexp const* a, Kleene_Regexp const* b )
{
	return true;
}

LT_COMPARISON_BUILDER(Concat_Regexp);

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Kleene_Regexp const* a, Atomic_Regexp_Interface const* b )
{
	return false;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Kleene_Regexp const* a, Alternative_Regexp const* b )
{
	return false;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Kleene_Regexp const* a, Concat_Regexp const* b )
{
	return false;
}

template<>
inline bool Regexp_Lt_Visitor::cmp_lt( Kleene_Regexp const* a, Kleene_Regexp const* b )
{
	return cmp_lt(a->get_child(), b->get_child());
}

LT_COMPARISON_BUILDER(Kleene_Regexp);

LT_VISIT_BUILDER_2(Atomic_Regexp_Interface);
LT_VISIT_BUILDER_2(Alternative_Regexp);
LT_VISIT_BUILDER_2(Concat_Regexp);
LT_VISIT_BUILDER_2(Kleene_Regexp);

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__REGEXP_LT_VISITOR_HPP */


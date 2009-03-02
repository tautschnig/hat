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

#ifndef AUTOMATA__REGEXP__REGEXP_VISITOR_HPP
#define AUTOMATA__REGEXP__REGEXP_VISITOR_HPP

/*! \file automata/regexp/regexp_visitor.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Mon Mar 02 19:13:08 CET 2009
*/

#include <automata/config/config.hpp>

AUTOMATA_NAMESPACE_BEGIN;

class Atomic_Regexp_Interface;
class Concat_Regexp;
class Alternative_Regexp;
class Kleene_Regexp;

/*! \brief Interface of an AST visitor
 *
 * Any other visitor of the AST should inherit from this one.
 *
*/
class Regexp_Visitor
{
	public:
		/*! \brief Destructor
		*/
		virtual ~Regexp_Visitor();

		virtual void visit( Atomic_Regexp_Interface const* n ) = 0;
		virtual void visit( Atomic_Regexp_Interface const* n ) const = 0;

		virtual void visit( Concat_Regexp const* n ) = 0;
		virtual void visit( Concat_Regexp const* n ) const = 0;

		virtual void visit( Alternative_Regexp const* n ) = 0;
		virtual void visit( Alternative_Regexp const* n ) const = 0;

		virtual void visit( Kleene_Regexp const* n ) = 0;
		virtual void visit( Kleene_Regexp const* n ) const = 0;
};

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__REGEXP__REGEXP_VISITOR_HPP */

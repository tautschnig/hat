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

#ifndef AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_HPP
#define AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_HPP

/*! \file automata/cursors/state_degree_cursor.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Tue Mar 03 00:24:19 CET 2009
*/

#include <automata/config/config.hpp>
#include <concept.h>

AUTOMATA_NAMESPACE_BEGIN;

template <typename NFA>
class State_Degree_Cursor : public ::astl::cursor_concept {
		typedef State_Degree_Cursor<NFA> Self;
	public:
		typedef typename NFA::char_type char_type;
		typedef typename NFA::state_type state_type;

		explicit State_Degree_Cursor(NFA const& nfa);

		bool forward();

		bool exists(char_type const& a);
		
		/*! \brief Destructor
		*/
		virtual ~State_Degree_Cursor();

	private:
		NFA const& m_nfa;

		State_Degree_Cursor(const Self& rhs);
		Self& operator=(const Self& rhs);
};

template <typename NFA>
State_Degree_Cursor<NFA>::~State_Degree_Cursor() {
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_HPP */


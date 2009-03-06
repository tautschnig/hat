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

#ifndef AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_INTERFACE_HPP
#define AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_INTERFACE_HPP

/*! \file automata/cursors/state_degree_cursor_interface.hpp
 * \brief TODO
 *
 * $Id$
 * \author Michael Tautschnig  <mt@debian.org>
 * \date   Thu Mar 05 17:38:47 CET 2009
*/

#include <automata/config/config.hpp>

AUTOMATA_NAMESPACE_BEGIN;

template <typename NFA>
class State_Degree_Cursor_Interface {
		typedef State_Degree_Cursor_Interface<NFA> Self;
	public:
		typedef typename NFA::state_type state_type;

		/** Returns the identifier of the state that this cursor points to */
		virtual state_type src() const = 0; 
		
		/** Moves along the outgoing transition labeled with @c a if defined,
		  otherwise moves to sink state and returns @c false */
		virtual bool forward() = 0;

		/** Update the cursor in case of changes to the transition relation */
		virtual void add_trans(state_type const& src, state_type const& aim) = 0;
		virtual void del_trans(state_type const& src, state_type const& aim) = 0;

		/*! \brief Destructor
		*/
		virtual ~State_Degree_Cursor_Interface();

};

template <typename NFA>
State_Degree_Cursor_Interface<NFA>::~State_Degree_Cursor_Interface() {
}

AUTOMATA_NAMESPACE_END;

#endif /* AUTOMATA__CURSORS__STATE_DEGREE_CURSOR_INTERFACE_HPP */


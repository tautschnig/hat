/* -*- Mode: C++; tab-width: 4 -*- */
/* vi: set ts=4 sw=4 noexpandtab: */

/*******************************************************************************
 * Hessen Automata Library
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

#ifndef HAT__CONFIG__CONFIG_HPP
#define HAT__CONFIG__CONFIG_HPP

////////////////////////////////////////////////////////////////////////////////
/**
 * @file hat/config/config.hpp
 *
 * @brief Definition of the namespace macros and general defines.
 *
 * This file must be included by all components.
 *
 *
 * $Id$
 *
 * @author Michael Tautschnig <tautschn@model.in.tum.de>
 * @date   Wed Sep 07 23:27:30 CEST 2005
*/

/** @cond  */ 
#ifndef DUMMY_FUNC
#define DUMMY_FUNC void dummy_for_semicolon_do_not_use()
#endif
/** @endcond */

////////////////////////////////////////////////////////////////////////////////
/**
 * @brief Use this macro to start the @ref hat_namespace "hat" 
 * namespace.
 *
 * Always put a ; after the macro, it includes some dummy code to keep the
 * compiler from warning about useless &ldquo;;&rdquo; (copied from diagnostics,
 * credits go to Christian Schallhart).
 *
 * @namespace hat @anchor hat_namespace
 *
*/
#define HAT_NAMESPACE_BEGIN namespace hat { DUMMY_FUNC

////////////////////////////////////////////////////////////////////////////////
/**
 * @brief Macro to end the @ref hat_namespace "hat" namespace.
 *
*/
#define HAT_NAMESPACE_END } DUMMY_FUNC


////////////////////////////////////////////////////////////////////////////////
/**
 * @brief Macro for no throws
 *
 * Depending on the standard library, it is necessary to declare some methods
 * and procedures with a throw() (e.g. ::std::exception::what). Sometimes,
 * one can omit the throw(). 
 *
 * In general, we do not use throw declaration, since they cause code
 * to be emitted at each call of the method. Thus, if we can, we
 * define the following macro as empty -- if this does not work, we
 * define it as throw().
 */ 
#define HAT_NO_THROW throw()


////////////////////////////////////////////////////////////////////////////////
/**
 * @mainpage Introduction to Hessen Automata Library
 *
 * @section intro Introduction to Hessen Automata Library
 *
 * The Hessen Automata Library
 *
 * &copy; 2009 Michael Tautschnig
 *
*/
   
////////////////////////////////////////////////////////////////////////////////
/**
 * @addtogroup copy_constructor 
 * 
 * @{
 * @brief Copy constructor. Not implemented.
 *
 * @param rhs Source object
 * @}
 *
 * @addtogroup assignment_op
 * 
 * @{
 * @brief Assignment operator. Not implemented.
 *
 * @param rhs Source object
 *
 * @return Reference to modified Variable object. 
 * @}
 *
 * @addtogroup doc_self
 *
 * @{
 * @brief Just a shorthand to save some typing
 * @}
 * 
*/

#endif /* HAT__CONFIG__CONFIG_HPP */

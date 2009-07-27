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

#ifndef HAT__CONFIG__ANNOTATIONS_HPP
#define HAT__CONFIG__ANNOTATIONS_HPP

/**
 * @file hat/config/annotations.hpp
 *
 * $Id$
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Conditional Macros for annotating a
 * library. This file is meant as a template for a library specific
 * interface. 
 *
 */

#ifndef HAT_DEBUG__LEVEL__
#  define HAT_DEBUG__LEVEL__ -1
#endif

#ifndef DEBUG__LEVEL__
#  define DEBUG__LEVEL__ HAT_DEBUG__LEVEL__
#endif

#if HAT_DEBUG__LEVEL__ >= 0
#  include <diagnostics/macros/check_annotation.hpp>
#  include <diagnostics/macros/assert_annotation.hpp>
#  include <diagnostics/macros/block_annotation.hpp>
#  include <diagnostics/macros/invariance_annotation.hpp>
#  include <diagnostics/macros/exceptionless_block_annotation.hpp>
#  include <diagnostics/macros/relation_modifier.hpp>
#else
# define DIAGNOSTICS_RELATION(ARG1, ARG2, ARG3, ARG4, ARG5) ((void)0)
#endif


#ifndef HAT_BASE_EXCEPTION_TYPE
#  define HAT_BASE_EXCEPTION_TYPE ::std::exception
#  include <exception>
#  define HAT_BASE_EXCEPTION_STR_WHAT(EX) (::std::string("EXCEPTION=\"") + "\" WHAT=\"" + (EX).what() + "\"")
#endif


#ifndef HAT_HANDLE_TEST_EXCEPTION_EXPLICITLY
#  define HAT_HANDLE_TEST_EXCEPTION_EXPLICITLY 1
#endif


#ifndef HAT_FAILED_ASSERT_ACTION
#  define HAT_FAILED_ASSERT_ACTION(LEVEL,NAME,COND) throw NAME(#COND)
#endif

#ifndef HAT_FAILED_ASSERT_ACTION1
#  define HAT_FAILED_ASSERT_ACTION1(LEVEL,NAME,COND,EXCEP_WHAT) throw NAME(EXCEP_WHAT)
#endif

#ifndef HAT_FAILED_CHECK_ACTION
#  define HAT_FAILED_CHECK_ACTION(LEVEL,NAME,COND) throw NAME(#COND)
#endif

#ifndef HAT_FAILED_CHECK_ACTION1
#  define HAT_FAILED_CHECK_ACTION1(LEVEL,NAME,COND,EXCEP_WHAT) throw NAME(EXCEP_WHAT)
#endif


#ifndef HAT_NR_WHAT_DEFAULT
#  define HAT_NR_WHAT_DEFAULT 0
#endif 

////////////////////////////////////////////////////////////////////////////////

// derived config

#if HAT_DEBUG__LEVEL__ >= 0
#if HAT_HANDLE_TEST_EXCEPTION_EXPLICITLY == 1
#  include <diagnostics/unittest/test_exception.hpp>
#endif
#endif

#ifndef HAT_BASE_EXCEPTION_STR_WHAT
#  warning HAT_BASE_EXCEPTION_STR_WHAT not defined
#endif

////////////////////////////////////////////////////////////////////////////////

// AUDIT

#if HAT_DEBUG__LEVEL__ > 1

#  define HAT_AUDIT_TRACE(STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_AUDIT,::diagnostics::TYPE_TRACE,HAT_NR_WHAT_DEFAULT,(STR_WHAT))
#  define HAT_AUDIT_BINARY_TRACE(STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_AUDIT,::diagnostics::TYPE_TRACE_BINARY,HAT_NR_WHAT_DEFAULT,(STR_WHAT))

#  define HAT_AUDIT_TRACE1(NR_WHAT,STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_AUDIT,::diagnostics::TYPE_TRACE,(NR_WHAT),(STR_WHAT))
#  define HAT_AUDIT_BINARY_TRACE1(NR_WHAT,STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_AUDIT,::diagnostics::TYPE_TRACE_BINARY,(NR_WHAT),(STR_WHAT))


#  define HAT_AUDIT_BLOCK_ENTER(STR_WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,HAT_NR_WHAT_DEFAULT,(STR_WHAT))
#  define HAT_AUDIT_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define HAT_AUDIT_BLOCK_GUARD(STR_WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,HAT_NR_WHAT_DEFAULT,(STR_WHAT))

#  define HAT_AUDIT_PROCEDURE_ENTER(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("PROCEDURE=\"") + DIAGNOSTICS_FUNC_NAME + "\" " + (STR_WHAT))
#  define HAT_AUDIT_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define HAT_AUDIT_PROCEDURE_GUARD(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("PROCEDURE=\"") + DIAGNOSTICS_FUNC_NAME + "\" " + (STR_WHAT))

#  define HAT_AUDIT_METHOD_ENTER(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("METHOD=\"") + DIAGNOSTICS_FUNC_NAME + "\" " + (STR_WHAT))
#  define HAT_AUDIT_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define HAT_AUDIT_METHOD_GUARD(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_AUDIT, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("METHOD=\"") + DIAGNOSTICS_FUNC_NAME + "\" " + (STR_WHAT))

#  define HAT_AUDIT_ASSERT(NAME,COND) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_AUDIT,\
                            HAT_NR_WHAT_DEFAULT,\
                            "CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\"",\
                            (COND),\
                            HAT_FAILED_ASSERT_ACTION(::diagnostics::LEVEL_AUDIT,NAME,COND))
#  define HAT_AUDIT_ASSERT1(NAME,COND,EXCEP_WHAT) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_AUDIT,\
                            HAT_NR_WHAT_DEFAULT,\
                            ::std::string("CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\" WHAT=\"") + (EXCEP_WHAT) + "\"",\
                            (COND),\
                            HAT_FAILED_ASSERT_ACTION1(::diagnostics::LEVEL_AUDIT,NAME,COND,EXCEP_WHAT))
#  define HAT_AUDIT_ASSERT_LOG(NAME,COND) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_AUDIT,\
                            HAT_NR_WHAT_DEFAULT,\
                            "CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\"",\
                            (COND),\
                            ((void)0))
#  define HAT_AUDIT_ASSERT_LOG1(NAME,COND,EXCEP_WHAT) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_AUDIT,\
                            HAT_NR_WHAT_DEFAULT,\
                            ::std::string("CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\" WHAT=\"") + (EXCEP_WHAT) + "\"",\
                            (COND),\
                            ((void)0))
#  define HAT_AUDIT_CHECK(NAME,COND) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_AUDIT,\
                           HAT_NR_WHAT_DEFAULT,\
                           "CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\"",\
                           (COND),\
                           HAT_FAILED_CHECK_ACTION(::diagnostics::LEVEL_AUDIT,NAME,COND))
#  define HAT_AUDIT_CHECK1(NAME,COND,STR_WHAT) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_AUDIT,\
                           HAT_NR_WHAT_DEFAULT,\
                           ::std::string("CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\" WHAT=\"") + (STR_WHAT) + "\"",\
                           (COND),\
                           HAT_FAILED_CHECK_ACTION1(::diagnostics::LEVEL_AUDIT,NAME,COND,STR_WHAT))

#  define HAT_AUDIT_CLASS_THROWING_INVARIANCE_ENTER DIAGNOSTICS_BASE_CLASS_THROWING_INVARIANCE_ENTER
#  define HAT_AUDIT_CLASS_THROWING_INVARIANCE_EXIT  \
    DIAGNOSTICS_BASE_CLASS_THROWING_INVARIANCE_EXIT(::diagnostics::LEVEL_AUDIT,\
                                           HAT_NR_WHAT_DEFAULT, \
                                           HAT_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                           HAT_BASE_EXCEPTION_TYPE,\
                                           HAT_BASE_EXCEPTION_STR_WHAT)

#  define HAT_AUDIT_CLASS_INVARIANCE_GUARD DIAGNOSTICS_BASE_CLASS_INVARIANCE_GUARD
#  define HAT_AUDIT_CLASS_INVARIANCE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#  define HAT_AUDIT_CLASS_INVARIANCE_EXIT  DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT

#  define HAT_AUDIT_CLASS_INVARIANCE_ASSERT  DIAGNOSTICS_BASE_CLASS_INVARIANCE_ASSERT

#  define HAT_AUDIT_EXCEPTIONLESS_BLOCK_ENTER  DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER
#  define HAT_AUDIT_EXCEPTIONLESS_BLOCK_EXIT  \
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(::diagnostics::LEVEL_AUDIT,\
                                              HAT_NR_WHAT_DEFAULT, \
                                              true,\
                                              HAT_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                              HAT_BASE_EXCEPTION_TYPE,\
                                              HAT_BASE_EXCEPTION_STR_WHAT)
#  define HAT_AUDIT_EXEC(CMD) CMD
#  define HAT_AUDIT_EXEC_ENTER do { ((void)0)
#  define HAT_AUDIT_EXEC_EXIT  } while(false)

#else

#  define HAT_AUDIT_TRACE(STR_WHAT)        ((void)0)
#  define HAT_AUDIT_BINARY_TRACE(STR_WHAT) ((void)0)
#  define HAT_AUDIT_TRACE1(NR_WHAT,STR_WHAT)        ((void)0)
#  define HAT_AUDIT_BINARY_TRACE1(NR_WHAT,STR_WHAT) ((void)0)

#  define HAT_AUDIT_BLOCK_ENTER(STR_WHAT) do {
#  define HAT_AUDIT_BLOCK_EXIT            } while(false)
#  define HAT_AUDIT_BLOCK_GUARD(STR_WHAT) ((void)0)

#  define HAT_AUDIT_PROCEDURE_ENTER(STR_WHAT) do {
#  define HAT_AUDIT_PROCEDURE_EXIT            } while(false)
#  define HAT_AUDIT_PROCEDURE_GUARD(STR_WHAT) ((void)0)

#  define HAT_AUDIT_METHOD_ENTER(STR_WHAT) do {
#  define HAT_AUDIT_METHOD_EXIT            } while(false)
#  define HAT_AUDIT_METHOD_GUARD(STR_WHAT) ((void)0)

#  define HAT_AUDIT_ASSERT(NAME,COND)           ((void)0)
#  define HAT_AUDIT_ASSERT1(NAME,COND,STR_WHAT) ((void)0)
#  define HAT_AUDIT_ASSERT_LOG(NAME,COND)           ((void)0)
#  define HAT_AUDIT_ASSERT_LOG1(NAME,COND,STR_WHAT) ((void)0)
#  define HAT_AUDIT_CHECK(NAME,COND)            ((void)0)
#  define HAT_AUDIT_CHECK1(NAME,COND,STR_WHAT)  ((void)0)

#  define HAT_AUDIT_CLASS_THROWING_INVARIANCE_ENTER do {
#  define HAT_AUDIT_CLASS_THROWING_INVARIANCE_EXIT  } while(false)

#  define HAT_AUDIT_CLASS_INVARIANCE_GUARD ((void)0)
#  define HAT_AUDIT_CLASS_INVARIANCE_ENTER do {
#  define HAT_AUDIT_CLASS_INVARIANCE_EXIT  } while(false)

#  define HAT_AUDIT_CLASS_INVARIANCE_ASSERT  ((void)0)


#  define HAT_AUDIT_EXCEPTIONLESS_BLOCK_ENTER do {
#  define HAT_AUDIT_EXCEPTIONLESS_BLOCK_EXIT  } while(false)

#  define HAT_AUDIT_EXEC(CMD) ((void)0)
#  define HAT_AUDIT_EXEC_ENTER do { if(false) do { ((void)0)
#  define HAT_AUDIT_EXEC_EXIT  } while(false); } while(false)

#endif


////////////////////////////////////////////////////////////////////////////////

#if HAT_DEBUG__LEVEL__ > 0

#  define HAT_DEBUG_TRACE(STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_DEBUG,::diagnostics::TYPE_TRACE,HAT_NR_WHAT_DEFAULT,(STR_WHAT))
#  define HAT_DEBUG_BINARY_TRACE(STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_DEBUG,::diagnostics::TYPE_TRACE_BINARY,HAT_NR_WHAT_DEFAULT,(STR_WHAT))

#  define HAT_DEBUG_BLOCK_ENTER(STR_WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,HAT_NR_WHAT_DEFAULT,(STR_WHAT))
#  define HAT_DEBUG_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define HAT_DEBUG_BLOCK_GUARD(STR_WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,HAT_NR_WHAT_DEFAULT,(STR_WHAT))

#  define HAT_DEBUG_PROCEDURE_ENTER(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("PROCEDURE=\"" DIAGNOSTICS_FUNC_NAME "\" ") + (STR_WHAT))
#  define HAT_DEBUG_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define HAT_DEBUG_PROCEDURE_GUARD(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("PROCEDURE=\"" DIAGNOSTICS_FUNC_NAME "\" ") + (STR_WHAT))

#  define HAT_DEBUG_METHOD_ENTER(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("METHOD=\"" DIAGNOSTICS_FUNC_NAME "\" ") + (STR_WHAT))
#  define HAT_DEBUG_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#  define HAT_DEBUG_METHOD_GUARD(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_DEBUG, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("METHOD=\"" DIAGNOSTICS_FUNC_NAME "\" ") + (STR_WHAT))

#  define HAT_DEBUG_ASSERT(NAME,COND) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_DEBUG,\
                            HAT_NR_WHAT_DEFAULT,\
                            "CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\"",\
                            (COND),\
                            HAT_FAILED_ASSERT_ACTION(::diagnostics::LEVEL_DEBUG,NAME,COND))
#  define HAT_DEBUG_ASSERT1(NAME,COND,STR_WHAT) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_DEBUG,\
                            HAT_NR_WHAT_DEFAULT,\
                            ::std::string("CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\" WHAT=\"") + (STR_WHAT) + "\"",\
                            (COND),\
                            HAT_FAILED_ASSERT_ACTION1(::diagnostics::LEVEL_DEBUG,NAME,COND,STR_WHAT))
#  define HAT_DEBUG_CHECK(NAME,COND) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_DEBUG,\
                           HAT_NR_WHAT_DEFAULT,\
                           "CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\"",\
                           (COND),\
                           HAT_FAILED_CHECK_ACTION(::diagnostics::LEVEL_DEBUG,NAME,COND))
#  define HAT_DEBUG_CHECK1(NAME,COND,STR_WHAT) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_DEBUG,\
                           HAT_NR_WHAT_DEFAULT,\
                           ::std::string("CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\" WHAT=\"") + (STR_WHAT) + "\"",\
                           (COND),\
                           HAT_FAILED_CHECK_ACTION1(::diagnostics::LEVEL_DEBUG,NAME,COND,STR_WHAT))

#  define HAT_DEBUG_CLASS_THROWING_INVARIANCE_ENTER DIAGNOSTICS_BASE_CLASS_THROWING_INVARIANCE_ENTER
#  define HAT_DEBUG_CLASS_THROWING_INVARIANCE_EXIT  \
    DIAGNOSTICS_BASE_CLASS_THROWING_INVARIANCE_EXIT(::diagnostics::LEVEL_DEBUG,\
                                           HAT_NR_WHAT_DEFAULT, \
                                           HAT_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                           HAT_BASE_EXCEPTION_TYPE,\
                                           HAT_BASE_EXCEPTION_STR_WHAT)

#  define HAT_DEBUG_CLASS_INVARIANCE_GUARD DIAGNOSTICS_BASE_CLASS_INVARIANCE_GUARD
#  define HAT_DEBUG_CLASS_INVARIANCE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#  define HAT_DEBUG_CLASS_INVARIANCE_EXIT  DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT

#  define HAT_DEBUG_CLASS_INVARIANCE_ASSERT DIAGNOSTICS_BASE_CLASS_INVARIANCE_ASSERT


#  define HAT_DEBUG_EXCEPTIONLESS_BLOCK_ENTER  DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER
#  define HAT_DEBUG_EXCEPTIONLESS_BLOCK_EXIT  \
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(::diagnostics::LEVEL_DEBUG,\
                                              HAT_NR_WHAT_DEFAULT, \
                                              true,\
                                              HAT_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                              HAT_BASE_EXCEPTION_TYPE,\
                                              HAT_BASE_EXCEPTION_STR_WHAT)

#  define HAT_DEBUG_EXEC(CMD) CMD
#  define HAT_DEBUG_EXEC_ENTER do { ((void)0)
#  define HAT_DEBUG_EXEC_EXIT  } while(false)

#else

#  define HAT_DEBUG_TRACE(STR_WHAT)        ((void)0)
#  define HAT_DEBUG_BINARY_TRACE(STR_WHAT) ((void)0)

#  define HAT_DEBUG_BLOCK_ENTER(STR_WHAT) do {
#  define HAT_DEBUG_BLOCK_EXIT            } while(false)
#  define HAT_DEBUG_BLOCK_GUARD(STR_WHAT) ((void)0)

#  define HAT_DEBUG_PROCEDURE_ENTER(STR_WHAT) do {
#  define HAT_DEBUG_PROCEDURE_EXIT            } while(false)
#  define HAT_DEBUG_PROCEDURE_GUARD(STR_WHAT) ((void)0)

#  define HAT_DEBUG_METHOD_ENTER(STR_WHAT) do {
#  define HAT_DEBUG_METHOD_EXIT            } while(false)
#  define HAT_DEBUG_METHOD_GUARD(STR_WHAT) ((void)0)

#  define HAT_DEBUG_ASSERT(NAME,COND)           ((void)0)
#  define HAT_DEBUG_ASSERT1(NAME,COND,STR_WHAT) ((void)0)
#  define HAT_DEBUG_CHECK(NAME,COND)            ((void)0)
#  define HAT_DEBUG_CHECK1(NAME,COND,STR_WHAT)  ((void)0)

#  define HAT_DEBUG_CLASS_THROWING_INVARIANCE_ENTER do {
#  define HAT_DEBUG_CLASS_THROWING_INVARIANCE_EXIT  } while(false)

#  define HAT_DEBUG_CLASS_INVARIANCE_GUARD ((void)0)
#  define HAT_DEBUG_CLASS_INVARIANCE_ENTER do {
#  define HAT_DEBUG_CLASS_INVARIANCE_EXIT  } while(false)

#  define HAT_DEBUG_CLASS_INVARIANCE_ASSERT  ((void)0)


#  define HAT_DEBUG_EXCEPTIONLESS_BLOCK_ENTER do {
#  define HAT_DEBUG_EXCEPTIONLESS_BLOCK_EXIT  } while(false)

#  define HAT_DEBUG_EXEC(CMD) ((void)0)
#  define HAT_DEBUG_EXEC_ENTER do { if(false) do { ((void)0)
#  define HAT_DEBUG_EXEC_EXIT  } while(false); } while(false)

#endif


////////////////////////////////////////////////////////////////////////////////

#if HAT_DEBUG__LEVEL__ >= 0

#define HAT_PROD_TRACE(STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_PROD,::diagnostics::TYPE_TRACE,HAT_NR_WHAT_DEFAULT,(STR_WHAT))
#define HAT_PROD_BINARY_TRACE(STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_PROD,::diagnostics::TYPE_TRACE_BINARY,HAT_NR_WHAT_DEFAULT,(STR_WHAT))

#define HAT_PROD_TRACE1(NR_WHAT,STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_PROD,::diagnostics::TYPE_TRACE,(NR_WHAT),(STR_WHAT))
#define HAT_PROD_BINARY_TRACE1(NR_WHAT,STR_WHAT) \
    DIAGNOSTICS_BASE_LOG(::diagnostics::LEVEL_PROD,::diagnostics::TYPE_TRACE_BINARY,(NR_WHAT),(STR_WHAT))


#define HAT_PROD_BLOCK_ENTER(STR_WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,HAT_NR_WHAT_DEFAULT,(STR_WHAT))
#define HAT_PROD_BLOCK_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#define HAT_PROD_BLOCK_GUARD(STR_WHAT)  \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_BLOCK_ENTER, \
                                 ::diagnostics::TYPE_BLOCK_EXIT,HAT_NR_WHAT_DEFAULT,(STR_WHAT))

#define HAT_PROD_PROCEDURE_ENTER(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("PROCEDURE=\"" DIAGNOSTICS_FUNC_NAME "\" ") + (STR_WHAT))
#define HAT_PROD_PROCEDURE_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#define HAT_PROD_PROCEDURE_GUARD(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_PROCEDURE_ENTER, \
                                 ::diagnostics::TYPE_PROCEDURE_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("PROCEDURE=\"" DIAGNOSTICS_FUNC_NAME "\" ") + (STR_WHAT))

#define HAT_PROD_METHOD_ENTER(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_ENTER(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("METHOD=\"" DIAGNOSTICS_FUNC_NAME "\" ") + (STR_WHAT))
#define HAT_PROD_METHOD_EXIT DIAGNOSTICS_BASE_BLOCK_EXIT
#define HAT_PROD_METHOD_GUARD(STR_WHAT) \
    DIAGNOSTICS_BASE_BLOCK_GUARD(::diagnostics::LEVEL_PROD, \
                                 ::diagnostics::TYPE_METHOD_ENTER, \
                                 ::diagnostics::TYPE_METHOD_EXIT,HAT_NR_WHAT_DEFAULT, \
                                 ::std::string("METHOD=\"" DIAGNOSTICS_FUNC_NAME "\" ") + (STR_WHAT))

#define HAT_PROD_ASSERT(NAME,COND) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_PROD,\
                            HAT_NR_WHAT_DEFAULT,\
                            "CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\"",\
                            (COND),\
                            HAT_FAILED_ASSERT_ACTION(::diagnostics::LEVEL_PROD,NAME,COND))
#define HAT_PROD_ASSERT1(NAME,COND,STR_WHAT) \
    DIAGNOSTICS_BASE_ASSERT(::diagnostics::LEVEL_PROD,\
                            HAT_NR_WHAT_DEFAULT,\
                            ::std::string("CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\" WHAT=\"") + (STR_WHAT) + "\"",\
                            (COND),\
                            HAT_FAILED_ASSERT_ACTION1(::diagnostics::LEVEL_PROD,NAME,COND,STR_WHAT))

#define HAT_PROD_CLASS_THROWING_INVARIANCE_ENTER DIAGNOSTICS_BASE_CLASS_THROWING_INVARIANCE_ENTER
#define HAT_PROD_CLASS_THROWING_INVARIANCE_EXIT  \
    DIAGNOSTICS_BASE_CLASS_THROWING_INVARIANCE_EXIT(::diagnostics::LEVEL_PROD,\
                                           HAT_NR_WHAT_DEFAULT, \
                                           HAT_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                           HAT_BASE_EXCEPTION_TYPE,\
                                           HAT_BASE_EXCEPTION_STR_WHAT)

#define HAT_PROD_CLASS_INVARIANCE_GUARD DIAGNOSTICS_BASE_CLASS_INVARIANCE_GUARD
#define HAT_PROD_CLASS_INVARIANCE_ENTER DIAGNOSTICS_BASE_CLASS_INVARIANCE_ENTER
#define HAT_PROD_CLASS_INVARIANCE_EXIT  DIAGNOSTICS_BASE_CLASS_INVARIANCE_EXIT

#define HAT_PROD_CLASS_INVARIANCE_ASSERT  DIAGNOSTICS_BASE_CLASS_INVARIANCE_ASSERT

#define HAT_PROD_EXCEPTIONLESS_BLOCK_ENTER  DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_ENTER
#define HAT_PROD_EXCEPTIONLESS_BLOCK_EXIT  \
    DIAGNOSTICS_BASE_EXCEPTIONLESS_BLOCK_EXIT(::diagnostics::LEVEL_PROD,\
                                              HAT_NR_WHAT_DEFAULT, \
                                              true,\
                                              HAT_HANDLE_TEST_EXCEPTION_EXPLICITLY,\
                                              HAT_BASE_EXCEPTION_TYPE,\
                                              HAT_BASE_EXCEPTION_STR_WHAT)

#else

#  define HAT_PROD_TRACE(STR_WHAT)        ((void)0)
#  define HAT_PROD_BINARY_TRACE(STR_WHAT) ((void)0)

#  define HAT_PROD_BLOCK_ENTER(STR_WHAT) do {
#  define HAT_PROD_BLOCK_EXIT            } while(false)
#  define HAT_PROD_BLOCK_GUARD(STR_WHAT) ((void)0)

#  define HAT_PROD_PROCEDURE_ENTER(STR_WHAT) do {
#  define HAT_PROD_PROCEDURE_EXIT            } while(false)
#  define HAT_PROD_PROCEDURE_GUARD(STR_WHAT) ((void)0)

#  define HAT_PROD_METHOD_ENTER(STR_WHAT) do {
#  define HAT_PROD_METHOD_EXIT            } while(false)
#  define HAT_PROD_METHOD_GUARD(STR_WHAT) ((void)0)

#  define HAT_PROD_ASSERT(NAME,COND)           if( ! ( COND ) ) throw NAME ( #COND )
#  define HAT_PROD_ASSERT1(NAME,COND,STR_WHAT) if( ! ( COND ) ) throw NAME ( STR_WHAT )

#  define HAT_PROD_CLASS_THROWING_INVARIANCE_ENTER do {
#  define HAT_PROD_CLASS_THROWING_INVARIANCE_EXIT  } while(false)

#  define HAT_PROD_CLASS_INVARIANCE_GUARD ((void)0)
#  define HAT_PROD_CLASS_INVARIANCE_ENTER do {
#  define HAT_PROD_CLASS_INVARIANCE_EXIT  } while(false)

#  define HAT_PROD_CLASS_INVARIANCE_ASSERT  ((void)0)


#  define HAT_PROD_EXCEPTIONLESS_BLOCK_ENTER do {
#  define HAT_PROD_EXCEPTIONLESS_BLOCK_EXIT  } while(false)

#endif


#if HAT_DEBUG__LEVEL__ > 0

#  define HAT_PROD_CHECK(NAME,COND) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_PROD,\
                           HAT_NR_WHAT_DEFAULT,\
                           "CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\"",\
                           (COND),\
                           HAT_FAILED_CHECK_ACTION(::diagnostics::LEVEL_PROD,NAME,COND))
#  define HAT_PROD_CHECK1(NAME,COND,STR_WHAT) \
    DIAGNOSTICS_BASE_CHECK(::diagnostics::LEVEL_PROD,\
                           HAT_NR_WHAT_DEFAULT,\
                           ::std::string("CONDITION=\"" #COND "\" EXCEPTION=\"" #NAME "\" WHAT=\"") + (STR_WHAT) + "\"",\
                           (COND),\
                           HAT_FAILED_CHECK_ACTION1(::diagnostics::LEVEL_PROD,NAME,COND,STR_WHAT))

#else

#  define HAT_PROD_CHECK(NAME,COND) \
    do { if(!(COND)) { HAT_FAILED_CHECK_ACTION(::diagnostics::LEVEL_PROD,NAME,COND); } } while(false)
#  define HAT_PROD_CHECK1(NAME,COND,STR_WHAT) \
    do { if(!(COND)) { HAT_FAILED_CHECK_ACTION1(::diagnostics::LEVEL_PROD,NAME,COND,STR_WHAT); } } while(false)

#endif

#define HAT_METHOD_GUARD(STR_WHAT) HAT_AUDIT_METHOD_GUARD(STR_WHAT); HAT_AUDIT_CLASS_INVARIANCE_GUARD 


#define HAT_AUDIT_ASSERT_RELATION(NAME,OP1,REL,OP2) \
       DIAGNOSTICS_RELATION(HAT_AUDIT_ASSERT1,NAME,OP1,REL,OP2)
#define HAT_AUDIT_CHECK_RELATION(NAME,OP1,REL,OP2) \
       DIAGNOSTICS_RELATION(HAT_AUDIT_CHECK1,NAME,OP1,REL,OP2)

#define HAT_DEBUG_ASSERT_RELATION(NAME,OP1,REL,OP2) \
       DIAGNOSTICS_RELATION(HAT_DEBUG_ASSERT1,NAME,OP1,REL,OP2)
#define HAT_DEBUG_CHECK_RELATION(NAME,OP1,REL,OP2) \
       DIAGNOSTICS_RELATION(HAT_DEBUG_CHECK1,NAME,OP1,REL,OP2)

#define HAT_PROD_ASSERT_RELATION(NAME,OP1,REL,OP2) \
       DIAGNOSTICS_RELATION(HAT_PROD_ASSERT1,NAME,OP1,REL,OP2)
#define HAT_PROD_CHECK_RELATION(NAME,OP1,REL,OP2) \
       DIAGNOSTICS_RELATION(HAT_PROD_CHECK1,NAME,OP1,REL,OP2)


#endif /* HAT__CONFIG__ANNOTATIONS_HPP */

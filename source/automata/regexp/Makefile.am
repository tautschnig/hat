# This Makefile.am is maintained by config/update-makefiles.pl, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

noinst_HEADERS = regexp.hpp regexp_visitor.hpp alternative_regexp.hpp atomic_regexp.hpp concat_regexp.hpp kleene_regexp.hpp  regexp_factory.hpp regexp_leq_visitor.hpp simplify_visitor.hpp regexp_index.hpp statistics_visitor.hpp regexp_lt_visitor.hpp
noinst_LTLIBRARIES = libregexp.la
libregexp_la_SOURCES = alternative_regexp.cpp atomic_regexp.cpp concat_regexp.cpp kleene_regexp.cpp regexp.cpp regexp_visitor.cpp  regexp_leq_visitor.cpp simplify_visitor.cpp regexp_index.cpp statistics_visitor.cpp regexp_lt_visitor.cpp
check_PROGRAMS = regexp_cmp regexp_simplify regexp_refcount
regexp_cmp_SOURCES = regexp_cmp.t.cpp
# add additional objects required to build regexp_cmp here, like
# regexp_cmp_LDADD = ../base/libbase.la libbla.la
regexp_cmp_LDADD = libregexp.la
# note that this entry (regexp_cmp_SOURCES, regexp_cmp_LDADD) will not be removed
# by update-makefiles.pl, if the sources files are removed;
# it must then be removed manually
regexp_simplify_SOURCES = regexp_simplify.t.cpp
# add additional objects required to build regexp_simplify here, like
# regexp_simplify_LDADD = ../base/libbase.la libbla.la
regexp_simplify_LDADD = libregexp.la
# note that this entry (regexp_simplify_SOURCES, regexp_simplify_LDADD) will not be removed
# by update-makefiles.pl, if the sources files are removed;
# it must then be removed manually
regexp_refcount_SOURCES = regexp_refcount.t.cpp
# add additional objects required to build regexp_refcount here, like
# regexp_refcount_LDADD = ../base/libbase.la libbla.la
regexp_refcount_LDADD = libregexp.la
# note that this entry (regexp_refcount_SOURCES, regexp_refcount_LDADD) will not be removed
# by update-makefiles.pl, if the sources files are removed;
# it must then be removed manually

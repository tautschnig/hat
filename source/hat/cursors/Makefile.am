# This Makefile.am is maintained by config/update-makefiles.pl, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

noinst_HEADERS =  state_degree_cursor.hpp nfa_mmap_backedge.hpp  delgado_morais.hpp independent_set_cursor.hpp state_elimination_cursor.hpp balanced_3_separator_cursor.hpp random_cursor.hpp
noinst_LTLIBRARIES = libcursors.la
libcursors_la_SOURCES = state_degree_cursor.cpp delgado_morais.cpp independent_set_cursor.cpp balanced_3_separator_cursor.cpp random_cursor.cpp

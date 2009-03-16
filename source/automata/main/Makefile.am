# This Makefile.am is maintained by config/update-makefiles.pl, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =
# NO_UPDATE_MAKEFILES
noinst_LTLIBRARIES = libmain.la
libmain_la_SOURCES = automata.cpp algorithms.cpp
libmain_la_LIBADD = ../parser/libparser.la ../regexp/libregexp.la
noinst_HEADERS = automata.hpp algorithms.hpp

bin_PROGRAMS = automata
automata_SOURCES = main.cpp
automata_LDFLAGS = libmain.la -L../../planar -lplanar

automata_DEPENDENCIES = libmain.la

check_PROGRAMS = full_loop
full_loop_SOURCES = full_loop.t.cpp
full_loop_LDADD = libmain.la
full_loop_LDFLAGS = -L../../planar -lplanar

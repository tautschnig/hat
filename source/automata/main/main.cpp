/* -*- Mode: C++; tab-width: 4 -*- */
/* vi: set ts=4 sw=4 noexpandtab: */

#include <automata/config/config.hpp>

/* diagnostics related stuff */
#if AUTOMATA_DEBUG__LEVEL__ >= 2
#  include <diagnostics/configuration.hpp>
#  include <diagnostics/logger/file_logger.hpp>
// #  include <diagnostics/logger/stream_logger.hpp>
// #  include <diagnostics/logger/intending_file_logger.hpp>
#  include <diagnostics/frame/type.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
void set_initial_loggers(::std::vector<Logger *> & loggers)
{
	loggers.push_back( new File_Logger("test/main.log") );
	// loggers.push_back( new Stream_Logger( ::std::cout ) );
}

DIAGNOSTICS_NAMESPACE_END;

#else
#  if AUTOMATA_DEBUG__LEVEL__ > -1
#    include <diagnostics/configuration.hpp>
#    include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Logger;

void set_initial_loggers(::std::vector<Logger *> & loggers)
{
}

DIAGNOSTICS_NAMESPACE_END;
#  endif
#endif
/* end diagnostics related stuff */

AUTOMATA_NAMESPACE_BEGIN;

extern int main( int argc, char* argv[] );

AUTOMATA_NAMESPACE_END;

int main( int argc, char* argv[] )
{
  int ret = ::automata::main( argc, argv );

  return ret;
}



/*
 * Function hooks for testing
 *
 * Copyright (C) 2008-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define PFF_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( PFF_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef PFF_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "pff_test_function_hooks.h"

#if defined( PFF_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*pff_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int pff_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( pff_test_real_vfprintf == NULL )
	{
		pff_test_real_vfprintf = dlsym(
		                          RTLD_NEXT,
		                          "vfprintf" );

		if( pff_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( pff_test_fprintf_attempts_before_fail == 0 )
	{
		pff_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( pff_test_fprintf_attempts_before_fail > 0 )
	{
		pff_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = pff_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*pff_test_real_fclose)( FILE * ) = NULL;
int pff_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( pff_test_real_fclose == NULL )
	{
		pff_test_real_fclose = dlsym(
		                        RTLD_NEXT,
		                        "fclose" );

		if( pff_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( pff_test_fclose_attempts_before_fail == 0 )
	{
		pff_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( pff_test_fclose_attempts_before_fail > 0 )
	{
		pff_test_fclose_attempts_before_fail--;
	}
	return( pff_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*pff_test_sighandler_t)( int );

static pff_test_sighandler_t (*pff_test_real_signal)( int, pff_test_sighandler_t ) = NULL;
int pff_test_signal_attempts_before_fail                                           = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
pff_test_sighandler_t signal(
                       int signum,
                       pff_test_sighandler_t handler )
{
	if( pff_test_real_signal == NULL )
	{
		pff_test_real_signal = dlsym(
		                        RTLD_NEXT,
		                        "signal" );

		if( pff_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( pff_test_signal_attempts_before_fail == 0 )
	{
		pff_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( pff_test_signal_attempts_before_fail > 0 )
	{
		pff_test_signal_attempts_before_fail--;
	}
	return( pff_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */

#if defined( HAVE_UNISTD_H )

static ssize_t (*pff_test_real_write)( int, const void *, size_t ) = NULL;
int pff_test_write_attempts_before_fail                            = -1;

/* Custom write for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of bytes written or -1 on error
 */
ssize_t write(
         int fd,
         const void *buffer,
         size_t count )
{
	if( pff_test_real_write == NULL )
	{
		pff_test_real_write = dlsym(
		                       RTLD_NEXT,
		                       "write" );

		if( pff_test_real_write == NULL )
		{
			return( -1 );
		}
	}
	if( pff_test_write_attempts_before_fail == 0 )
	{
		pff_test_write_attempts_before_fail = -1;

		return( -1 );
	}
	else if( pff_test_write_attempts_before_fail > 0 )
	{
		pff_test_write_attempts_before_fail--;
	}
	return( pff_test_real_write(
	         fd,
	         buffer,
	         count ) );
}

static int (*pff_test_real_close)( int ) = NULL;
int pff_test_close_attempts_before_fail  = -1;

/* Custom close for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or -1 on error
 */
int close(
     int fd )
{
	if( pff_test_real_close == NULL )
	{
		pff_test_real_close = dlsym(
		                       RTLD_NEXT,
		                       "close" );

		if( pff_test_real_close == NULL )
		{
			return( -1 );
		}
	}
	if( pff_test_close_attempts_before_fail == 0 )
	{
		pff_test_close_attempts_before_fail = -1;

		pff_test_real_close(
		 fd );

		return( -1 );
	}
	else if( pff_test_close_attempts_before_fail > 0 )
	{
		pff_test_close_attempts_before_fail--;
	}
	return( pff_test_real_close(
	         fd ) );
}

#endif /* defined( HAVE_UNISTD_H ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( PFF_TEST_FUNCTION_HOOKS ) */

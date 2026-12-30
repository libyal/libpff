/*
 * Tools info_handle type test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "pff_test_getopt.h"
#include "pff_test_libcerror.h"
#include "pff_test_libclocale.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_file.h"
#include "../libpff/libpff_io_handle.h"
#include "../pfftools/info_handle.h"

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_PFF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			PFF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PFF_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			PFF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			PFF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PFF_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			PFF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_info_handle_free(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_free(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test free without initialized handle
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_signal_abort(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_info_handle_set_ascii_codepage(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 info_handle->ascii_codepage,
	 LIBCLOCALE_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input and info_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_info_handle_open_close(
     const system_character_t *source )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          source,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "/nonexistent_pff_file.pst" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular open and close if source is provided
	 */
	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close(
		          info_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_file_fprint, info_handle_message_store_fprint,
 * and info_handle_unallocated_blocks_fprint functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_info_handle_fprint(
     const system_character_t *source )
{
	FILE *stream                          = NULL;
	info_handle_t *info_handle            = NULL;
	libcerror_error_t *error              = NULL;
	int result                            = 0;

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
	libpff_internal_file_t *internal_file = NULL;
	uint8_t orig_content_type             = 0;
	uint8_t orig_encryption_type          = 0;
	uint8_t orig_file_type                = 0;
	uint8_t orig_flags                    = 0;
#endif

#if defined( HAVE_PFF_TEST_MEMORY )
	int test_number                       = 0;
#endif

	/* Test error cases with NULL info_handle
	 */
	result = info_handle_file_fprint(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_message_store_fprint(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_unallocated_blocks_fprint(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize info handle with a temporary output stream
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	stream = tmpfile();

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	info_handle->notify_stream = stream;

	/* Test with unopened input file (error paths)
	 */
	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_unallocated_blocks_fprint(
	          info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with an actual PFF input file if provided
	 */
	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
		internal_file        = (libpff_internal_file_t *) info_handle->input_file;
		orig_content_type    = (uint8_t) internal_file->file_header->file_content_type;
		orig_file_type       = internal_file->io_handle->file_type;
		orig_encryption_type = internal_file->io_handle->encryption_type;
		orig_flags           = internal_file->io_handle->flags;

		internal_file->file_header->file_content_type = LIBPFF_FILE_CONTENT_TYPE_PAB;
		internal_file->io_handle->file_type           = LIBPFF_FILE_TYPE_32BIT;
		internal_file->io_handle->encryption_type     = LIBPFF_ENCRYPTION_TYPE_NONE;
		internal_file->io_handle->flags              |= 0x01;

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		internal_file->file_header->file_content_type = LIBPFF_FILE_CONTENT_TYPE_OST;
		internal_file->io_handle->file_type           = LIBPFF_FILE_TYPE_64BIT_4K_PAGE;
		internal_file->io_handle->encryption_type     = LIBPFF_ENCRYPTION_TYPE_HIGH;

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		internal_file->file_header->file_content_type = 0xff;
		internal_file->io_handle->file_type           = 0xff;
		internal_file->io_handle->encryption_type     = 0xff;

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		internal_file->file_header->file_content_type = orig_content_type;
		internal_file->io_handle->file_type           = orig_file_type;
		internal_file->io_handle->encryption_type     = orig_encryption_type;
		internal_file->io_handle->flags               = orig_flags;
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

		result = info_handle_message_store_fprint(
		          info_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( HAVE_PFF_TEST_MEMORY )
		for( test_number = 0;
		     test_number < 20;
		     test_number++ )
		{
			pff_test_malloc_attempts_before_fail = test_number;

			result = info_handle_message_store_fprint(
			          info_handle,
			          &error );

			if( pff_test_malloc_attempts_before_fail != -1 )
			{
				pff_test_malloc_attempts_before_fail = -1;
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			pff_test_malloc_attempts_before_fail = test_number;

			result = info_handle_unallocated_blocks_fprint(
			          info_handle,
			          &error );

			if( pff_test_malloc_attempts_before_fail != -1 )
			{
				pff_test_malloc_attempts_before_fail = -1;
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

		result = info_handle_unallocated_blocks_fprint(
		          info_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Populate root_item so info_handle_close exercises freeing it
		 */
		result = libpff_file_get_root_item(
		          info_handle->input_file,
		          &( info_handle->root_item ),
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_close(
		          info_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Clean up
	 */
	info_handle->notify_stream = stdout;

	file_stream_close(
	 stream );

	stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle->notify_stream = stdout;

		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = pff_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	PFF_TEST_RUN(
	 "info_handle_initialize",
	 pff_test_tools_info_handle_initialize );

	PFF_TEST_RUN(
	 "info_handle_free",
	 pff_test_tools_info_handle_free );

	PFF_TEST_RUN(
	 "info_handle_signal_abort",
	 pff_test_tools_info_handle_signal_abort );

	PFF_TEST_RUN(
	 "info_handle_set_ascii_codepage",
	 pff_test_tools_info_handle_set_ascii_codepage );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	PFF_TEST_RUN_WITH_ARGS(
	 "info_handle_open_close",
	 pff_test_tools_info_handle_open_close,
	 source );

	PFF_TEST_RUN_WITH_ARGS(
	 "info_handle_fprint",
	 pff_test_tools_info_handle_fprint,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

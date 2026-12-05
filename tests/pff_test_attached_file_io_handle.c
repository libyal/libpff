/*
 * Library attached_file_io_handle type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "pff_test_libbfio.h"
#include "pff_test_libcerror.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_attached_file_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_attached_file_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_attached_file_io_handle_initialize(
     void )
{
	libcerror_error_t *error                    = NULL;
	libpff_attached_file_io_handle_t *io_handle = NULL;
	libpff_item_t *attachment                   = (libpff_item_t *) 0x12345678UL;
	int result                                  = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 1;
	int number_of_memset_fail_tests             = 1;
	int test_number                             = 0;
#endif

	/* Test regular cases
	 */
	result = libpff_attached_file_io_handle_initialize(
	          &io_handle,
	          attachment,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_attached_file_io_handle_free(
	          &io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_attached_file_io_handle_initialize(
	          NULL,
	          attachment,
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

	io_handle = (libpff_attached_file_io_handle_t *) 0x12345678UL;

	result = libpff_attached_file_io_handle_initialize(
	          &io_handle,
	          attachment,
	          &error );

	io_handle = NULL;

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_attached_file_io_handle_initialize(
	          &io_handle,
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

#if defined( HAVE_PFF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libpff_attached_file_io_handle_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_attached_file_io_handle_initialize(
		          &io_handle,
		          attachment,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libpff_attached_file_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
		/* Test libpff_attached_file_io_handle_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_attached_file_io_handle_initialize(
		          &io_handle,
		          attachment,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libpff_attached_file_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
	if( io_handle != NULL )
	{
		libpff_attached_file_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_attached_file_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_attached_file_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_attached_file_io_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_attached_file_io_handle_clone function
 * Returns 1 if successful or 0 if not
 */
int pff_test_attached_file_io_handle_clone(
     void )
{
	libcerror_error_t *error                                = NULL;
	libpff_attached_file_io_handle_t *destination_io_handle = NULL;
	libpff_attached_file_io_handle_t *source_io_handle      = NULL;
	libpff_item_t *attachment                               = (libpff_item_t *) 0x12345678UL;
	int result                                              = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests                         = 1;
	int test_number                                         = 0;
#endif

	/* Initialize test
	 */
	result = libpff_attached_file_io_handle_initialize(
	          &source_io_handle,
	          attachment,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "source_io_handle",
	 source_io_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libpff_attached_file_io_handle_clone(
	          &destination_io_handle,
	          source_io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_io_handle",
	 destination_io_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_attached_file_io_handle_free(
	          &destination_io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_io_handle",
	 destination_io_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_attached_file_io_handle_clone(
	          &destination_io_handle,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_io_handle",
	 destination_io_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_attached_file_io_handle_clone(
	          NULL,
	          source_io_handle,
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

	destination_io_handle = (libpff_attached_file_io_handle_t *) 0x12345678UL;

	result = libpff_attached_file_io_handle_clone(
	          &destination_io_handle,
	          source_io_handle,
	          &error );

	destination_io_handle = NULL;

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
		/* Test libpff_attached_file_io_handle_clone with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_attached_file_io_handle_clone(
		          &destination_io_handle,
		          source_io_handle,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( destination_io_handle != NULL )
			{
				libpff_attached_file_io_handle_free(
				 &destination_io_handle,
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
			 "destination_io_handle",
			 destination_io_handle );

			PFF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libpff_attached_file_io_handle_free(
	          &source_io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "source_io_handle",
	 source_io_handle );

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
	if( destination_io_handle != NULL )
	{
		libpff_attached_file_io_handle_free(
		 &destination_io_handle,
		 NULL );
	}
	if( source_io_handle != NULL )
	{
		libpff_attached_file_io_handle_free(
		 &source_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_attached_file_io_handle_open and close functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_attached_file_io_handle_open_close(
     void )
{
	libcerror_error_t *error                    = NULL;
	libpff_attached_file_io_handle_t *io_handle = NULL;
	libpff_item_t *attachment                   = (libpff_item_t *) 0x12345678UL;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libpff_attached_file_io_handle_initialize(
	          &io_handle,
	          attachment,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test exists and is_open before open
	 */
	result = libpff_attached_file_io_handle_exists(
	          io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_attached_file_io_handle_is_open(
	          io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open error cases
	 */
	result = libpff_attached_file_io_handle_open(
	          NULL,
	          LIBBFIO_ACCESS_FLAG_READ,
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

	result = libpff_attached_file_io_handle_open(
	          io_handle,
	          0,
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

	result = libpff_attached_file_io_handle_open(
	          io_handle,
	          LIBBFIO_ACCESS_FLAG_READ | LIBBFIO_ACCESS_FLAG_WRITE,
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

	/* Test close when not open
	 */
	result = libpff_attached_file_io_handle_close(
	          io_handle,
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

	/* Test regular open
	 */
	result = libpff_attached_file_io_handle_open(
	          io_handle,
	          LIBBFIO_ACCESS_FLAG_READ,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_attached_file_io_handle_is_open(
	          io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open when already open
	 */
	result = libpff_attached_file_io_handle_open(
	          io_handle,
	          LIBBFIO_ACCESS_FLAG_READ,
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

	/* Test regular close
	 */
	result = libpff_attached_file_io_handle_close(
	          io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test close, exists, is_open error cases
	 */
	result = libpff_attached_file_io_handle_close(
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

	result = libpff_attached_file_io_handle_exists(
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

	result = libpff_attached_file_io_handle_is_open(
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

	/* Test missing attachment member error cases
	 */
	io_handle->attachment = NULL;

	result = libpff_attached_file_io_handle_exists(
	          io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_attached_file_io_handle_is_open(
	          io_handle,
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

	result = libpff_attached_file_io_handle_open(
	          io_handle,
	          LIBBFIO_ACCESS_FLAG_READ,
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

	result = libpff_attached_file_io_handle_close(
	          io_handle,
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
	result = libpff_attached_file_io_handle_free(
	          &io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( io_handle != NULL )
	{
		libpff_attached_file_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_attached_file_io_handle_read, write, seek_offset and get_size functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_attached_file_io_handle_read_write_seek_get_size(
     void )
{
	uint8_t buffer[ 16 ];

	libcerror_error_t *error                    = NULL;
	libpff_attached_file_io_handle_t *io_handle = NULL;
	libpff_item_t *attachment                   = (libpff_item_t *) 0x12345678UL;
	off64_t offset                              = 0;
	size64_t size                               = 0;
	ssize_t count                               = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	result = libpff_attached_file_io_handle_initialize(
	          &io_handle,
	          attachment,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read error cases
	 */
	count = libpff_attached_file_io_handle_read(
	         NULL,
	         buffer,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Not open
	 */
	count = libpff_attached_file_io_handle_read(
	         io_handle,
	         buffer,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test write error cases
	 */
	count = libpff_attached_file_io_handle_write(
	         NULL,
	         buffer,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Not open
	 */
	count = libpff_attached_file_io_handle_write(
	         io_handle,
	         buffer,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test seek_offset error cases
	 */
	offset = libpff_attached_file_io_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libpff_attached_file_io_handle_seek_offset(
	          io_handle,
	          0,
	          SEEK_SET,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test get_size error cases
	 */
	result = libpff_attached_file_io_handle_get_size(
	          NULL,
	          &size,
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

	/* Open handle for read and test no-write-access, write-access, missing-read-access
	 */
	result = libpff_attached_file_io_handle_open(
	          io_handle,
	          LIBBFIO_ACCESS_FLAG_READ,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	count = libpff_attached_file_io_handle_write(
	         io_handle,
	         buffer,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle->access_flags = LIBBFIO_ACCESS_FLAG_WRITE;

	count = libpff_attached_file_io_handle_read(
	         io_handle,
	         buffer,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libpff_attached_file_io_handle_write(
	         io_handle,
	         NULL,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libpff_attached_file_io_handle_write(
	         io_handle,
	         buffer,
	         (size_t) SSIZE_MAX + 1,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libpff_attached_file_io_handle_write(
	         io_handle,
	         buffer,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test missing attachment member
	 */
	io_handle->attachment = NULL;

	count = libpff_attached_file_io_handle_read(
	         io_handle,
	         buffer,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libpff_attached_file_io_handle_write(
	         io_handle,
	         buffer,
	         16,
	         &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libpff_attached_file_io_handle_seek_offset(
	          io_handle,
	          0,
	          SEEK_SET,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_attached_file_io_handle_get_size(
	          io_handle,
	          &size,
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
	result = libpff_attached_file_io_handle_free(
	          &io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( io_handle != NULL )
	{
		libpff_attached_file_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc PFF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] PFF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc PFF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] PFF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	PFF_TEST_UNREFERENCED_PARAMETER( argc )
	PFF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "libpff_attached_file_io_handle_initialize",
	 pff_test_attached_file_io_handle_initialize );

	PFF_TEST_RUN(
	 "libpff_attached_file_io_handle_free",
	 pff_test_attached_file_io_handle_free );

	PFF_TEST_RUN(
	 "libpff_attached_file_io_handle_clone",
	 pff_test_attached_file_io_handle_clone );

	PFF_TEST_RUN(
	 "libpff_attached_file_io_handle_open_close",
	 pff_test_attached_file_io_handle_open_close );

	PFF_TEST_RUN(
	 "libpff_attached_file_io_handle_read_write_seek_get_size",
	 pff_test_attached_file_io_handle_read_write_seek_get_size );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

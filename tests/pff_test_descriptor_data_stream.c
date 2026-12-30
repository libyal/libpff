/*
 * Library descriptor_data_stream type test program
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
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include <stdio.h>

#include "pff_test_libbfio.h"
#include "pff_test_libcerror.h"
#include "pff_test_libfcache.h"
#include "pff_test_libfdata.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_data_block.h"
#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_descriptor_data_stream.h"
#include "../libpff/libpff_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_descriptor_data_stream_data_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_descriptor_data_stream_data_handle_initialize(
     void )
{
	libcerror_error_t *error                                 = NULL;
	libpff_descriptor_data_stream_data_handle_t *data_handle = NULL;
	int result                                               = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests                          = 1;
	int number_of_memset_fail_tests                          = 1;
	int test_number                                          = 0;
#endif

	/* Test regular cases
	 */
	result = libpff_descriptor_data_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_descriptor_data_stream_data_handle_free(
	          &data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_descriptor_data_stream_data_handle_initialize(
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

	data_handle = (libpff_descriptor_data_stream_data_handle_t *) 0x12345678UL;

	result = libpff_descriptor_data_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	data_handle = NULL;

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
		/* Test libpff_descriptor_data_stream_data_handle_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_descriptor_data_stream_data_handle_initialize(
		          &data_handle,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libpff_descriptor_data_stream_data_handle_free(
				 &data_handle,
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
			 "data_handle",
			 data_handle );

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
		/* Test libpff_descriptor_data_stream_data_handle_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_descriptor_data_stream_data_handle_initialize(
		          &data_handle,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libpff_descriptor_data_stream_data_handle_free(
				 &data_handle,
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
			 "data_handle",
			 data_handle );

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
	if( data_handle != NULL )
	{
		libpff_descriptor_data_stream_data_handle_free(
		 &data_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_descriptor_data_stream_data_handle_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_descriptor_data_stream_data_handle_free(
     void )
{
	libcerror_error_t *error                                 = NULL;
	libpff_descriptor_data_stream_data_handle_t *data_handle = NULL;
	int result                                               = 0;

	/* Test regular cases
	 */
	data_handle = NULL;

	result = libpff_descriptor_data_stream_data_handle_free(
	          &data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_descriptor_data_stream_data_handle_free(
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

/* Tests the libpff_descriptor_data_stream_data_handle_clone function
 * Returns 1 if successful or 0 if not
 */
int pff_test_descriptor_data_stream_data_handle_clone(
     void )
{
	libcerror_error_t *error                                             = NULL;
	libpff_descriptor_data_stream_data_handle_t *destination_data_handle = NULL;
	libpff_descriptor_data_stream_data_handle_t *source_data_handle      = NULL;
	int result                                                           = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests                                      = 1;
	int test_number                                                      = 0;
#endif

	/* Initialize test
	 */
	result = libpff_descriptor_data_stream_data_handle_initialize(
	          &source_data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "source_data_handle",
	 source_data_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	source_data_handle->current_offset = 512;

	/* Test regular cases
	 */
	result = libpff_descriptor_data_stream_data_handle_clone(
	          &destination_data_handle,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_data_handle",
	 destination_data_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_descriptor_data_stream_data_handle_clone(
	          &destination_data_handle,
	          source_data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_data_handle",
	 destination_data_handle );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "current_offset",
	 (int64_t) destination_data_handle->current_offset,
	 (int64_t) 512 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_descriptor_data_stream_data_handle_free(
	          &destination_data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_data_handle",
	 destination_data_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_descriptor_data_stream_data_handle_clone(
	          NULL,
	          source_data_handle,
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

	destination_data_handle = (libpff_descriptor_data_stream_data_handle_t *) 0x12345678UL;

	result = libpff_descriptor_data_stream_data_handle_clone(
	          &destination_data_handle,
	          source_data_handle,
	          &error );

	destination_data_handle = NULL;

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
		/* Test libpff_descriptor_data_stream_data_handle_clone with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_descriptor_data_stream_data_handle_clone(
		          &destination_data_handle,
		          source_data_handle,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( destination_data_handle != NULL )
			{
				libpff_descriptor_data_stream_data_handle_free(
				 &destination_data_handle,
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
			 "destination_data_handle",
			 destination_data_handle );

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
	result = libpff_descriptor_data_stream_data_handle_free(
	          &source_data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "source_data_handle",
	 source_data_handle );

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
	if( destination_data_handle != NULL )
	{
		libpff_descriptor_data_stream_data_handle_free(
		 &destination_data_handle,
		 NULL );
	}
	if( source_data_handle != NULL )
	{
		libpff_descriptor_data_stream_data_handle_free(
		 &source_data_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_descriptor_data_stream_data_handle_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int pff_test_descriptor_data_stream_data_handle_seek_segment_offset(
     void )
{
	libcerror_error_t *error                                 = NULL;
	libpff_descriptor_data_stream_data_handle_t *data_handle = NULL;
	off64_t offset                                           = 0;
	int result                                               = 0;

	/* Initialize test
	 */
	result = libpff_descriptor_data_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	offset = libpff_descriptor_data_stream_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          512,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "current_offset",
	 (int64_t) data_handle->current_offset,
	 (int64_t) 512 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libpff_descriptor_data_stream_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "current_offset",
	 data_handle->current_offset,
	 (int64_t) 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libpff_descriptor_data_stream_data_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          512,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libpff_descriptor_data_stream_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          -1,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libpff_descriptor_data_stream_data_handle_free(
	          &data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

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
	if( data_handle != NULL )
	{
		libpff_descriptor_data_stream_data_handle_free(
		 &data_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_descriptor_data_stream_data_handle_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int pff_test_descriptor_data_stream_data_handle_read_segment_data(
     void )
{
	uint8_t segment_data[ 16 ];

	libbfio_handle_t *file_io_handle                         = NULL;
	libcerror_error_t *error                                 = NULL;
	libfcache_cache_t *descriptor_data_cache                 = NULL;
	libfdata_list_t *descriptor_data_list                    = NULL;
	libpff_data_block_t *data_block                          = NULL;
	libpff_descriptor_data_stream_data_handle_t *data_handle = NULL;
	libpff_io_handle_t *io_handle                            = NULL;
	ssize_t read_count                                       = 0;
	int data_block_data_index                                = 0;
	int element_index                                        = 0;
	int result                                               = 0;

	/* Initialize test
	 */
	result = libpff_io_handle_initialize(
	          &io_handle,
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

	result = libpff_data_block_initialize(
	          &data_block,
	          io_handle,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "data_block",
	 data_block );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The library frees the data buffer when the data block is freed
	 */
	data_block->data = (uint8_t *) memory_allocate(
	                                16 );

	if( data_block->data == NULL )
	{
		goto on_error;
	}
	for( data_block_data_index = 0;
	     data_block_data_index < 16;
	     data_block_data_index++ )
	{
		data_block->data[ data_block_data_index ] = (uint8_t) data_block_data_index + 1;
	}
	data_block->size                       = 16;
	data_block->uncompressed_data_size     = 16;

	result = libfdata_list_initialize(
	          &descriptor_data_list,
	          (intptr_t *) data_block,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libpff_data_block_free,
	          (int (*)(intptr_t **, intptr_t *, libcerror_error_t **)) &libpff_data_block_clone,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libpff_data_block_read_element_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_data_list",
	 descriptor_data_list );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The data_block is now managed by the list
	 */
	data_block = NULL;

	result = libfdata_list_append_element_with_mapped_size(
	          descriptor_data_list,
	          &element_index,
	          0,
	          0,
	          16,
	          0,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &descriptor_data_cache,
	          1,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_data_cache",
	 descriptor_data_cache );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_descriptor_data_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_handle->descriptor_data_list  = descriptor_data_list;
	data_handle->descriptor_data_cache = (libfcache_cache_t *) descriptor_data_cache;
	data_handle->flags              = LIBPFF_DESCRIPTOR_DATA_STREAM_DATA_HANDLE_FLAG_MANAGED;

	/* The descriptor_data_list is now managed by the data handle
	 */
	descriptor_data_list = NULL;

	/* Test error cases
	 */
	result = libpff_descriptor_data_stream_data_handle_read_segment_data(
	          NULL,
	          (intptr_t *) file_io_handle,
	          0,
	          0,
	          &( segment_data[ 0 ] ),
	          4,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 (ssize_t) result,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = libpff_descriptor_data_stream_data_handle_read_segment_data(
	          data_handle,
	          (intptr_t *) file_io_handle,
	          0,
	          0,
	          NULL,
	          4,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 (ssize_t) result,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = libpff_descriptor_data_stream_data_handle_read_segment_data(
	          data_handle,
	          (intptr_t *) file_io_handle,
	          0,
	          0,
	          &( segment_data[ 0 ] ),
	          1 + (size_t) SSIZE_MAX,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 (ssize_t) result,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = libpff_descriptor_data_stream_data_handle_seek_segment_offset(
	          data_handle,
	          (intptr_t *) file_io_handle,
	          0,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "result",
	 (int64_t) result,
	 (int64_t) 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libpff_descriptor_data_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              &( segment_data[ 0 ] ),
	              4,
	              0,
	              0,
	              &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "segment_data[ 0 ]",
	 segment_data[ 0 ],
	 0x01 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "segment_data[ 3 ]",
	 segment_data[ 3 ],
	 0x04 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reading does not update the current offset,
	 * update it before reading the next segment of data
	 */
	result = libpff_descriptor_data_stream_data_handle_seek_segment_offset(
	          data_handle,
	          (intptr_t *) file_io_handle,
	          0,
	          0,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "result",
	 (int64_t) result,
	 (int64_t) 4 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libpff_descriptor_data_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              &( segment_data[ 0 ] ),
	              12,
	              0,
	              0,
	              &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 12 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "segment_data[ 0 ]",
	 segment_data[ 0 ],
	 0x05 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "segment_data[ 11 ]",
	 segment_data[ 11 ],
	 0x10 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reading past the end of the data block data should be truncated
	 */
	result = libpff_descriptor_data_stream_data_handle_seek_segment_offset(
	          data_handle,
	          (intptr_t *) file_io_handle,
	          0,
	          0,
	          12,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "result",
	 (int64_t) result,
	 (int64_t) 12 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libpff_descriptor_data_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              &( segment_data[ 0 ] ),
	              16,
	              0,
	              0,
	              &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "segment_data[ 0 ]",
	 segment_data[ 0 ],
	 0x0d );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "segment_data[ 3 ]",
	 segment_data[ 3 ],
	 0x10 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	/* Freeing the data handle frees the descriptor_data_list and
	 * descriptor_data_cache
	 */
	descriptor_data_cache = NULL;

	result = libpff_descriptor_data_stream_data_handle_free(
	          &data_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_io_handle_free(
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
	if( data_handle != NULL )
	{
		libpff_descriptor_data_stream_data_handle_free(
		 &data_handle,
		 NULL );

		descriptor_data_list = NULL;
		descriptor_data_cache = NULL;
	}
	if( descriptor_data_list != NULL )
	{
		libfdata_list_free(
		 &descriptor_data_list,
		 NULL );
	}
	if( descriptor_data_cache != NULL )
	{
		libfcache_cache_free(
		 &descriptor_data_cache,
		 NULL );
	}
	if( data_block != NULL )
	{
		libpff_data_block_free(
		 &data_block,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libpff_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_descriptor_data_stream_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_descriptor_data_stream_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	libfcache_cache_t *descriptor_data_cache   = NULL;
	libfdata_list_t *descriptor_data_list      = NULL;
	libfdata_stream_t *descriptor_data_stream  = NULL;
	int element_index                          = 0;
	int result                                 = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 8;
	int test_number                            = 0;
#endif

	/* Initialize test
	 */
	result = libfdata_list_initialize(
	          &descriptor_data_list,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_data_list",
	 descriptor_data_list );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_append_element_with_mapped_size(
	          descriptor_data_list,
	          &element_index,
	          0,
	          0,
	          16,
	          0,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &descriptor_data_cache,
	          1,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_data_cache",
	 descriptor_data_cache );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_descriptor_data_stream_initialize(
	          NULL,
	          descriptor_data_list,
	          descriptor_data_cache,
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

	result = libpff_descriptor_data_stream_initialize(
	          &descriptor_data_stream,
	          NULL,
	          descriptor_data_cache,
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

	result = libpff_descriptor_data_stream_initialize(
	          &descriptor_data_stream,
	          descriptor_data_list,
	          NULL,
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

	/* Test regular case
	 */
	result = libpff_descriptor_data_stream_initialize(
	          &descriptor_data_stream,
	          descriptor_data_list,
	          descriptor_data_cache,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "descriptor_data_stream",
	 descriptor_data_stream );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &descriptor_data_stream,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "descriptor_data_stream",
	 descriptor_data_stream );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_descriptor_data_stream_initialize(
		          &descriptor_data_stream,
		          descriptor_data_list,
		          descriptor_data_cache,
		          0,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( descriptor_data_stream != NULL )
			{
				libfdata_stream_free(
				 &descriptor_data_stream,
				 NULL );
			}
			break;
		}
		else
		{
			PFF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PFF_TEST_ASSERT_IS_NULL(
			 "descriptor_data_stream",
			 descriptor_data_stream );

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
	result = libfcache_cache_free(
	          &descriptor_data_cache,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "descriptor_data_cache",
	 descriptor_data_cache );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_free(
	          &descriptor_data_list,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "descriptor_data_list",
	 descriptor_data_list );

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
	if( descriptor_data_stream != NULL )
	{
		libfdata_stream_free(
		 &descriptor_data_stream,
		 NULL );
	}
	if( descriptor_data_list != NULL )
	{
		libfdata_list_free(
		 &descriptor_data_list,
		 NULL );
	}
	if( descriptor_data_cache != NULL )
	{
		libfcache_cache_free(
		 &descriptor_data_cache,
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
	 "libpff_descriptor_data_stream_data_handle_initialize",
	 pff_test_descriptor_data_stream_data_handle_initialize );

	PFF_TEST_RUN(
	 "libpff_descriptor_data_stream_data_handle_free",
	 pff_test_descriptor_data_stream_data_handle_free );

	PFF_TEST_RUN(
	 "libpff_descriptor_data_stream_data_handle_clone",
	 pff_test_descriptor_data_stream_data_handle_clone );

	PFF_TEST_RUN(
	 "libpff_descriptor_data_stream_data_handle_seek_segment_offset",
	 pff_test_descriptor_data_stream_data_handle_seek_segment_offset );

	PFF_TEST_RUN(
	 "libpff_descriptor_data_stream_data_handle_read_segment_data",
	 pff_test_descriptor_data_stream_data_handle_read_segment_data );

	PFF_TEST_RUN(
	 "libpff_descriptor_data_stream_initialize",
	 pff_test_descriptor_data_stream_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

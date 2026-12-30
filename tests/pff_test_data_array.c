/*
 * Library data_array type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "pff_test_libbfio.h"
#include "pff_test_libcdata.h"
#include "pff_test_libcerror.h"
#include "pff_test_libcnotify.h"
#include "pff_test_libfcache.h"
#include "pff_test_libfdata.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_checksum.h"
#include "../libpff/libpff_data_array.h"
#include "../libpff/libpff_data_array_entry.h"
#include "../libpff/libpff_data_block.h"
#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_encryption.h"
#include "../libpff/libpff_index_value.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_offsets_index.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_data_array_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_data_array_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libpff_data_array_t *data_array = NULL;
	libpff_io_handle_t *io_handle   = NULL;
	int result                      = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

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

	/* Test regular cases
	 */
	result = libpff_data_array_initialize(
	          &data_array,
	          io_handle,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "data_array",
	 data_array );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_data_array_free(
	          &data_array,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "data_array",
	 data_array );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_data_array_initialize(
	          NULL,
	          io_handle,
	          0,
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

	data_array = (libpff_data_array_t *) 0x12345678UL;

	result = libpff_data_array_initialize(
	          &data_array,
	          io_handle,
	          0,
	          0,
	          &error );

	data_array = NULL;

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
		/* Test libpff_data_array_initialize with malloc failing
		 * Test libpff_data_array_initialize with malloc failing in libcdata_array_initialize
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_data_array_initialize(
		          &data_array,
		          io_handle,
		          0,
		          0,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( data_array != NULL )
			{
				libpff_data_array_free(
				 &data_array,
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
			 "data_array",
			 data_array );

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
		/* Test libpff_data_array_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_data_array_initialize(
		          &data_array,
		          io_handle,
		          0,
		          0,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( data_array != NULL )
			{
				libpff_data_array_free(
				 &data_array,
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
			 "data_array",
			 data_array );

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
	if( data_array != NULL )
	{
		libpff_data_array_free(
		 &data_array,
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

/* Tests the libpff_data_array_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_data_array_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_data_array_free(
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

/* Tests the libpff_data_array_clone function
 * Returns 1 if successful or 0 if not
 */
int pff_test_data_array_clone(
     void )
{
	libcerror_error_t *error                    = NULL;
	libpff_data_array_t *destination_data_array = NULL;
	libpff_data_array_t *source_data_array      = NULL;
	libpff_io_handle_t *io_handle               = NULL;
	int result                                  = 0;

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

	result = libpff_data_array_initialize(
	          &source_data_array,
	          io_handle,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "source_data_array",
	 source_data_array );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libpff_data_array_clone(
	          &destination_data_array,
	          source_data_array,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_data_array",
	 destination_data_array );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_data_array_free(
	          &destination_data_array,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_data_array",
	 destination_data_array );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_data_array_clone(
	          &destination_data_array,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_data_array",
	 destination_data_array );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_data_array_clone(
	          NULL,
	          source_data_array,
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
	result = libpff_data_array_free(
	          &source_data_array,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "source_data_array",
	 source_data_array );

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
	if( destination_data_array != NULL )
	{
		libpff_data_array_free(
		 &destination_data_array,
		 NULL );
	}
	if( source_data_array != NULL )
	{
		libpff_data_array_free(
		 &source_data_array,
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

/* Helper to write a valid 32-bit or 64-bit data block at offset
 * Returns 1 if successful or 0 if not
 */
int pff_test_data_array_write_block(
     uint8_t *buffer,
     size_t offset,
     const uint8_t *payload,
     uint16_t payload_size,
     uint64_t back_pointer,
     uint8_t file_type )
{
	libcerror_error_t *error = NULL;
	size_t aligned_size      = 0;
	size_t footer_offset     = 0;
	size_t footer_size       = 0;
	uint32_t checksum        = 0;
	uint32_t sig_val         = 0;
	uint16_t signature       = 0;
	int result               = 0;

	footer_size  = ( file_type == LIBPFF_FILE_TYPE_32BIT ) ? 12 : 16;
	aligned_size = ( ( (size_t) payload_size + footer_size + 63 ) / 64 ) * 64;

	if( memory_set( &( buffer[ offset ] ), 0, aligned_size ) == NULL )
	{
		return( 0 );
	}
	if( ( payload != NULL )
	 && ( payload_size > 0 ) )
	{
		if( memory_copy( &( buffer[ offset ] ), payload, payload_size ) == NULL )
		{
			return( 0 );
		}
	}
	result = libpff_checksum_calculate_weak_crc32( &checksum, &( buffer[ offset ] ), payload_size, 0, &error );
	if( result != 1 )
	{
		libcerror_error_free( &error );
		return( 0 );
	}
	sig_val       = (uint32_t) ( ( (uint32_t) offset ) ^ ( (uint32_t) back_pointer ) );
	signature     = (uint16_t) ( ( sig_val >> 16 ) ^ ( sig_val & 0xffffUL ) );
	footer_offset = offset + aligned_size - footer_size;

	byte_stream_copy_from_uint16_little_endian( &( buffer[ footer_offset ] ), payload_size );
	byte_stream_copy_from_uint16_little_endian( &( buffer[ footer_offset + 2 ] ), signature );

	if( file_type == LIBPFF_FILE_TYPE_32BIT )
	{
		byte_stream_copy_from_uint32_little_endian( &( buffer[ footer_offset + 4 ] ), (uint32_t) back_pointer );
		byte_stream_copy_from_uint32_little_endian( &( buffer[ footer_offset + 8 ] ), checksum );
	}
	else
	{
		byte_stream_copy_from_uint32_little_endian( &( buffer[ footer_offset + 4 ] ), checksum );
		byte_stream_copy_from_uint64_little_endian( &( buffer[ footer_offset + 8 ] ), back_pointer );
	}
	return( 1 );
}

/* Tests read_entries (32-bit, 64-bit level 1 & 2), read_element_data, decrypt_entry_data, and clone
 * Returns 1 if successful or 0 if not
 */
int pff_test_data_array_entries_and_decrypt(
     void )
{
	uint8_t img[ 2048 ];
	uint8_t blk1_payload[ 32 ];
	uint8_t blk2_payload[ 32 ];
	uint8_t xblock64[ 24 ];
	uint8_t xxblock64[ 16 ];
	uint8_t xblock32[ 12 ];
	uint8_t bad_arr[ 8 ]  = { 0x99, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t lvl0_arr[ 8 ] = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t enc_buf[ 16 ];

	FILE *notify_stream                     = NULL;
	libbfio_handle_t *bfio                  = NULL;
	libcerror_error_t *error                = NULL;
	libfcache_cache_t *cache                = NULL;
	libfdata_list_t *data_list              = NULL;
	libpff_data_array_t *cloned_array       = NULL;
	libpff_data_array_t *data_array         = NULL;
	libpff_data_array_t *data_array32       = NULL;
	libpff_data_block_t *elem_block         = NULL;
	libpff_index_value_t *idx_val           = NULL;
	libpff_io_handle_t *io_handle           = NULL;
	libpff_offsets_index_t *offsets_index   = NULL;
	uint32_t total_size                     = 0;
	int result                              = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	libpff_data_array_t *oom_array          = NULL;
	libfdata_list_t *oom_list               = NULL;
	int test_number                         = 0;
#endif

	notify_stream = tmpfile();
	if( notify_stream != NULL )
	{
		libcnotify_stream_set( notify_stream, NULL );
		libcnotify_verbose_set( 1 );
	}
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( img, 0, sizeof( img ) ) );
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( blk1_payload, 0x41, sizeof( blk1_payload ) ) );
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( blk2_payload, 0x42, sizeof( blk2_payload ) ) );

	/* Block 1 (id=0x104) at 0x0000, Block 2 (id=0x108) at 0x0040, XBLOCK (id=0x10c) at 0x0080
	 * 32-bit Block 1 (id=0x204) at 0x0100
	 */
	result = pff_test_data_array_write_block( img, 0x0000, blk1_payload, 32, 0x104, LIBPFF_FILE_TYPE_64BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = pff_test_data_array_write_block( img, 0x0040, blk2_payload, 32, 0x108, LIBPFF_FILE_TYPE_64BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( xblock64, 0, sizeof( xblock64 ) ) );
	xblock64[ 0 ] = 0x01;
	xblock64[ 1 ] = 0x01;
	byte_stream_copy_from_uint16_little_endian( &( xblock64[ 2 ] ), 2 );
	byte_stream_copy_from_uint32_little_endian( &( xblock64[ 4 ] ), 64 );
	byte_stream_copy_from_uint64_little_endian( &( xblock64[ 8 ] ), (uint64_t) 0x104 );
	byte_stream_copy_from_uint64_little_endian( &( xblock64[ 16 ] ), (uint64_t) 0x108 );

	result = pff_test_data_array_write_block( img, 0x0080, xblock64, 24, 0x10c, LIBPFF_FILE_TYPE_64BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( xxblock64, 0, sizeof( xxblock64 ) ) );
	xxblock64[ 0 ] = 0x01;
	xxblock64[ 1 ] = 0x02;
	byte_stream_copy_from_uint16_little_endian( &( xxblock64[ 2 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( xxblock64[ 4 ] ), 64 );
	byte_stream_copy_from_uint64_little_endian( &( xxblock64[ 8 ] ), (uint64_t) 0x10c );

	result = pff_test_data_array_write_block( img, 0x0100, blk1_payload, 32, 0x204, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( xblock32, 0, sizeof( xblock32 ) ) );
	xblock32[ 0 ] = 0x01;
	xblock32[ 1 ] = 0x01;
	byte_stream_copy_from_uint16_little_endian( &( xblock32[ 2 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( xblock32[ 4 ] ), 32 );
	byte_stream_copy_from_uint32_little_endian( &( xblock32[ 8 ] ), 0x204 );

	result = libpff_io_handle_initialize( &io_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	io_handle->file_type       = LIBPFF_FILE_TYPE_64BIT;
	io_handle->file_size       = sizeof( img );
	io_handle->encryption_type = LIBPFF_ENCRYPTION_TYPE_NONE;

	result = libbfio_memory_range_initialize( &bfio, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libbfio_memory_range_set( bfio, img, sizeof( img ), &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libbfio_handle_open( bfio, LIBBFIO_OPEN_READ, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_offsets_index_initialize( &offsets_index, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Insert recovered offset index values (recovered=1 uses recovered_index_values_tree!)
	 */
	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier = 0x104; idx_val->file_offset = 0x0000; idx_val->data_size = 32;
	result = libpff_offsets_index_insert_recovered_index_value( offsets_index, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier = 0x108; idx_val->file_offset = 0x0040; idx_val->data_size = 32;
	result = libpff_offsets_index_insert_recovered_index_value( offsets_index, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier = 0x10c; idx_val->file_offset = 0x0080; idx_val->data_size = 24;
	result = libpff_offsets_index_insert_recovered_index_value( offsets_index, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier = 0x204; idx_val->file_offset = 0x0100; idx_val->data_size = 32;
	result = libpff_offsets_index_insert_recovered_index_value( offsets_index, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	/* Initialize data array & list, read level-2 XXBLOCK -> XBLOCK -> 2 entries
	 */
	result = libpff_data_array_initialize( &data_array, io_handle, LIBPFF_DESCRIPTOR_IDENTIFIER_MESSAGE_STORE, 0x10c, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfdata_list_initialize(
	          &data_list,
	          (intptr_t *) data_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libpff_data_array_free,
	          (int (*)(intptr_t **, intptr_t *, libcerror_error_t **)) &libpff_data_array_clone,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libpff_data_array_read_element_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_data_array_read_entries( data_array, io_handle, bfio, offsets_index, data_list, 1, xxblock64, sizeof( xxblock64 ), &total_size, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_UINT32( "total_size", total_size, 64 );

	/* Test clone with populated entries
	 */
	result = libpff_data_array_clone( &cloned_array, data_array, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_data_array_free( &cloned_array, &error );

	/* Test read_element_data through libfdata_list + libfcache
	 */
	result = libfcache_cache_initialize( &cache, 4, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libfdata_list_get_element_value_by_index( data_list, (intptr_t *) bfio, (libfdata_cache_t *) cache, 0, (intptr_t **) &elem_block, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test libpff_data_array_read_entries error cases
	 */
	result = libpff_data_array_read_entries( NULL, io_handle, bfio, offsets_index, data_list, 1, xblock64, sizeof( xblock64 ), &total_size, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_read_entries( data_array, NULL, bfio, offsets_index, data_list, 1, xblock64, sizeof( xblock64 ), &total_size, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_read_entries( data_array, io_handle, bfio, offsets_index, data_list, 1, NULL, sizeof( xblock64 ), &total_size, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_read_entries( data_array, io_handle, bfio, offsets_index, data_list, 1, xblock64, 4, &total_size, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_read_entries( data_array, io_handle, bfio, offsets_index, data_list, 1, xblock64, sizeof( xblock64 ), NULL, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_read_entries( data_array, io_handle, bfio, offsets_index, data_list, 1, xblock64, sizeof( xblock64 ), &total_size, -1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_read_entries( data_array, io_handle, bfio, offsets_index, data_list, 1, bad_arr, sizeof( bad_arr ), &total_size, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_read_entries( data_array, io_handle, bfio, offsets_index, data_list, 1, lvl0_arr, sizeof( lvl0_arr ), &total_size, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test libpff_data_array_decrypt_entry_data across forced-decryption, last-entry, non-table, HIGH, COMPRESSIBLE, errors
	 */
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( enc_buf, 0, sizeof( enc_buf ) ) );
	/* Compressible encryption is its own inverse on 0xec, 0xbc via libpff_encryption_decrypt? Wait:
	 * Compressible table is permutation P; pass bytes that decrypt to 0xec, 0xbc!
	 * 0xff -> 0xec and 0x93 -> 0xbc in PST compressible table (from pff_test_data_block_data_32bit bytes 2..3!)
	 */
	enc_buf[ 2 ] = 0xff;
	enc_buf[ 3 ] = 0x93;

	result = libpff_data_array_decrypt_entry_data( data_array, 0, LIBPFF_ENCRYPTION_TYPE_NONE, enc_buf, sizeof( enc_buf ), 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_UINT8( "force_decryption", io_handle->force_decryption, 1 );

	/* Last entry (index 1) with table_index_offset > data_size -> triggers last-entry forced decrypt
	 */
	enc_buf[ 0 ] = 0xff;
	enc_buf[ 1 ] = 0x7f;
	result = libpff_data_array_decrypt_entry_data( data_array, 1, LIBPFF_ENCRYPTION_TYPE_NONE, enc_buf, sizeof( enc_buf ), 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Non-table descriptor with force_decryption == 1
	 */
	data_array->descriptor_identifier = 0x200025;
	result = libpff_data_array_decrypt_entry_data( data_array, 1, LIBPFF_ENCRYPTION_TYPE_NONE, enc_buf, sizeof( enc_buf ), 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* COMPRESSIBLE, HIGH, invalid encryption type, NULL/OOB errors
	 */
	result = libpff_data_array_decrypt_entry_data( data_array, 0, LIBPFF_ENCRYPTION_TYPE_COMPRESSIBLE, enc_buf, sizeof( enc_buf ), 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_data_array_decrypt_entry_data( data_array, 0, LIBPFF_ENCRYPTION_TYPE_HIGH, enc_buf, sizeof( enc_buf ), 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_data_array_decrypt_entry_data( data_array, 0, 0xff, enc_buf, sizeof( enc_buf ), 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_decrypt_entry_data( NULL, 0, LIBPFF_ENCRYPTION_TYPE_NONE, enc_buf, sizeof( enc_buf ), 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_decrypt_entry_data( data_array, 0, LIBPFF_ENCRYPTION_TYPE_NONE, NULL, sizeof( enc_buf ), 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_decrypt_entry_data( data_array, 0, LIBPFF_ENCRYPTION_TYPE_NONE, enc_buf, (size_t) SSIZE_MAX + 1, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_decrypt_entry_data( data_array, 99, LIBPFF_ENCRYPTION_TYPE_NONE, enc_buf, sizeof( enc_buf ), 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test read_element_data error cases
	 */
	result = libpff_data_array_read_element_data( NULL, bfio, NULL, cache, 0, 0, 32, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_data_array_read_element_data( data_array, bfio, NULL, cache, 0, 0, (size64_t) UINT32_MAX + 1, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test 32-bit data array read_entries
	 */
	io_handle->file_type = LIBPFF_FILE_TYPE_32BIT;
	result = libpff_data_array_initialize( &data_array32, io_handle, LIBPFF_DESCRIPTOR_IDENTIFIER_MESSAGE_STORE, 0x208, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_data_array_read_entries( data_array32, io_handle, bfio, offsets_index, data_list, 1, xblock32, sizeof( xblock32 ), &total_size, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Clean up
	 */
	if( notify_stream != NULL )
	{
		libcnotify_verbose_set( 0 );
		libcnotify_stream_set( stderr, NULL );
		fclose( notify_stream );
		notify_stream = NULL;
	}
#if defined( HAVE_PFF_TEST_MEMORY )
	io_handle->file_type = LIBPFF_FILE_TYPE_64BIT;
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		result = libpff_data_array_initialize( &oom_array, io_handle, LIBPFF_DESCRIPTOR_IDENTIFIER_MESSAGE_STORE, 0x10c, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
		result = libfdata_list_initialize(
		          &oom_list,
		          (intptr_t *) oom_array,
		          (int (*)(intptr_t **, libcerror_error_t **)) &libpff_data_array_free,
		          (int (*)(intptr_t **, intptr_t *, libcerror_error_t **)) &libpff_data_array_clone,
		          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libpff_data_array_read_element_data,
		          NULL,
		          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
		          &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_data_array_read_entries( oom_array, io_handle, bfio, offsets_index, oom_list, 1, xxblock64, sizeof( xxblock64 ), &total_size, 0, &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libfdata_list_free( &oom_list, NULL );
			libpff_data_array_free( &oom_array, NULL );
			break;
		}
		else
		{
			PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
			libcerror_error_free( &error );
			libfdata_list_free( &oom_list, NULL );
			libpff_data_array_free( &oom_array, NULL );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	libfcache_cache_free( &cache, NULL );
	libfdata_list_free( &data_list, NULL );
	libpff_data_array_free( &data_array32, NULL );
	libpff_data_array_free( &data_array, NULL );
	libpff_offsets_index_free( &offsets_index, NULL );
	libbfio_handle_close( bfio, NULL );
	libbfio_handle_free( &bfio, NULL );
	libpff_io_handle_free( &io_handle, NULL );

	return( 1 );

on_error:
#if defined( HAVE_PFF_TEST_MEMORY )
	pff_test_malloc_attempts_before_fail = -1;
#endif
	if( notify_stream != NULL )
	{
		libcnotify_verbose_set( 0 );
		libcnotify_stream_set( stderr, NULL );
		fclose( notify_stream );
	}
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( idx_val != NULL )
	{
		libpff_index_value_free( &idx_val, NULL );
	}
	if( cache != NULL )
	{
		libfcache_cache_free( &cache, NULL );
	}
	if( data_list != NULL )
	{
		libfdata_list_free( &data_list, NULL );
	}
	if( cloned_array != NULL )
	{
		libpff_data_array_free( &cloned_array, NULL );
	}
	if( data_array32 != NULL )
	{
		libpff_data_array_free( &data_array32, NULL );
	}
	if( data_array != NULL )
	{
		libpff_data_array_free( &data_array, NULL );
	}
	if( offsets_index != NULL )
	{
		libpff_offsets_index_free( &offsets_index, NULL );
	}
	if( bfio != NULL )
	{
		libbfio_handle_close( bfio, NULL );
		libbfio_handle_free( &bfio, NULL );
	}
	if( io_handle != NULL )
	{
		libpff_io_handle_free( &io_handle, NULL );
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
	 "libpff_data_array_initialize",
	 pff_test_data_array_initialize );

	PFF_TEST_RUN(
	 "libpff_data_array_free",
	 pff_test_data_array_free );

	PFF_TEST_RUN(
	 "libpff_data_array_clone",
	 pff_test_data_array_clone );

	PFF_TEST_RUN(
	 "libpff_data_array_entries_and_decrypt",
	 pff_test_data_array_entries_and_decrypt );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}


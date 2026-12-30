/*
 * Library local_descriptors type test program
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
#include "pff_test_libcerror.h"
#include "pff_test_libcnotify.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_checksum.h"
#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_index_value.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_local_descriptors.h"
#include "../libpff/libpff_offsets_index.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_local_descriptors_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_local_descriptors_initialize(
     void )
{
	libcerror_error_t *error                      = NULL;
	libpff_io_handle_t *io_handle                 = NULL;
	libpff_local_descriptors_t *local_descriptors = NULL;
	libpff_offsets_index_t *offsets_index         = NULL;
	int result                                    = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 1;
	int number_of_memset_fail_tests               = 1;
	int test_number                               = 0;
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

	result = libpff_offsets_index_initialize(
	          &offsets_index,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "offsets_index",
	 offsets_index );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libpff_local_descriptors_initialize(
	          &local_descriptors,
	          io_handle,
	          offsets_index,
	          0,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "local_descriptors",
	 local_descriptors );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_local_descriptors_free(
	          &local_descriptors,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "local_descriptors",
	 local_descriptors );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_local_descriptors_initialize(
	          NULL,
	          io_handle,
	          offsets_index,
	          0,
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

	local_descriptors = (libpff_local_descriptors_t *) 0x12345678UL;

	result = libpff_local_descriptors_initialize(
	          &local_descriptors,
	          io_handle,
	          offsets_index,
	          0,
	          0,
	          0,
	          &error );

	local_descriptors = NULL;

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
		/* Test libpff_local_descriptors_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_local_descriptors_initialize(
		          &local_descriptors,
		          io_handle,
		          offsets_index,
		          0,
		          0,
		          0,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( local_descriptors != NULL )
			{
				libpff_local_descriptors_free(
				 &local_descriptors,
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
			 "local_descriptors",
			 local_descriptors );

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
		/* Test libpff_local_descriptors_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_local_descriptors_initialize(
		          &local_descriptors,
		          io_handle,
		          offsets_index,
		          0,
		          0,
		          0,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( local_descriptors != NULL )
			{
				libpff_local_descriptors_free(
				 &local_descriptors,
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
			 "local_descriptors",
			 local_descriptors );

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
	result = libpff_offsets_index_free(
	          &offsets_index,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "offsets_index",
	 offsets_index );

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
	if( local_descriptors != NULL )
	{
		libpff_local_descriptors_free(
		 &local_descriptors,
		 NULL );
	}
	if( offsets_index != NULL )
	{
		libpff_offsets_index_free(
		 &offsets_index,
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

/* Tests the libpff_local_descriptors_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_local_descriptors_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_local_descriptors_free(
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

/* Tests the libpff_local_descriptors_clone function
 * Returns 1 if successful or 0 if not
 */
int pff_test_local_descriptors_clone(
     void )
{
	libcerror_error_t *error                                  = NULL;
	libpff_io_handle_t *io_handle                             = NULL;
	libpff_local_descriptors_t *destination_local_descriptors = NULL;
	libpff_local_descriptors_t *source_local_descriptors      = NULL;
	libpff_offsets_index_t *offsets_index                     = NULL;
	int result                                                = 0;

	/* Initialize test
	 */
	result = libpff_io_handle_initialize(
	          &io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_offsets_index_initialize(
	          &offsets_index,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_local_descriptors_initialize(
	          &source_local_descriptors,
	          io_handle,
	          offsets_index,
	          0x20,
	          0x40,
	          1,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libpff_local_descriptors_clone(
	          &destination_local_descriptors,
	          source_local_descriptors,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_local_descriptors",
	 destination_local_descriptors );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_local_descriptors_free(
	          &destination_local_descriptors,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_local_descriptors_clone(
	          &destination_local_descriptors,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_local_descriptors",
	 destination_local_descriptors );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_local_descriptors_clone(
	          NULL,
	          source_local_descriptors,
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

	destination_local_descriptors = (libpff_local_descriptors_t *) 0x12345678UL;

	result = libpff_local_descriptors_clone(
	          &destination_local_descriptors,
	          source_local_descriptors,
	          &error );

	destination_local_descriptors = NULL;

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
	result = libpff_local_descriptors_free(
	          &source_local_descriptors,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_offsets_index_free(
	          &offsets_index,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_io_handle_free(
	          &io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( destination_local_descriptors != NULL )
	{
		libpff_local_descriptors_free(
		 &destination_local_descriptors,
		 NULL );
	}
	if( source_local_descriptors != NULL )
	{
		libpff_local_descriptors_free(
		 &source_local_descriptors,
		 NULL );
	}
	if( offsets_index != NULL )
	{
		libpff_offsets_index_free(
		 &offsets_index,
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

/* Helper to write a 32-bit or 64-bit data block
 * Returns 1 if successful or 0 if not
 */
int pff_test_ld_write_block(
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
	if( memory_copy( &( buffer[ offset ] ), payload, payload_size ) == NULL )
	{
		return( 0 );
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

/* Tests libpff_local_descriptors_get_value_by_identifier (64-bit & 32-bit branch->leaf + errors)
 * Returns 1 if successful or 0 if not
 */
int pff_test_local_descriptors_lookup(
     void )
{
	uint8_t img64[ 512 ];
	uint8_t img32[ 512 ];
	uint8_t leaf64[ 56 ];
	uint8_t branch64[ 24 ];
	uint8_t leaf32[ 28 ];
	uint8_t branch32[ 12 ];

	FILE *notify_stream                          = NULL;
	libbfio_handle_t *bfio64                     = NULL;
	libbfio_handle_t *bfio32                     = NULL;
	libcerror_error_t *error                     = NULL;
	libpff_index_value_t *idx_val                = NULL;
	libpff_io_handle_t *io64                     = NULL;
	libpff_io_handle_t *io32                     = NULL;
	libpff_local_descriptor_value_t *ld_val      = NULL;
	libpff_local_descriptors_t *ld64             = NULL;
	libpff_local_descriptors_t *ld32             = NULL;
	libpff_offsets_index_t *off64                = NULL;
	libpff_offsets_index_t *off32                = NULL;
	int result                                   = 0;

	notify_stream = tmpfile();
	if( notify_stream != NULL )
	{
		libcnotify_stream_set( notify_stream, NULL );
		libcnotify_verbose_set( 1 );
	}
	/* 64-bit leaf (2 entries: id=0x10, id=0x20) at 0x0000 (id=0x106), branch at 0x0080 (id=0x10a)
	 */
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( img64, 0, sizeof( img64 ) ) );
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( leaf64, 0, sizeof( leaf64 ) ) );
	leaf64[ 0 ] = 0x02; leaf64[ 1 ] = 0x00;
	byte_stream_copy_from_uint16_little_endian( &( leaf64[ 2 ] ), 2 );
	byte_stream_copy_from_uint64_little_endian( &( leaf64[ 8 ] ), (uint64_t) 0x10 );
	byte_stream_copy_from_uint64_little_endian( &( leaf64[ 16 ] ), (uint64_t) 0x104 );
	byte_stream_copy_from_uint64_little_endian( &( leaf64[ 32 ] ), (uint64_t) 0x20 );
	byte_stream_copy_from_uint64_little_endian( &( leaf64[ 40 ] ), (uint64_t) 0x108 );
	result = pff_test_ld_write_block( img64, 0x0000, leaf64, 56, 0x106, LIBPFF_FILE_TYPE_64BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( branch64, 0, sizeof( branch64 ) ) );
	branch64[ 0 ] = 0x02; branch64[ 1 ] = 0x01;
	byte_stream_copy_from_uint16_little_endian( &( branch64[ 2 ] ), 1 );
	byte_stream_copy_from_uint64_little_endian( &( branch64[ 8 ] ), (uint64_t) 0x10 );
	byte_stream_copy_from_uint64_little_endian( &( branch64[ 16 ] ), (uint64_t) 0x106 );
	result = pff_test_ld_write_block( img64, 0x0080, branch64, 24, 0x10a, LIBPFF_FILE_TYPE_64BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* 32-bit leaf (2 entries: id=0x10, id=0x20) at 0x0000 (id=0x106), branch at 0x0080 (id=0x10a)
	 */
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( img32, 0, sizeof( img32 ) ) );
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( leaf32, 0, sizeof( leaf32 ) ) );
	leaf32[ 0 ] = 0x02; leaf32[ 1 ] = 0x00;
	byte_stream_copy_from_uint16_little_endian( &( leaf32[ 2 ] ), 2 );
	byte_stream_copy_from_uint32_little_endian( &( leaf32[ 4 ] ), 0x10 );
	byte_stream_copy_from_uint32_little_endian( &( leaf32[ 8 ] ), 0x104 );
	byte_stream_copy_from_uint32_little_endian( &( leaf32[ 16 ] ), 0x20 );
	byte_stream_copy_from_uint32_little_endian( &( leaf32[ 20 ] ), 0x108 );
	result = pff_test_ld_write_block( img32, 0x0000, leaf32, 28, 0x106, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( branch32, 0, sizeof( branch32 ) ) );
	branch32[ 0 ] = 0x02; branch32[ 1 ] = 0x01;
	byte_stream_copy_from_uint16_little_endian( &( branch32[ 2 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( branch32[ 4 ] ), 0x10 );
	byte_stream_copy_from_uint32_little_endian( &( branch32[ 8 ] ), 0x106 );
	result = pff_test_ld_write_block( img32, 0x0080, branch32, 12, 0x10a, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Setup 64-bit & 32-bit io_handle, bfio, offsets_index, local_descriptors (recovered=1)
	 */
	result = libpff_io_handle_initialize( &io64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	io64->file_type = LIBPFF_FILE_TYPE_64BIT;
	io64->file_size = sizeof( img64 );
	result = libbfio_memory_range_initialize( &bfio64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libbfio_memory_range_set( bfio64, img64, sizeof( img64 ), &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libbfio_handle_open( bfio64, LIBBFIO_OPEN_READ, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_offsets_index_initialize( &off64, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier = 0x106; idx_val->file_offset = 0x0000; idx_val->data_size = 56;
	result = libpff_offsets_index_insert_recovered_index_value( off64, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier = 0x10a; idx_val->file_offset = 0x0080; idx_val->data_size = 24;
	result = libpff_offsets_index_insert_recovered_index_value( off64, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_local_descriptors_initialize( &ld64, io64, off64, 0x200024, 0x10a, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_local_descriptors_get_value_by_identifier( ld64, io64, bfio64, 0x20, &ld_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "ld_val", ld_val );
	libpff_local_descriptor_value_free( &ld_val, &error );

	result = libpff_local_descriptors_get_value_by_identifier( ld64, io64, bfio64, 0x15, &ld_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_local_descriptors_get_value_by_identifier( ld64, io64, bfio64, 0x05, &ld_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	/* Error cases
	 */
	result = libpff_local_descriptors_get_value_by_identifier( NULL, io64, bfio64, 0x20, &ld_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_local_descriptors_get_value_by_identifier( ld64, NULL, bfio64, 0x20, &ld_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_local_descriptors_get_value_by_identifier( ld64, io64, bfio64, 0x20, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* 32-bit lookup
	 */
	result = libpff_io_handle_initialize( &io32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	io32->file_type = LIBPFF_FILE_TYPE_32BIT;
	io32->file_size = sizeof( img32 );
	result = libbfio_memory_range_initialize( &bfio32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libbfio_memory_range_set( bfio32, img32, sizeof( img32 ), &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libbfio_handle_open( bfio32, LIBBFIO_OPEN_READ, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_offsets_index_initialize( &off32, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier = 0x106; idx_val->file_offset = 0x0000; idx_val->data_size = 28;
	result = libpff_offsets_index_insert_recovered_index_value( off32, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier = 0x10a; idx_val->file_offset = 0x0080; idx_val->data_size = 12;
	result = libpff_offsets_index_insert_recovered_index_value( off32, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_local_descriptors_initialize( &ld32, io32, off32, 0x200024, 0x10a, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_local_descriptors_get_value_by_identifier( ld32, io32, bfio32, 0x20, &ld_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_local_descriptor_value_free( &ld_val, &error );

	result = libpff_local_descriptors_get_value_by_identifier( ld32, io32, bfio32, 0x99, &ld_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	if( notify_stream != NULL )
	{
		libcnotify_verbose_set( 0 );
		libcnotify_stream_set( stderr, NULL );
		fclose( notify_stream );
		notify_stream = NULL;
	}
	libpff_local_descriptors_free( &ld64, NULL );
	libpff_local_descriptors_free( &ld32, NULL );
	libpff_offsets_index_free( &off64, NULL );
	libpff_offsets_index_free( &off32, NULL );
	libbfio_handle_close( bfio64, NULL );
	libbfio_handle_free( &bfio64, NULL );
	libbfio_handle_close( bfio32, NULL );
	libbfio_handle_free( &bfio32, NULL );
	libpff_io_handle_free( &io64, NULL );
	libpff_io_handle_free( &io32, NULL );

	return( 1 );

on_error:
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
	if( ld_val != NULL )
	{
		libpff_local_descriptor_value_free( &ld_val, NULL );
	}
	if( ld64 != NULL )
	{
		libpff_local_descriptors_free( &ld64, NULL );
	}
	if( ld32 != NULL )
	{
		libpff_local_descriptors_free( &ld32, NULL );
	}
	if( off64 != NULL )
	{
		libpff_offsets_index_free( &off64, NULL );
	}
	if( off32 != NULL )
	{
		libpff_offsets_index_free( &off32, NULL );
	}
	if( bfio64 != NULL )
	{
		libbfio_handle_close( bfio64, NULL );
		libbfio_handle_free( &bfio64, NULL );
	}
	if( bfio32 != NULL )
	{
		libbfio_handle_close( bfio32, NULL );
		libbfio_handle_free( &bfio32, NULL );
	}
	if( io64 != NULL )
	{
		libpff_io_handle_free( &io64, NULL );
	}
	if( io32 != NULL )
	{
		libpff_io_handle_free( &io32, NULL );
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
	 "libpff_local_descriptors_initialize",
	 pff_test_local_descriptors_initialize );

	PFF_TEST_RUN(
	 "libpff_local_descriptors_free",
	 pff_test_local_descriptors_free );

	PFF_TEST_RUN(
	 "libpff_local_descriptors_clone",
	 pff_test_local_descriptors_clone );

	PFF_TEST_RUN(
	 "libpff_local_descriptors_lookup",
	 pff_test_local_descriptors_lookup );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}


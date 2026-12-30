/*
 * Library index type test program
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
#include "../libpff/libpff_index.h"
#include "../libpff/libpff_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_index_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_index_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_index_free(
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

/* Tests libpff_index_initialize and libpff_index_get_value_by_identifier (32-bit & 64-bit)
 * Returns 1 if successful or 0 if not
 */
int pff_test_index_initialize_and_lookup(
     void )
{
	uint8_t img64[ 1536 ];
	uint8_t img32[ 1536 ];

	FILE *notify_stream          = NULL;
	libbfio_handle_t *bfio64     = NULL;
	libbfio_handle_t *bfio32     = NULL;
	libcerror_error_t *error     = NULL;
	libpff_index_t *idx64        = NULL;
	libpff_index_t *idx32        = NULL;
	libpff_index_value_t *val    = NULL;
	libpff_io_handle_t *io64     = NULL;
	libpff_io_handle_t *io32     = NULL;
	uint32_t checksum            = 0;
	int result                   = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int test_number              = 0;
#endif

	/* Test libpff_index_initialize error cases and malloc/memset failure
	 */
	result = libpff_index_initialize( NULL, LIBPFF_INDEX_TYPE_OFFSET, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	idx64 = (libpff_index_t *) 0x12345678UL;
	result = libpff_index_initialize( &idx64, LIBPFF_INDEX_TYPE_OFFSET, 0, 0, &error );
	idx64 = NULL;
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 1;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_index_initialize( &idx64, LIBPFF_INDEX_TYPE_OFFSET, 0, 0, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_index_free( &idx64, NULL );
		}
		else
		{
			PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
			libcerror_error_free( &error );
		}
		pff_test_memset_attempts_before_fail = test_number;
		result = libpff_index_initialize( &idx64, LIBPFF_INDEX_TYPE_OFFSET, 0, 0, &error );
		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;
			libpff_index_free( &idx64, NULL );
		}
		else
		{
			PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
			libcerror_error_free( &error );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	notify_stream = tmpfile();
	if( notify_stream != NULL )
	{
		libcnotify_stream_set( notify_stream, NULL );
		libcnotify_verbose_set( 1 );
	}
	/* Build 64-bit branch at 0x0000 -> leaf at 0x0200 (2 entries: id=0x10, id=0x20)
	 */
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( img64, 0, sizeof( img64 ) ) );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0000 ] ), (uint64_t) 0x10 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0008 ] ), (uint64_t) 0x2000 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0010 ] ), (uint64_t) 0x0200 );
	img64[ 488 ] = 1; img64[ 489 ] = 20; img64[ 490 ] = 24; img64[ 491 ] = 1;
	img64[ 496 ] = LIBPFF_INDEX_TYPE_OFFSET; img64[ 497 ] = LIBPFF_INDEX_TYPE_OFFSET;
	libpff_checksum_calculate_weak_crc32( &checksum, img64, 496, 0, &error );
	byte_stream_copy_from_uint32_little_endian( &( img64[ 500 ] ), checksum );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 504 ] ), (uint64_t) 0x2001 );

	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0200 ] ), (uint64_t) 0x10 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0208 ] ), (uint64_t) 0x1000 );
	byte_stream_copy_from_uint16_little_endian( &( img64[ 0x0210 ] ), 64 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0218 ] ), (uint64_t) 0x20 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0220 ] ), (uint64_t) 0x2000 );
	byte_stream_copy_from_uint16_little_endian( &( img64[ 0x0228 ] ), 128 );
	img64[ 0x0200 + 488 ] = 2; img64[ 0x0200 + 489 ] = 20; img64[ 0x0200 + 490 ] = 24; img64[ 0x0200 + 491 ] = 0;
	img64[ 0x0200 + 496 ] = LIBPFF_INDEX_TYPE_OFFSET; img64[ 0x0200 + 497 ] = LIBPFF_INDEX_TYPE_OFFSET;
	libpff_checksum_calculate_weak_crc32( &checksum, &( img64[ 0x0200 ] ), 496, 0, &error );
	byte_stream_copy_from_uint32_little_endian( &( img64[ 0x0200 + 500 ] ), checksum );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0200 + 504 ] ), (uint64_t) 0x2000 );

	/* Build 32-bit branch at 0x0000 -> leaf at 0x0200 (2 entries: id=0x10, id=0x20)
	 */
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( img32, 0, sizeof( img32 ) ) );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0000 ] ), 0x10 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0004 ] ), 0x2000 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0008 ] ), 0x0200 );
	img32[ 496 ] = 1; img32[ 497 ] = 41; img32[ 498 ] = 12; img32[ 499 ] = 1;
	img32[ 500 ] = LIBPFF_INDEX_TYPE_OFFSET; img32[ 501 ] = LIBPFF_INDEX_TYPE_OFFSET;
	byte_stream_copy_from_uint32_little_endian( &( img32[ 504 ] ), 0x2001 );
	libpff_checksum_calculate_weak_crc32( &checksum, img32, 500, 0, &error );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 508 ] ), checksum );

	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0200 ] ), 0x10 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0204 ] ), 0x1000 );
	byte_stream_copy_from_uint16_little_endian( &( img32[ 0x0208 ] ), 64 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x020c ] ), 0x20 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0210 ] ), 0x2000 );
	byte_stream_copy_from_uint16_little_endian( &( img32[ 0x0214 ] ), 128 );
	img32[ 0x0200 + 496 ] = 2; img32[ 0x0200 + 497 ] = 41; img32[ 0x0200 + 498 ] = 12; img32[ 0x0200 + 499 ] = 0;
	img32[ 0x0200 + 500 ] = LIBPFF_INDEX_TYPE_OFFSET; img32[ 0x0200 + 501 ] = LIBPFF_INDEX_TYPE_OFFSET;
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0200 + 504 ] ), 0x2000 );
	libpff_checksum_calculate_weak_crc32( &checksum, &( img32[ 0x0200 ] ), 500, 0, &error );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0200 + 508 ] ), checksum );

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

	result = libpff_index_initialize( &idx64, LIBPFF_INDEX_TYPE_OFFSET, 0x0000, 0x2001, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Found, not-found (smaller & larger & middle), error cases on 64-bit
	 */
	result = libpff_index_get_value_by_identifier( idx64, io64, bfio64, 0x20, &val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "val", val );
	libpff_index_value_free( &val, &error );

	result = libpff_index_get_value_by_identifier( idx64, io64, bfio64, 0x15, &val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_index_get_value_by_identifier( idx64, io64, bfio64, 0x05, &val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libpff_index_get_value_by_identifier( NULL, io64, bfio64, 0x20, &val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_index_get_value_by_identifier( idx64, NULL, bfio64, 0x20, &val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_index_get_value_by_identifier( idx64, io64, bfio64, 0x20, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* 32-bit lookup (found + not-found)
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

	result = libpff_index_initialize( &idx32, LIBPFF_INDEX_TYPE_OFFSET, 0x0000, 0x2001, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_index_get_value_by_identifier( idx32, io32, bfio32, 0x20, &val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_index_value_free( &val, &error );

	result = libpff_index_get_value_by_identifier( idx32, io32, bfio32, 0x99, &val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	if( notify_stream != NULL )
	{
		libcnotify_verbose_set( 0 );
		libcnotify_stream_set( stderr, NULL );
		fclose( notify_stream );
		notify_stream = NULL;
	}
	libpff_index_free( &idx64, NULL );
	libpff_index_free( &idx32, NULL );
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
	if( val != NULL )
	{
		libpff_index_value_free( &val, NULL );
	}
	if( idx64 != NULL )
	{
		libpff_index_free( &idx64, NULL );
	}
	if( idx32 != NULL )
	{
		libpff_index_free( &idx32, NULL );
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

	/* TODO: add tests for libpff_index_initialize
	 */

	PFF_TEST_RUN(
	 "libpff_index_free",
	 pff_test_index_free );

	PFF_TEST_RUN(
	 "libpff_index_initialize_and_lookup",
	 pff_test_index_initialize_and_lookup );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}


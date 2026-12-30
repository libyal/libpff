/*
 * Library item_tree type test program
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
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_checksum.h"
#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_descriptors_index.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_item_descriptor.h"
#include "../libpff/libpff_item_tree.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_item_tree_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_tree_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libpff_item_tree_t *item_tree   = NULL;
	int result                      = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libpff_item_tree_initialize(
	          &item_tree,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_tree",
	 item_tree );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_item_tree_free(
	          &item_tree,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item_tree",
	 item_tree );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_item_tree_initialize(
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

	item_tree = (libpff_item_tree_t *) 0x12345678UL;

	result = libpff_item_tree_initialize(
	          &item_tree,
	          &error );

	item_tree = NULL;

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
		/* Test libpff_item_tree_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_item_tree_initialize(
		          &item_tree,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( item_tree != NULL )
			{
				libpff_item_tree_free(
				 &item_tree,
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
			 "item_tree",
			 item_tree );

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
		/* Test libpff_item_tree_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_item_tree_initialize(
		          &item_tree,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( item_tree != NULL )
			{
				libpff_item_tree_free(
				 &item_tree,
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
			 "item_tree",
			 item_tree );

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
	if( item_tree != NULL )
	{
		libpff_item_tree_free(
		 &item_tree,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_item_tree_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_tree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_item_tree_free(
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

/* Tests the libpff_item_tree_node_free_recovered function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_tree_node_free_recovered(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_item_tree_node_free_recovered(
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

/* Tests the libpff_item_tree_get_tree_node_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_tree_get_tree_node_by_identifier(
     void )
{
	libcdata_tree_node_t *item_tree_node        = NULL;
	libcdata_tree_node_t *result_item_tree_node = NULL;
	libcerror_error_t *error                    = NULL;
	int result                                  = 0;

	/* Test error cases
	 */
	result = libpff_item_tree_get_tree_node_by_identifier(
	          NULL,
	          0,
	          &result_item_tree_node,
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

	result = libpff_item_tree_get_tree_node_by_identifier(
	          item_tree_node,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_item_tree_get_sub_node_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_tree_get_sub_node_by_identifier(
     void )
{
	libcdata_tree_node_t *item_tree_node = NULL;
	libcdata_tree_node_t *sub_node       = NULL;
	libcerror_error_t *error             = NULL;
	int result                           = 0;

	/* Test error cases
	 */
	result = libpff_item_tree_get_sub_node_by_identifier(
	          NULL,
	          0,
	          &sub_node,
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

	result = libpff_item_tree_get_sub_node_by_identifier(
	          item_tree_node,
	          0,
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

/* Tests libpff_item_tree_create (64-bit & 32-bit branch->leaf, root folder, orphans, children),
 * append_identifier, get_tree_node_by_identifier, get_sub_node_by_identifier, get_node_by_identifier
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_tree_create_and_lookup(
     void )
{
	uint8_t img64[ 1024 ];
	uint8_t img32[ 1024 ];

	FILE *notify_stream                      = NULL;
	libbfio_handle_t *bfio64                 = NULL;
	libbfio_handle_t *bfio32                 = NULL;
	libcdata_list_t *orphan_list             = NULL;
	libcdata_tree_node_t *found_node         = NULL;
	libcdata_tree_node_t *root_folder_node   = NULL;
	libcerror_error_t *error                 = NULL;
	libpff_descriptors_index_t *desc_idx64   = NULL;
	libpff_descriptors_index_t *desc_idx32   = NULL;
	libpff_io_handle_t *io64                 = NULL;
	libpff_io_handle_t *io32                 = NULL;
	libpff_item_tree_t *tree64               = NULL;
	libpff_item_tree_t *tree32               = NULL;
	uint32_t checksum                        = 0;
	int result                               = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	libpff_item_tree_t *oom_tree             = NULL;
	libcdata_list_t *oom_orphans             = NULL;
	int test_number                          = 0;
#endif

	notify_stream = tmpfile();
	if( notify_stream != NULL )
	{
		libcnotify_stream_set( notify_stream, NULL );
		libcnotify_verbose_set( 1 );
	}
	/* 64-bit descriptors branch at 0x0000 -> leaf at 0x0200 with 4 descriptors:
	 * 0: root folder 0x122 (parent=0x122)
	 * 1: child folder 0x200022 (parent=0x122)
	 * 2: orphan item 0x200044 (parent=0x999999)
	 * 3: child of orphan 0x200064 (parent=0x200044)
	 */
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( img64, 0, sizeof( img64 ) ) );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0000 ] ), (uint64_t) 0x122 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0008 ] ), (uint64_t) 0x3000 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0010 ] ), (uint64_t) 0x0200 );
	img64[ 488 ] = 1; img64[ 489 ] = 20; img64[ 490 ] = 24; img64[ 491 ] = 1;
	img64[ 496 ] = LIBPFF_INDEX_TYPE_DESCRIPTOR; img64[ 497 ] = LIBPFF_INDEX_TYPE_DESCRIPTOR;
	libpff_checksum_calculate_weak_crc32( &checksum, img64, 496, 0, &error );
	byte_stream_copy_from_uint32_little_endian( &( img64[ 500 ] ), checksum );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 504 ] ), (uint64_t) 0x3001 );

	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0200 ] ), (uint64_t) 0x122 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0208 ] ), (uint64_t) 0x104 );
	byte_stream_copy_from_uint32_little_endian( &( img64[ 0x0218 ] ), 0x122 );

	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0220 ] ), (uint64_t) 0x200022 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0228 ] ), (uint64_t) 0x108 );
	byte_stream_copy_from_uint32_little_endian( &( img64[ 0x0238 ] ), 0x122 );

	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0240 ] ), (uint64_t) 0x200044 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0248 ] ), (uint64_t) 0x10c );
	byte_stream_copy_from_uint32_little_endian( &( img64[ 0x0258 ] ), 0x999999 );

	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0260 ] ), (uint64_t) 0x200064 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0268 ] ), (uint64_t) 0x110 );
	byte_stream_copy_from_uint32_little_endian( &( img64[ 0x0278 ] ), 0x200044 );

	img64[ 0x0200 + 488 ] = 4; img64[ 0x0200 + 489 ] = 15; img64[ 0x0200 + 490 ] = 32; img64[ 0x0200 + 491 ] = 0;
	img64[ 0x0200 + 496 ] = LIBPFF_INDEX_TYPE_DESCRIPTOR; img64[ 0x0200 + 497 ] = LIBPFF_INDEX_TYPE_DESCRIPTOR;
	libpff_checksum_calculate_weak_crc32( &checksum, &( img64[ 0x0200 ] ), 496, 0, &error );
	byte_stream_copy_from_uint32_little_endian( &( img64[ 0x0200 + 500 ] ), checksum );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0200 + 504 ] ), (uint64_t) 0x3000 );

	/* 32-bit descriptors branch at 0x0000 -> leaf at 0x0200
	 */
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( img32, 0, sizeof( img32 ) ) );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0000 ] ), 0x122 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0004 ] ), 0x3000 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0008 ] ), 0x0200 );
	img32[ 496 ] = 1; img32[ 497 ] = 41; img32[ 498 ] = 12; img32[ 499 ] = 1;
	img32[ 500 ] = LIBPFF_INDEX_TYPE_DESCRIPTOR; img32[ 501 ] = LIBPFF_INDEX_TYPE_DESCRIPTOR;
	byte_stream_copy_from_uint32_little_endian( &( img32[ 504 ] ), 0x3001 );
	libpff_checksum_calculate_weak_crc32( &checksum, img32, 500, 0, &error );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 508 ] ), checksum );

	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0200 ] ), 0x122 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0204 ] ), 0x104 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x020c ] ), 0x122 );

	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0210 ] ), 0x200022 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0214 ] ), 0x108 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x021c ] ), 0x122 );

	img32[ 0x0200 + 496 ] = 2; img32[ 0x0200 + 497 ] = 31; img32[ 0x0200 + 498 ] = 16; img32[ 0x0200 + 499 ] = 0;
	img32[ 0x0200 + 500 ] = LIBPFF_INDEX_TYPE_DESCRIPTOR; img32[ 0x0200 + 501 ] = LIBPFF_INDEX_TYPE_DESCRIPTOR;
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0200 + 504 ] ), 0x3000 );
	libpff_checksum_calculate_weak_crc32( &checksum, &( img32[ 0x0200 ] ), 500, 0, &error );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0200 + 508 ] ), checksum );

	/* Execute 64-bit item_tree_create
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
	result = libpff_descriptors_index_initialize( &desc_idx64, 0x0000, 0x3001, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_tree_initialize( &tree64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_list_initialize( &orphan_list, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_item_tree_create( tree64, io64, bfio64, desc_idx64, orphan_list, &root_folder_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "root_folder_node", root_folder_node );

	/* Test append_identifier, get_node_by_identifier, get_sub_node_by_identifier
	 */
	result = libpff_item_tree_append_identifier( root_folder_node, 0x200082, 0x114, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_tree_append_identifier( NULL, 0x200082, 0x114, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	found_node = NULL;
	result = libpff_item_tree_get_node_by_identifier( tree64, 0x200082, &found_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	found_node = NULL;
	result = libpff_item_tree_get_node_by_identifier( tree64, 0x888888, &found_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	found_node = NULL;
	result = libpff_item_tree_get_sub_node_by_identifier( root_folder_node, 0x200022, &found_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	found_node = NULL;
	result = libpff_item_tree_get_sub_node_by_identifier( root_folder_node, 0x888888, &found_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	/* Error cases for create & create_node
	 */
	result = libpff_item_tree_create( NULL, io64, bfio64, desc_idx64, orphan_list, &root_folder_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_tree_create( tree64, NULL, bfio64, desc_idx64, orphan_list, &root_folder_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_tree_create_node_from_descriptor_index_node( tree64, io64, bfio64, desc_idx64, 0x0000, orphan_list, &root_folder_node, -1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Execute 32-bit item_tree_create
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
	result = libpff_descriptors_index_initialize( &desc_idx32, 0x0000, 0x3001, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_tree_initialize( &tree32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	root_folder_node = NULL;
	result = libpff_item_tree_create( tree32, io32, bfio32, desc_idx32, orphan_list, &root_folder_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	if( notify_stream != NULL )
	{
		libcnotify_verbose_set( 0 );
		libcnotify_stream_set( stderr, NULL );
		fclose( notify_stream );
		notify_stream = NULL;
	}
#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 25;
	     test_number++ )
	{
		result = libpff_item_tree_initialize( &oom_tree, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
		result = libcdata_list_initialize( &oom_orphans, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

		root_folder_node = NULL;
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_item_tree_create( oom_tree, io64, bfio64, desc_idx64, oom_orphans, &root_folder_node, &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libcdata_list_free( &oom_orphans, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_tree_node_free_recovered, NULL );
			libpff_item_tree_free( &oom_tree, NULL );
			break;
		}
		else
		{
			PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
			libcerror_error_free( &error );
			libcdata_list_free( &oom_orphans, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_tree_node_free_recovered, NULL );
			libpff_item_tree_free( &oom_tree, NULL );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	libcdata_list_free( &orphan_list, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_tree_node_free_recovered, NULL );
	libpff_item_tree_free( &tree64, NULL );
	libpff_item_tree_free( &tree32, NULL );
	libpff_descriptors_index_free( &desc_idx64, NULL );
	libpff_descriptors_index_free( &desc_idx32, NULL );
	libbfio_handle_close( bfio64, NULL );
	libbfio_handle_free( &bfio64, NULL );
	libbfio_handle_close( bfio32, NULL );
	libbfio_handle_free( &bfio32, NULL );
	libpff_io_handle_free( &io64, NULL );
	libpff_io_handle_free( &io32, NULL );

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
	if( orphan_list != NULL )
	{
		libcdata_list_free( &orphan_list, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_tree_node_free_recovered, NULL );
	}
	if( tree64 != NULL )
	{
		libpff_item_tree_free( &tree64, NULL );
	}
	if( tree32 != NULL )
	{
		libpff_item_tree_free( &tree32, NULL );
	}
	if( desc_idx64 != NULL )
	{
		libpff_descriptors_index_free( &desc_idx64, NULL );
	}
	if( desc_idx32 != NULL )
	{
		libpff_descriptors_index_free( &desc_idx32, NULL );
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
	 "libpff_item_tree_initialize",
	 pff_test_item_tree_initialize );

	PFF_TEST_RUN(
	 "libpff_item_tree_free",
	 pff_test_item_tree_free );

	PFF_TEST_RUN(
	 "libpff_item_tree_node_free_recovered",
	 pff_test_item_tree_node_free_recovered );

	PFF_TEST_RUN(
	 "libpff_item_tree_get_tree_node_by_identifier",
	 pff_test_item_tree_get_tree_node_by_identifier );

	PFF_TEST_RUN(
	 "libpff_item_tree_get_sub_node_by_identifier",
	 pff_test_item_tree_get_sub_node_by_identifier );

	PFF_TEST_RUN(
	 "libpff_item_tree_create_and_lookup",
	 pff_test_item_tree_create_and_lookup );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}


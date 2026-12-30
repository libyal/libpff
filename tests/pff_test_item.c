/*
 * Library item type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "pff_test_libcdata.h"
#include "pff_test_libcerror.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_codepage.h"
#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_item.h"
#include "../libpff/libpff_item_descriptor.h"
#include "../libpff/libpff_item_values.h"
#include "../libpff/libpff_mapi.h"
#include "../libpff/libpff_record_entry.h"
#include "../libpff/libpff_record_set.h"
#include "../libpff/libpff_table.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_item_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_initialize(
     void )
{
	libcdata_tree_node_t *item_tree_node      = NULL;
	libcerror_error_t *error                  = NULL;
	libpff_io_handle_t *io_handle             = NULL;
	libpff_item_t *item                       = NULL;
	libpff_item_descriptor_t *item_descriptor = NULL;
	int result                                = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests           = 1;
	int number_of_memset_fail_tests           = 1;
	int test_number                           = 0;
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

	result = libpff_item_descriptor_initialize(
	          &item_descriptor,
	          0,
	          0,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_descriptor",
	 item_descriptor );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_initialize(
	          &item_tree_node,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_tree_node",
	 item_tree_node );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_set_value(
	          item_tree_node,
	          (intptr_t *) item_descriptor,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	item_descriptor = NULL;

	/* Test regular cases
	 */
	result = libpff_item_initialize(
	          &item,
	          io_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          item_tree_node,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item",
	 item );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_item_free(
	          &item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item",
	 item );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_item_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          item_tree_node,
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

	item = (libpff_item_t *) 0x12345678UL;

	result = libpff_item_initialize(
	          &item,
	          io_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          item_tree_node,
	          0,
	          &error );

	item = NULL;

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_item_initialize(
	          &item,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          item_tree_node,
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

	result = libpff_item_initialize(
	          &item,
	          io_handle,
	          NULL,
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
		/* Test libpff_item_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_item_initialize(
		          &item,
		          io_handle,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          item_tree_node,
		          0,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( item != NULL )
			{
				libpff_item_free(
				 &item,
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
			 "item",
			 item );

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
		/* Test libpff_item_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_item_initialize(
		          &item,
		          io_handle,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          item_tree_node,
		          0,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( item != NULL )
			{
				libpff_item_free(
				 &item,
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
			 "item",
			 item );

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
	result = libcdata_tree_node_free(
	          &item_tree_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item_tree_node",
	 item_tree_node );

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
	if( item != NULL )
	{
		libpff_item_free(
		 &item,
		 NULL );
	}
	if( item_tree_node != NULL )
	{
		libcdata_tree_node_free(
		 &item_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
		 NULL );
	}
	if( item_descriptor != NULL )
	{
		libpff_item_descriptor_free(
		 &item_descriptor,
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

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

/* Tests the libpff_item_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_item_free(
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

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_item_clone function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_clone(
     void )
{
	libcdata_tree_node_t *item_tree_node      = NULL;
	libcerror_error_t *error                  = NULL;
	libpff_io_handle_t *io_handle             = NULL;
	libpff_item_t *destination_item           = NULL;
	libpff_item_t *source_item                = NULL;
	libpff_item_descriptor_t *item_descriptor = NULL;
	int result                                = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests           = 1;
	int number_of_memset_fail_tests           = 1;
	int test_number                           = 0;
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

	result = libpff_item_descriptor_initialize(
	          &item_descriptor,
	          0,
	          0,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_descriptor",
	 item_descriptor );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_initialize(
	          &item_tree_node,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_tree_node",
	 item_tree_node );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_set_value(
	          item_tree_node,
	          (intptr_t *) item_descriptor,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	item_descriptor = NULL;

	result = libpff_item_initialize(
	          &source_item,
	          io_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          item_tree_node,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "source_item",
	 source_item );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libpff_item_clone(
	          &destination_item,
	          source_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_item",
	 destination_item );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_item_free(
	          &destination_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_item",
	 destination_item );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_item_clone(
	          &destination_item,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_item",
	 destination_item );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_item_clone(
	          NULL,
	          source_item,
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

	destination_item = (libpff_item_t *) 0x12345678UL;

	result = libpff_item_clone(
	          &destination_item,
	          source_item,
	          &error );

	destination_item = NULL;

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
		/* Test libpff_item_clone with malloc failing
		 * Test libpff_item_clone with malloc failing in libcdata_array_clone
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_item_clone(
		          &destination_item,
		          source_item,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( destination_item != NULL )
			{
				libpff_item_free(
				 &destination_item,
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
			 "destination_item",
			 destination_item );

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
		/* Test libpff_item_clone with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_item_clone(
		          &destination_item,
		          source_item,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( destination_item != NULL )
			{
				libpff_item_free(
				 &destination_item,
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
			 "destination_item",
			 destination_item );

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
	result = libcdata_tree_node_free(
	          &item_tree_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item_tree_node",
	 item_tree_node );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_item_free(
	          &source_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "source_item",
	 source_item );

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
	if( destination_item != NULL )
	{
		libpff_item_free(
		 &destination_item,
		 NULL );
	}
	if( source_item != NULL )
	{
		libpff_item_free(
		 &source_item,
		 NULL );
	}
	if( item_tree_node != NULL )
	{
		libcdata_tree_node_free(
		 &item_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
		 NULL );
	}
	if( item_descriptor != NULL )
	{
		libpff_item_descriptor_free(
		 &item_descriptor,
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

/* Tests the libpff_internal_item_determine_type function
 * Returns 1 if successful or 0 if not
 */
int pff_test_internal_item_determine_type(
     libpff_item_t *item )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libpff_internal_item_determine_type(
	          (libpff_internal_item_t *) item,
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
	result = libpff_internal_item_determine_type(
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

/* Tests the libpff_item_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_get_identifier(
     libpff_item_t *item )
{
	libcerror_error_t *error = NULL;
	uint32_t identifier      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libpff_item_get_identifier(
	          item,
	          &identifier,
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
	result = libpff_item_get_identifier(
	          NULL,
	          &identifier,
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

	result = libpff_item_get_identifier(
	          item,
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

/* Tests the libpff_internal_item_get_entry_value_32bit_integer function
 * Returns 1 if successful or 0 if not
 */
int pff_test_internal_item_get_entry_value_32bit_integer(
     libpff_item_t *item )
{
	libcerror_error_t *error = NULL;
	uint32_t value_32bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
	result = libpff_internal_item_get_entry_value_32bit_integer(
	          (libpff_internal_item_t *) item,
	          0,
	          &value_32bit,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
*/

	/* Test error cases
	 */
	result = libpff_internal_item_get_entry_value_32bit_integer(
	          NULL,
	          0,
	          &value_32bit,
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

	result = libpff_internal_item_get_entry_value_32bit_integer(
	          (libpff_internal_item_t *) item,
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

/* Helper to set a synthetic record entry on an item
 * Returns 1 if successful or -1 on error
 */
static int pff_test_item_set_entry(
            libpff_internal_record_entry_t *ire,
            uint32_t entry_type,
            uint32_t value_type,
            const void *data,
            size_t data_size )
{
	if( ire == NULL )
	{
		return( -1 );
	}
	if( ire->value_data != NULL )
	{
		memory_free(
		 ire->value_data );

		ire->value_data      = NULL;
		ire->value_data_size = 0;
	}
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = entry_type;
	ire->identifier.value_type = value_type;
	ire->ascii_codepage        = LIBPFF_CODEPAGE_WINDOWS_1252;

	if( ( data != NULL )
	 && ( data_size > 0 ) )
	{
		ire->value_data = (uint8_t *) memory_allocate(
		                               sizeof( uint8_t ) * data_size );

		if( ire->value_data == NULL )
		{
			return( -1 );
		}
		if( memory_copy(
		     ire->value_data,
		     data,
		     data_size ) == NULL )
		{
			memory_free(
			 ire->value_data );

			ire->value_data = NULL;

			return( -1 );
		}
		ire->value_data_size = data_size;
	}
	return( 1 );
}

/* Tests libpff_internal_item_determine_type, record sets/entries, entry value helpers,
 * sub items, and embedded object data error paths
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_comprehensive(
     void )
{
	const char *message_classes[ 24 ] = {
		"IPM",
		"IPM.FAX",
		"IPM.Note",
		"IPM.Post",
		"IPM.Task",
		"IPM.Contact",
		"IPM.Activity",
		"IPM.DistList",
		"IPM.Note.Fax",
		"IPM.Post.RSS",
		"IPM.StickyNote",
		"IPM.Appointment",
		"IPM.Note.Voicemail",
		"IPM.Note.Mobile.SMS",
		"IPM.Note.Mobile.MMS",
		"IPM.Conflict.Message",
		"IPM.OLE.CLASS.{00061055-0000-0000-C000-000000000046}",
		"IPM.Sharing.Item",
		"IPM.Document.Word",
		"IPM.Note.SMIME.Signed",
		"IPM.TaskRequest.Accept",
		"REPORT.IPM.Note.NDR",
		"IPM.Configuration.Test",
		"IPM.Schedule.Meeting.Request"
	};
	const char *extra_classes[ 3 ] = {
		"REPORT.IPM.Schedule.Meeting.Request",
		"IPM.Note.StorageQuotaWarning",
		"IPM.Unknown.Custom"
	};
	uint8_t obj_id_data[ 8 ]     = { 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t ft_data[ 8 ]         = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };
	uint8_t i32_data[ 4 ]        = { 0x2a, 0x00, 0x00, 0x00 };
	uint8_t utf8_buf[ 64 ];
	uint16_t utf16_buf[ 64 ];

	libcdata_tree_node_t *child_node     = NULL;
	libcdata_tree_node_t *tree_node      = NULL;
	libcerror_error_t *error             = NULL;
	libpff_internal_item_t *iitem        = NULL;
	libpff_io_handle_t *io_handle        = NULL;
	libpff_item_descriptor_t *child_desc = NULL;
	libpff_item_descriptor_t *item_desc  = NULL;
	libpff_item_t *item                  = NULL;
	libpff_item_t *sub_item              = NULL;
	libpff_record_entry_t *record_entry  = NULL;
	libpff_record_set_t *record_set      = NULL;
	size_t str_len                       = 0;
	size_t val_size                      = 0;
	uint64_t val_64                      = 0;
	uint32_t val_32                      = 0;
	uint8_t item_type                    = 0;
	int count                            = 0;
	int entry_index                      = 0;
	int idx                              = 0;
	int result                           = 0;

	/* Initialize synthetic item with a child sub-item node
	 */
	result = libpff_io_handle_initialize( &io_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_item_descriptor_initialize( &item_desc, 0x200024, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &tree_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_set_value( tree_node, (intptr_t *) item_desc, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	item_desc = NULL;

	result = libpff_item_descriptor_initialize( &child_desc, 0x200044, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &child_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_set_value( child_node, (intptr_t *) child_desc, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	child_desc = NULL;
	result = libcdata_tree_node_append_node( tree_node, child_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	child_node = NULL;

	result = libpff_item_initialize( &item, io_handle, NULL, NULL, NULL, NULL, NULL, tree_node, LIBPFF_ITEM_FLAGS_DEFAULT, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	iitem                 = (libpff_internal_item_t *) item;
	iitem->ascii_codepage = LIBPFF_CODEPAGE_WINDOWS_1252;

	if( iitem->item_values == NULL )
	{
		result = libpff_item_values_initialize( &( iitem->item_values ), 0x200024, 0, 0, 0, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	result = libpff_table_initialize( &( iitem->item_values->table ), 0x200024, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_record_set_initialize( &record_set, 4, LIBPFF_CODEPAGE_WINDOWS_1252, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	libpff_record_set_get_entry_by_index( record_set, 0, &record_entry, &error );
	pff_test_item_set_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_VALUE_TYPE_STRING_ASCII, "IPM.Note", 9 );
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 1, &record_entry, &error );
	pff_test_item_set_entry( (libpff_internal_record_entry_t *) record_entry, 0x0036, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, i32_data, 4 );
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 2, &record_entry, &error );
	pff_test_item_set_entry( (libpff_internal_record_entry_t *) record_entry, 0x0039, LIBPFF_VALUE_TYPE_FILETIME, ft_data, 8 );
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 3, &record_entry, &error );
	pff_test_item_set_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_ATTACHMENT_DATA_OBJECT, LIBPFF_VALUE_TYPE_OBJECT, obj_id_data, 8 );
	libpff_record_entry_free( &record_entry, &error );

	result = libcdata_array_append_entry( iitem->item_values->table->record_sets_array, &entry_index, (intptr_t *) record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	record_set = NULL;

	/* Test libpff_internal_item_determine_type across all 27 message class strings
	 */
	for( idx = 0;
	     idx < 24;
	     idx++ )
	{
		str_len = narrow_string_length( message_classes[ idx ] ) + 1;
		libpff_table_get_record_entry_by_index( iitem->item_values->table, 0, 0, &record_entry, &error );
		pff_test_item_set_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_VALUE_TYPE_STRING_ASCII, message_classes[ idx ], str_len );
		libpff_record_entry_free( &record_entry, &error );

		iitem->type = LIBPFF_ITEM_TYPE_UNDEFINED;
		result = libpff_internal_item_determine_type( iitem, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
		PFF_TEST_ASSERT_NOT_EQUAL_INT( "type", (int) iitem->type, LIBPFF_ITEM_TYPE_UNDEFINED );
	}
	for( idx = 0;
	     idx < 3;
	     idx++ )
	{
		str_len = narrow_string_length( extra_classes[ idx ] ) + 1;
		libpff_table_get_record_entry_by_index( iitem->item_values->table, 0, 0, &record_entry, &error );
		pff_test_item_set_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_VALUE_TYPE_STRING_ASCII, extra_classes[ idx ], str_len );
		libpff_record_entry_free( &record_entry, &error );

		iitem->type = LIBPFF_ITEM_TYPE_UNDEFINED;
		result = libpff_internal_item_determine_type( iitem, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	/* Also test descriptor identifier types (FOLDER, SEARCH_FOLDER, ASSOCIATED_CONTENT, ATTACHMENT, etc.)
	 */
	for( idx = 0;
	     idx < 20;
	     idx++ )
	{
		iitem->item_descriptor->descriptor_identifier = (uint32_t) ( 0x200020 | idx );
		iitem->type = LIBPFF_ITEM_TYPE_UNDEFINED;
		result = libpff_internal_item_determine_type( iitem, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	iitem->item_descriptor->descriptor_identifier = 0x200024;
	iitem->type = LIBPFF_ITEM_TYPE_EMAIL;

	/* Test libpff_item_get_type, get_number_of_record_sets, get_record_set_by_index, get_number_of_entries
	 */
	result = libpff_item_get_type( item, &item_type, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_type( NULL, &item_type, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_type( item, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_number_of_record_sets( item, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "count", count, 1 );
	result = libpff_item_get_number_of_record_sets( NULL, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_number_of_record_sets( item, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_record_set_by_index( item, 0, &record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_set_free( &record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_record_set_by_index( NULL, 0, &record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_record_set_by_index( item, 0, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_record_set_by_index( item, 99, &record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_number_of_entries( item, &val_32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_UINT32( "val_32", val_32, 4 );
	result = libpff_item_get_number_of_entries( NULL, &val_32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_number_of_entries( item, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test internal_item_get_entry_value_* helpers (32bit, filetime, utf8, utf16)
	 */
	result = libpff_internal_item_get_entry_value_32bit_integer( iitem, 0x0036, &val_32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_internal_item_get_entry_value_32bit_integer( iitem, 0x9999, &val_32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_internal_item_get_entry_value_32bit_integer( iitem, 0x0036, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_internal_item_get_entry_value_filetime( iitem, 0x0039, &val_64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_internal_item_get_entry_value_filetime( iitem, 0x9999, &val_64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_internal_item_get_entry_value_filetime( NULL, 0x0039, &val_64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_internal_item_get_entry_value_filetime( iitem, 0x0039, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_internal_item_get_entry_value_utf8_string_size( iitem, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_internal_item_get_entry_value_utf8_string_size( iitem, 0x9999, LIBPFF_CODEPAGE_WINDOWS_1252, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_internal_item_get_entry_value_utf8_string_size( NULL, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_internal_item_get_entry_value_utf8_string_size( iitem, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_internal_item_get_entry_value_utf8_string( iitem, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, utf8_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_internal_item_get_entry_value_utf8_string( iitem, 0x9999, LIBPFF_CODEPAGE_WINDOWS_1252, utf8_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_internal_item_get_entry_value_utf8_string( NULL, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, utf8_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_internal_item_get_entry_value_utf8_string( iitem, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, utf8_buf, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_internal_item_get_entry_value_utf16_string_size( iitem, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_internal_item_get_entry_value_utf16_string_size( iitem, 0x9999, LIBPFF_CODEPAGE_WINDOWS_1252, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_internal_item_get_entry_value_utf16_string_size( NULL, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_internal_item_get_entry_value_utf16_string_size( iitem, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_internal_item_get_entry_value_utf16_string( iitem, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, utf16_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_internal_item_get_entry_value_utf16_string( iitem, 0x9999, LIBPFF_CODEPAGE_WINDOWS_1252, utf16_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_internal_item_get_entry_value_utf16_string( NULL, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, utf16_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_internal_item_get_entry_value_utf16_string( iitem, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_CODEPAGE_WINDOWS_1252, utf16_buf, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test libpff_internal_item_get_embedded_object_data error paths
	 */
	result = libpff_internal_item_get_embedded_object_data( NULL, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_internal_item_get_embedded_object_data( iitem, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	if( libpff_table_get_record_entry_by_index( iitem->item_values->table, 0, 3, &record_entry, &error ) == 1 )
	{
		result = libpff_internal_item_get_embedded_object_data( iitem, record_entry, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
		libcerror_error_free( &error );
		libpff_record_entry_free( &record_entry, &error );
	}
	/* Test sub-item getters (get_number_of_sub_items, get_sub_item, get_sub_item_by_identifier)
	 */
	result = libpff_item_get_number_of_sub_items( item, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "count", count, 1 );
	result = libpff_item_get_number_of_sub_items( NULL, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_sub_item( item, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "sub_item", sub_item );
	result = libpff_item_get_sub_item( item, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_free( &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_sub_item( NULL, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_sub_item( item, 0, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_sub_item( item, 99, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_sub_item_by_identifier( item, 0x200044, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "sub_item", sub_item );
	result = libpff_item_get_sub_item_by_identifier( item, 0x200044, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_free( &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_sub_item_by_identifier( item, 0x999999, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_sub_item_by_identifier( NULL, 0x200044, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_sub_item_by_identifier( item, 0x200044, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Clean up
	 */
	result = libpff_item_free( &item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_free( &tree_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_io_handle_free( &io_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( sub_item != NULL )
	{
		libpff_item_free( &sub_item, NULL );
	}
	if( record_entry != NULL )
	{
		libpff_record_entry_free( &record_entry, NULL );
	}
	if( record_set != NULL )
	{
		libpff_record_set_free( &record_set, NULL );
	}
	if( item != NULL )
	{
		libpff_item_free( &item, NULL );
	}
	if( child_node != NULL )
	{
		libcdata_tree_node_free( &child_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( tree_node != NULL )
	{
		libcdata_tree_node_free( &tree_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( child_desc != NULL )
	{
		libpff_item_descriptor_free( &child_desc, NULL );
	}
	if( item_desc != NULL )
	{
		libpff_item_descriptor_free( &item_desc, NULL );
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
#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	libcdata_tree_node_t *item_tree_node      = NULL;
	libcerror_error_t *error                  = NULL;
	libpff_io_handle_t *io_handle             = NULL;
	libpff_item_t *item                       = NULL;
	libpff_item_descriptor_t *item_descriptor = NULL;
	int result                                = 0;

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	PFF_TEST_UNREFERENCED_PARAMETER( argc )
	PFF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "libpff_item_initialize",
	 pff_test_item_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	PFF_TEST_RUN(
	 "libpff_item_free",
	 pff_test_item_free );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "libpff_item_clone",
	 pff_test_item_clone );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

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

	result = libpff_item_descriptor_initialize(
	          &item_descriptor,
	          0,
	          0,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_descriptor",
	 item_descriptor );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_initialize(
	          &item_tree_node,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_tree_node",
	 item_tree_node );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_set_value(
	          item_tree_node,
	          (intptr_t *) item_descriptor,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	item_descriptor = NULL;

	result = libpff_item_initialize(
	          &item,
	          io_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          item_tree_node,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item",
	 item );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

/* TODO set up tests
	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_internal_item_determine_type",
	 pff_test_internal_item_determine_type,
	 item );
*/

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_item_get_identifier",
	 pff_test_item_get_identifier,
	 item );

	/* TODO: add tests for libpff_item_get_number_of_items
	 */

	/* TODO: add tests for libpff_item_get_item_by_index
	 */

	/* TODO: add tests for libpff_item_get_number_of_entries
	 */

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_internal_item_get_entry_value_32bit_integer",
	 pff_test_internal_item_get_entry_value_32bit_integer,
	 item );

	PFF_TEST_RUN(
	 "libpff_item_comprehensive",
	 pff_test_item_comprehensive );

	/* TODO: add tests for libpff_internal_item_get_entry_value_filetime
	 */

	/* TODO: add tests for libpff_internal_item_get_entry_value_utf8_string_size
	 */

	/* TODO: add tests for libpff_internal_item_get_entry_value_utf8_string
	 */

	/* TODO: add tests for libpff_internal_item_get_entry_value_utf16_string_size
	 */

	/* TODO: add tests for libpff_internal_item_get_entry_value_utf16_string
	 */

	/* TODO: add tests for libpff_internal_item_get_embedded_object_data
	 */

	/* TODO: add tests for libpff_item_get_type
	 */

	/* TODO: add tests for libpff_item_get_number_of_sub_items
	 */

	/* TODO: add tests for libpff_item_get_sub_item
	 */

	/* TODO: add tests for libpff_item_get_sub_item_by_identifier
	 */

	/* Clean up
	 */
	result = libpff_item_free(
	          &item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item",
	 item );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_free(
	          &item_tree_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item_tree_node",
	 item_tree_node );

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

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item != NULL )
	{
		libpff_item_free(
		 &item,
		 NULL );
	}
	if( item_tree_node != NULL )
	{
		libcdata_tree_node_free(
		 &item_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
		 NULL );
	}
	if( item_descriptor != NULL )
	{
		libpff_item_descriptor_free(
		 &item_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libpff_io_handle_free(
		 &io_handle,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_FAILURE );
}


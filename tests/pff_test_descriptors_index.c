/*
 * Library descriptors_index type test program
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

#include "pff_test_libcerror.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_descriptors_index.h"
#include "../libpff/libpff_index_value.h"
#include "../libpff/libpff_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_descriptors_index_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_descriptors_index_initialize(
     void )
{
	libcerror_error_t *error                      = NULL;
	libpff_descriptors_index_t *descriptors_index = NULL;
	int result                                    = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 6;
	int number_of_memset_fail_tests               = 1;
	int test_number                               = 0;
#endif

	/* Test regular cases
	 */
	result = libpff_descriptors_index_initialize(
	          &descriptors_index,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "descriptors_index",
	 descriptors_index );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_descriptors_index_free(
	          &descriptors_index,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "descriptors_index",
	 descriptors_index );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_descriptors_index_initialize(
	          NULL,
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

	descriptors_index = (libpff_descriptors_index_t *) 0x12345678UL;

	result = libpff_descriptors_index_initialize(
	          &descriptors_index,
	          0,
	          0,
	          &error );

	descriptors_index = NULL;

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
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_descriptors_index_initialize(
		          &descriptors_index,
		          0,
		          0,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( descriptors_index != NULL )
			{
				libpff_descriptors_index_free(
				 &descriptors_index,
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
			 "descriptors_index",
			 descriptors_index );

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
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_descriptors_index_initialize(
		          &descriptors_index,
		          0,
		          0,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( descriptors_index != NULL )
			{
				libpff_descriptors_index_free(
				 &descriptors_index,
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
			 "descriptors_index",
			 descriptors_index );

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
	if( descriptors_index != NULL )
	{
		libpff_descriptors_index_free(
		 &descriptors_index,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_descriptors_index_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_descriptors_index_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_descriptors_index_free(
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

/* Tests libpff_descriptors_index_insert_recovered_index_value and
 * libpff_descriptors_index_get_index_value_by_identifier
 * Returns 1 if successful or 0 if not
 */
int pff_test_descriptors_index_recovered_values(
     void )
{
	libcerror_error_t *error                      = NULL;
	libpff_descriptors_index_t *descriptors_index = NULL;
	libpff_index_value_t *index_value             = NULL;
	libpff_index_value_t *inserted_value          = NULL;
	libpff_io_handle_t *io_handle                 = NULL;
	int result                                    = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 8;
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

	result = libpff_descriptors_index_initialize(
	          &descriptors_index,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Insert first recovered value for identifier 0x200
	 */
	result = libpff_index_value_initialize(
	          &inserted_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inserted_value->identifier                   = 0x200;
	inserted_value->data_identifier              = 0x1004;
	inserted_value->local_descriptors_identifier = 0x2008;
	inserted_value->parent_identifier            = 0x0100;

	result = libpff_descriptors_index_insert_recovered_index_value(
	          descriptors_index,
	          inserted_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inserted_value = NULL;

	/* Insert second recovered value for same identifier 0x200
	 */
	result = libpff_index_value_initialize(
	          &inserted_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inserted_value->identifier                   = 0x200;
	inserted_value->data_identifier              = 0x3004;
	inserted_value->local_descriptors_identifier = 0x4008;
	inserted_value->parent_identifier            = 0x0101;

	result = libpff_descriptors_index_insert_recovered_index_value(
	          descriptors_index,
	          inserted_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	inserted_value = NULL;

	/* Retrieve recovered value by identifier (found)
	 */
	result = libpff_descriptors_index_get_index_value_by_identifier(
	          descriptors_index,
	          io_handle,
	          NULL,
	          0x200,
	          1,
	          &index_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "index_value",
	 index_value );

	PFF_TEST_ASSERT_EQUAL_UINT64(
	 "data_identifier",
	 index_value->data_identifier,
	 (uint64_t) 0x1004 );

	PFF_TEST_ASSERT_EQUAL_UINT64(
	 "local_descriptors_identifier",
	 index_value->local_descriptors_identifier,
	 (uint64_t) 0x2008 );

	PFF_TEST_ASSERT_EQUAL_UINT32(
	 "parent_identifier",
	 index_value->parent_identifier,
	 (uint32_t) 0x0100 );

	result = libpff_index_value_free(
	          &index_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Retrieve recovered value by identifier (not found)
	 */
	result = libpff_descriptors_index_get_index_value_by_identifier(
	          descriptors_index,
	          io_handle,
	          NULL,
	          0x999,
	          1,
	          &index_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "index_value",
	 index_value );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_descriptors_index_insert_recovered_index_value(
	          NULL,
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

	result = libpff_descriptors_index_insert_recovered_index_value(
	          descriptors_index,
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

	result = libpff_descriptors_index_get_index_value_by_identifier(
	          NULL,
	          io_handle,
	          NULL,
	          0x200,
	          1,
	          &index_value,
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

	result = libpff_descriptors_index_get_index_value_by_identifier(
	          descriptors_index,
	          io_handle,
	          NULL,
	          0x200,
	          1,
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
		result = libpff_index_value_initialize(
		          &inserted_value,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		inserted_value->identifier = (uint64_t) ( 0x300 + test_number );

		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_descriptors_index_insert_recovered_index_value(
		          descriptors_index,
		          inserted_value,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			inserted_value                       = NULL;

			break;
		}
		else
		{
			PFF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			PFF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			libpff_index_value_free(
			 &inserted_value,
			 NULL );
		}
	}
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_descriptors_index_get_index_value_by_identifier(
		          descriptors_index,
		          io_handle,
		          NULL,
		          0x200,
		          1,
		          &index_value,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( index_value != NULL )
			{
				libpff_index_value_free(
				 &index_value,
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
	result = libpff_descriptors_index_free(
	          &descriptors_index,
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
	if( inserted_value != NULL )
	{
		libpff_index_value_free(
		 &inserted_value,
		 NULL );
	}
	if( index_value != NULL )
	{
		libpff_index_value_free(
		 &index_value,
		 NULL );
	}
	if( descriptors_index != NULL )
	{
		libpff_descriptors_index_free(
		 &descriptors_index,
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
	 "libpff_descriptors_index_initialize",
	 pff_test_descriptors_index_initialize );

	PFF_TEST_RUN(
	 "libpff_descriptors_index_free",
	 pff_test_descriptors_index_free );

	PFF_TEST_RUN(
	 "libpff_descriptors_index_recovered_values",
	 pff_test_descriptors_index_recovered_values );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}


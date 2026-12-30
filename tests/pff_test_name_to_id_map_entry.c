/*
 * Library name_to_id_map_entry type test program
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
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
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

#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_name_to_id_map.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_name_to_id_map_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_initialize(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	int result                                          = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests                     = 1;
	int number_of_memset_fail_tests                     = 1;
	int test_number                                     = 0;
#endif

	/* Test regular cases
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_initialize(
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

	name_to_id_map_entry = (libpff_name_to_id_map_entry_t *) 0x12345678UL;

	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	name_to_id_map_entry = NULL;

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
		/* Test libpff_name_to_id_map_entry_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_name_to_id_map_entry_initialize(
		          &name_to_id_map_entry,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( name_to_id_map_entry != NULL )
			{
				libpff_name_to_id_map_entry_free(
				 &name_to_id_map_entry,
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
			 "name_to_id_map_entry",
			 name_to_id_map_entry );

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
		/* Test libpff_name_to_id_map_entry_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_name_to_id_map_entry_initialize(
		          &name_to_id_map_entry,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( name_to_id_map_entry != NULL )
			{
				libpff_name_to_id_map_entry_free(
				 &name_to_id_map_entry,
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
			 "name_to_id_map_entry",
			 name_to_id_map_entry );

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
	if( name_to_id_map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &name_to_id_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_name_to_id_map_entry_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_free(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	int result                                          = 0;

	/* Test regular cases
	 */
	name_to_id_map_entry = NULL;

	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_free(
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

/* Tests the libpff_name_to_id_map_entry_read function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_read(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_read(
	          NULL,
	          NULL,
	          0,
	          NULL,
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

	result = libpff_name_to_id_map_entry_read(
	          name_to_id_map_entry,
	          NULL,
	          0,
	          NULL,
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

	/* Clean up
	 */
	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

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
	if( name_to_id_map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &name_to_id_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_name_to_id_map_entry_get_type function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_get_type(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	uint8_t entry_type                                  = 0;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->type = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_NUMERIC;

	result = libpff_name_to_id_map_entry_get_type(
	          name_to_id_map_entry,
	          &entry_type,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "entry_type",
	 entry_type,
	 LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_NUMERIC );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_get_type(
	          NULL,
	          &entry_type,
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

	result = libpff_name_to_id_map_entry_get_type(
	          name_to_id_map_entry,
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

	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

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
	if( name_to_id_map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &name_to_id_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_name_to_id_map_entry_get_number function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_get_number(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	uint32_t number                                     = 0;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->type = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_NUMERIC;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->numeric_value = 42;

	result = libpff_name_to_id_map_entry_get_number(
	          name_to_id_map_entry,
	          &number,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "number",
	 number,
	 42 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_get_number(
	          NULL,
	          &number,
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

	result = libpff_name_to_id_map_entry_get_number(
	          name_to_id_map_entry,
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

	/* Test with unsupported entry type
	 */
	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->numeric_value = 0;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->type = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;

	result = libpff_name_to_id_map_entry_get_number(
	          name_to_id_map_entry,
	          &number,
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
	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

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
	if( name_to_id_map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &name_to_id_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_name_to_id_map_entry_get_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_get_utf8_string_size(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	uint8_t *string_value                               = NULL;
	size_t utf8_string_size                             = 0;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->type = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->is_ascii_string = 1;

	string_value = (uint8_t *) memory_allocate(
	                            4 );

	if( string_value == NULL )
	{
		goto on_error;
	}
	string_value[ 0 ] = 'F';
	string_value[ 1 ] = 'o';
	string_value[ 2 ] = 'o';
	string_value[ 3 ] = 0;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->string_value = string_value;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->value_size = 3;

	result = libpff_name_to_id_map_entry_get_utf8_string_size(
	          name_to_id_map_entry,
	          &utf8_string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "utf8_string_size",
	 (ssize_t) utf8_string_size,
	 (ssize_t) 4 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_get_utf8_string_size(
	          NULL,
	          &utf8_string_size,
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

	result = libpff_name_to_id_map_entry_get_utf8_string_size(
	          name_to_id_map_entry,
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
	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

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
	if( name_to_id_map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &name_to_id_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_name_to_id_map_entry_get_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_get_utf8_string(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	uint8_t *string_value                               = NULL;
	uint8_t utf8_string[ 64 ]                    = { 0 };
	int result                                    = 0;

	/* Initialize test
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Set up string value
	 */
	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->type = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->is_ascii_string = 1;

	string_value = (uint8_t *) memory_allocate(
	                            4 );

	if( string_value == NULL )
	{
		goto on_error;
	}
	string_value[ 0 ] = 'F';
	string_value[ 1 ] = 'o';
	string_value[ 2 ] = 'o';
	string_value[ 3 ] = 0;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->string_value = string_value;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->value_size = 3;

	/* Test regular cases
	 */
	result = libpff_name_to_id_map_entry_get_utf8_string(
	          name_to_id_map_entry,
	          &( utf8_string[ 0 ] ),
	          sizeof( utf8_string ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "utf8_string[ 0 ]",
	 utf8_string[ 0 ],
	 'F' );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "utf8_string[ 2 ]",
	 utf8_string[ 2 ],
	 'o' );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "utf8_string[ 3 ]",
	 utf8_string[ 3 ],
	 '\0' );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_get_utf8_string(
	          NULL,
	          &( utf8_string[ 0 ] ),
	          sizeof( utf8_string ),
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

	result = libpff_name_to_id_map_entry_get_utf8_string(
	          name_to_id_map_entry,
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

	/* Clean up
	 */
	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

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
	if( name_to_id_map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &name_to_id_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_name_to_id_map_entry_get_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_get_utf16_string_size(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	uint8_t *string_value                               = NULL;
	size_t utf16_string_size                            = 0;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->type = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->is_ascii_string = 1;

	string_value = (uint8_t *) memory_allocate(
	                            4 );

	if( string_value == NULL )
	{
		goto on_error;
	}
	string_value[ 0 ] = 'F';
	string_value[ 1 ] = 'o';
	string_value[ 2 ] = 'o';
	string_value[ 3 ] = 0;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->string_value = string_value;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->value_size = 3;

	result = libpff_name_to_id_map_entry_get_utf16_string_size(
	          name_to_id_map_entry,
	          &utf16_string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "utf16_string_size",
	 (ssize_t) utf16_string_size,
	 (ssize_t) 4 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_get_utf16_string_size(
	          NULL,
	          &utf16_string_size,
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

	result = libpff_name_to_id_map_entry_get_utf16_string_size(
	          name_to_id_map_entry,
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
	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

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
	if( name_to_id_map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &name_to_id_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_name_to_id_map_entry_get_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_get_utf16_string(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	uint8_t *string_value                               = NULL;
	uint16_t utf16_string[ 32 ]                  = { 0 };
	int result                                    = 0;

	/* Initialize test
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Set up string value
	 */
	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->type = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->is_ascii_string = 1;

	string_value = (uint8_t *) memory_allocate(
	                            4 );

	if( string_value == NULL )
	{
		goto on_error;
	}
	string_value[ 0 ] = 'F';
	string_value[ 1 ] = 'o';
	string_value[ 2 ] = 'o';
	string_value[ 3 ] = 0;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->string_value = string_value;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->value_size = 3;

	/* Test regular cases
	 */
	result = libpff_name_to_id_map_entry_get_utf16_string(
	          name_to_id_map_entry,
	          &( utf16_string[ 0 ] ),
	          sizeof( utf16_string ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) 'F' );

	PFF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 1 ]",
	 utf16_string[ 1 ],
	 (uint16_t) 'o' );

	PFF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 2 ]",
	 utf16_string[ 2 ],
	 (uint16_t) 'o' );

	PFF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 3 ]",
	 utf16_string[ 3 ],
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_get_utf16_string(
	          NULL,
	          &( utf16_string[ 0 ] ),
	          sizeof( utf16_string ),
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

	result = libpff_name_to_id_map_entry_get_utf16_string(
	          name_to_id_map_entry,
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

	/* Clean up
	 */
	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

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
	if( name_to_id_map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &name_to_id_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_name_to_id_map_entry_get_guid function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_get_guid(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	uint8_t guid[ 16 ]                           = { 0 };
	int result                                    = 0;

	/* Initialize test
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Set up GUID
	 */
	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->guid[ 0 ] = 0x01;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->guid[ 7 ] = 0x55;

	( (libpff_internal_name_to_id_map_entry_t *) name_to_id_map_entry )->guid[ 15 ] = 0xff;

	/* Test regular cases
	 */
	result = libpff_name_to_id_map_entry_get_guid(
	          name_to_id_map_entry,
	          &( guid[ 0 ] ),
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "guid[ 0 ]",
	 guid[ 0 ],
	 0x01 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "guid[ 7 ]",
	 guid[ 7 ],
	 0x55 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "guid[ 15 ]",
	 guid[ 15 ],
	 0xff );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_get_guid(
	          NULL,
	          &( guid[ 0 ] ),
	          16,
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

	result = libpff_name_to_id_map_entry_get_guid(
	          name_to_id_map_entry,
	          NULL,
	          16,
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

	result = libpff_name_to_id_map_entry_get_guid(
	          name_to_id_map_entry,
	          &( guid[ 0 ] ),
	          7,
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
	result = libpff_name_to_id_map_entry_free(
	          &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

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
	if( name_to_id_map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &name_to_id_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_name_to_id_map_entry_get_entry_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_get_entry_by_identifier(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	int result                                          = 0;

	/* Test regular cases
	 */
	name_to_id_map_entry = NULL;

	result = libpff_name_to_id_map_entry_get_entry_by_identifier(
	          NULL,
	          0,
	          (libpff_internal_name_to_id_map_entry_t **) &name_to_id_map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "name_to_id_map_entry",
	 name_to_id_map_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_name_to_id_map_entry_get_entry_by_identifier(
	          NULL,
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

/* Tests UTF-16LE string entries, numeric entries, GUID errors, and list lookup
 * Returns 1 if successful or 0 if not
 */
int pff_test_name_to_id_map_entry_extended(
     void )
{
	uint8_t u16_str[ 8 ]       = { 'T', 0, 'e', 0, 's', 0, 't', 0 };
	uint8_t guid_out[ 16 ];
	uint8_t utf8_out[ 32 ];
	uint16_t utf16_out[ 32 ];

	libcdata_list_t *map_list                       = NULL;
	libcerror_error_t *error                        = NULL;
	libpff_internal_name_to_id_map_entry_t *found   = NULL;
	libpff_internal_name_to_id_map_entry_t *ientry  = NULL;
	libpff_name_to_id_map_entry_t *entry            = NULL;
	size_t str_size                                 = 0;
	int result                                      = 0;

	/* Test libpff_name_to_id_map_read NULL list error
	 */
	result = libpff_name_to_id_map_read( NULL, NULL, NULL, NULL, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test UTF-16LE string name-to-id map entry (is_ascii_string == 0)
	 */
	result = libpff_name_to_id_map_entry_initialize( &entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	ientry = (libpff_internal_name_to_id_map_entry_t *) entry;
	ientry->identifier      = 0x8001;
	ientry->type            = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;
	ientry->is_ascii_string = 0;
	ientry->string_value    = (uint8_t *) memory_allocate( 8 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "string_value", ientry->string_value );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ientry->string_value, u16_str, 8 ) );
	ientry->value_size      = 8;

	result = libpff_name_to_id_map_entry_get_utf8_string_size( entry, &str_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_name_to_id_map_entry_get_utf8_string( entry, utf8_out, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_name_to_id_map_entry_get_utf8_string( entry, utf8_out, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_name_to_id_map_entry_get_utf16_string_size( entry, &str_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_name_to_id_map_entry_get_utf16_string( entry, utf16_out, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_name_to_id_map_entry_get_utf16_string( entry, utf16_out, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test GUID getter with small buffer and non-string type on utf8/utf16 getters
	 */
	result = libpff_name_to_id_map_entry_get_guid( entry, guid_out, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_name_to_id_map_entry_get_guid( entry, guid_out, 4, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	memory_free( ientry->string_value );
	ientry->string_value = NULL;
	ientry->value_size   = 0;
	ientry->type         = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_NUMERIC;
	result = libpff_name_to_id_map_entry_get_utf8_string_size( entry, &str_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_name_to_id_map_entry_get_utf8_string( entry, utf8_out, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_name_to_id_map_entry_get_utf16_string_size( entry, &str_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_name_to_id_map_entry_get_utf16_string( entry, utf16_out, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test list lookup (found + not found)
	 */
	result = libcdata_list_initialize( &map_list, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_list_append_value( map_list, (intptr_t *) entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	entry = NULL;

	result = libpff_name_to_id_map_entry_get_entry_by_identifier( map_list, 0x8001, &found, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "found", found );

	found = NULL;
	result = libpff_name_to_id_map_entry_get_entry_by_identifier( map_list, 0x9999, &found, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	libcdata_list_free( &map_list, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_name_to_id_map_entry_free, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( entry != NULL )
	{
		libpff_name_to_id_map_entry_free( &entry, NULL );
	}
	if( map_list != NULL )
	{
		libcdata_list_free( &map_list, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_name_to_id_map_entry_free, NULL );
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
	 "libpff_name_to_id_map_entry_initialize",
	 pff_test_name_to_id_map_entry_initialize );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_free",
	 pff_test_name_to_id_map_entry_free );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_read",
	 pff_test_name_to_id_map_entry_read );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_get_type",
	 pff_test_name_to_id_map_entry_get_type );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_get_number",
	 pff_test_name_to_id_map_entry_get_number );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_get_utf8_string_size",
	 pff_test_name_to_id_map_entry_get_utf8_string_size );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_get_utf8_string",
	 pff_test_name_to_id_map_entry_get_utf8_string );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_get_utf16_string_size",
	 pff_test_name_to_id_map_entry_get_utf16_string_size );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_get_utf16_string",
	 pff_test_name_to_id_map_entry_get_utf16_string );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_get_guid",
	 pff_test_name_to_id_map_entry_get_guid );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_get_entry_by_identifier",
	 pff_test_name_to_id_map_entry_get_entry_by_identifier );

	PFF_TEST_RUN(
	 "libpff_name_to_id_map_entry_extended",
	 pff_test_name_to_id_map_entry_extended );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

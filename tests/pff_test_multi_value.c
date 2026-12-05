/*
 * Library multi_value type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "pff_test_libcerror.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_multi_value.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Helper to populate a multi_value with a single entry for testing
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_populate(
     libpff_multi_value_t *multi_value,
     uint32_t value_type,
     const uint8_t *data,
     size_t data_size,
     int ascii_codepage )
{
	libpff_internal_multi_value_t *internal_multi_value = (libpff_internal_multi_value_t *) multi_value;

	internal_multi_value->value_type       = value_type;
	internal_multi_value->number_of_values = 1;
	internal_multi_value->ascii_codepage   = ascii_codepage;

	internal_multi_value->value_offset = (uint32_t *) memory_allocate(
	                                                   sizeof( uint32_t ) );

	if( internal_multi_value->value_offset == NULL )
	{
		return( 0 );
	}
	internal_multi_value->value_offset[ 0 ] = 0;

	internal_multi_value->value_size = (size_t *) memory_allocate(
	                                               sizeof( size_t ) );

	if( internal_multi_value->value_size == NULL )
	{
		return( 0 );
	}
	internal_multi_value->value_size[ 0 ] = data_size;

	if( data != NULL )
	{
		internal_multi_value->value_data = (uint8_t *) memory_allocate(
		                                                data_size );

		if( internal_multi_value->value_data == NULL )
		{
			return( 0 );
		}
		if( memory_copy(
		     internal_multi_value->value_data,
		     data,
		     data_size ) == NULL )
		{
			return( 0 );
		}
		internal_multi_value->value_data_size = data_size;
	}
	return( 1 );
}

/* Tests the libpff_multi_value_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	int result                        = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_multi_value_initialize(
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

	multi_value = (libpff_multi_value_t *) 0x12345678UL;

	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	multi_value = NULL;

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
		/* Test libpff_multi_value_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_multi_value_initialize(
		          &multi_value,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( multi_value != NULL )
			{
				libpff_multi_value_free(
				 &multi_value,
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
			 "multi_value",
			 multi_value );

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
		/* Test libpff_multi_value_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_multi_value_initialize(
		          &multi_value,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( multi_value != NULL )
			{
				libpff_multi_value_free(
				 &multi_value,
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
			 "multi_value",
			 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

/* Tests the libpff_multi_value_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_multi_value_free(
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

/* Tests the libpff_multi_value_get_number_of_values function
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_get_number_of_values(
     void )
{
	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	int number_of_values              = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libpff_multi_value_get_number_of_values(
	          multi_value,
	          &number_of_values,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_multi_value_get_number_of_values(
	          NULL,
	          &number_of_values,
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

	result = libpff_multi_value_get_number_of_values(
	          multi_value,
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
	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_multi_value_get_value function
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_get_value(
     void )
{
	uint8_t test_data[ 4 ]            = { 0x01, 0x02, 0x03, 0x04 };

	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	uint8_t *value_data               = NULL;
	size_t value_data_size            = 0;
	uint32_t value_type               = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_INTEGER_32BIT_SIGNED,
	          test_data,
	          4,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libpff_multi_value_get_value(
	          multi_value,
	          0,
	          &value_type,
	          &value_data,
	          &value_data_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT32(
	 "value_type",
	 value_type,
	 LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "value_data",
	 value_data );

	PFF_TEST_ASSERT_EQUAL_SIZE(
	 "value_data_size",
	 value_data_size,
	 (size_t) 4 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test empty value size
	 */
	( (libpff_internal_multi_value_t *) multi_value )->value_size[ 0 ] = 0;

	result = libpff_multi_value_get_value(
	          multi_value,
	          0,
	          &value_type,
	          &value_data,
	          &value_data_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "value_data",
	 value_data );

	PFF_TEST_ASSERT_EQUAL_SIZE(
	 "value_data_size",
	 value_data_size,
	 (size_t) 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (libpff_internal_multi_value_t *) multi_value )->value_size[ 0 ] = 4;

	/* Test error cases
	 */
	result = libpff_multi_value_get_value(
	          NULL,
	          0,
	          &value_type,
	          &value_data,
	          &value_data_size,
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

	result = libpff_multi_value_get_value(
	          multi_value,
	          0,
	          NULL,
	          &value_data,
	          &value_data_size,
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

	result = libpff_multi_value_get_value(
	          multi_value,
	          0,
	          &value_type,
	          NULL,
	          &value_data_size,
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

	result = libpff_multi_value_get_value(
	          multi_value,
	          0,
	          &value_type,
	          &value_data,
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

	result = libpff_multi_value_get_value(
	          multi_value,
	          -1,
	          &value_type,
	          &value_data,
	          &value_data_size,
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

	result = libpff_multi_value_get_value(
	          multi_value,
	          1,
	          &value_type,
	          &value_data,
	          &value_data_size,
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

	/* Out-of-bounds offset and size
	 */
	( (libpff_internal_multi_value_t *) multi_value )->value_offset[ 0 ] = 8;

	result = libpff_multi_value_get_value(
	          multi_value,
	          0,
	          &value_type,
	          &value_data,
	          &value_data_size,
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

	( (libpff_internal_multi_value_t *) multi_value )->value_offset[ 0 ] = 0;
	( (libpff_internal_multi_value_t *) multi_value )->value_size[ 0 ]   = 8;

	result = libpff_multi_value_get_value(
	          multi_value,
	          0,
	          &value_type,
	          &value_data,
	          &value_data_size,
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

	( (libpff_internal_multi_value_t *) multi_value )->value_size[ 0 ] = 4;

	/* Missing value data
	 */
	memory_free(
	 ( (libpff_internal_multi_value_t *) multi_value )->value_data );

	( (libpff_internal_multi_value_t *) multi_value )->value_data = NULL;

	result = libpff_multi_value_get_value(
	          multi_value,
	          0,
	          &value_type,
	          &value_data,
	          &value_data_size,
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
	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_multi_value_get_value_32bit function
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_get_value_32bit(
     void )
{
	uint8_t test_data[ 4 ]            = { 0x78, 0x56, 0x34, 0x12 };

	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	uint32_t value                    = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_INTEGER_32BIT_SIGNED,
	          test_data,
	          4,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libpff_multi_value_get_value_32bit(
	          multi_value,
	          0,
	          &value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT32(
	 "value",
	 value,
	 (uint32_t) 0x12345678UL );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_multi_value_get_value_32bit(
	          NULL,
	          0,
	          &value,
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

	result = libpff_multi_value_get_value_32bit(
	          multi_value,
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

	/* Clean up
	 */
	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_multi_value_get_value_64bit function
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_get_value_64bit(
     void )
{
	uint8_t test_data[ 8 ]            = { 0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01 };

	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	uint64_t value                    = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_INTEGER_64BIT_SIGNED,
	          test_data,
	          8,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libpff_multi_value_get_value_64bit(
	          multi_value,
	          0,
	          &value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT64(
	 "value",
	 value,
	 (uint64_t) 0x0102030405060708ULL );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_multi_value_get_value_64bit(
	          NULL,
	          0,
	          &value,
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

	result = libpff_multi_value_get_value_64bit(
	          multi_value,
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

	/* Clean up
	 */
	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_multi_value_get_value_filetime function
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_get_value_filetime(
     void )
{
	uint8_t test_data[ 8 ]            = { 0x00, 0x80, 0x3e, 0xd5, 0xde, 0xb1, 0x9d, 0x01 };

	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	uint64_t filetime                 = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_FILETIME,
	          test_data,
	          8,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libpff_multi_value_get_value_filetime(
	          multi_value,
	          0,
	          &filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT64(
	 "filetime",
	 filetime,
	 (uint64_t) 0x019db1ded53e8000ULL );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_multi_value_get_value_filetime(
	          NULL,
	          0,
	          &filetime,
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

	result = libpff_multi_value_get_value_filetime(
	          multi_value,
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

	/* Clean up
	 */
	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_multi_value_get_value_utf8_string_size and string functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_get_value_utf8_string(
     void )
{
	uint8_t ascii_data[ 4 ]           = { 'T', 'e', 's', 't' };
	uint8_t unicode_data[ 8 ]         = { 'T', 0x00, 'e', 0x00, 's', 0x00, 't', 0x00 };
	uint8_t utf8_string[ 16 ];

	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	size_t utf8_string_size           = 0;
	int result                        = 0;

	/* Test ASCII string
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_STRING_ASCII,
	          ascii_data,
	          4,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
	          &utf8_string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 5 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
	          utf8_string,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_string,
	  "Test",
	  5 ),
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_multi_value_get_value_utf8_string_size(
	          NULL,
	          0,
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

	result = libpff_multi_value_get_value_utf8_string_size(
	          multi_value,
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

	result = libpff_multi_value_get_value_utf8_string(
	          NULL,
	          0,
	          utf8_string,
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

	result = libpff_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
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

	/* Test unsupported value type
	 */
	( (libpff_internal_multi_value_t *) multi_value )->value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_BINARY_DATA;

	result = libpff_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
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

	result = libpff_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
	          utf8_string,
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

	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test UTF-16LE string
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_STRING_UNICODE,
	          unicode_data,
	          8,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
	          &utf8_string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 5 );

	result = libpff_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
	          utf8_string,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_string,
	  "Test",
	  5 ),
	 0 );

	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_multi_value_get_value_utf16_string_size and string functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_get_value_utf16_string(
     void )
{
	uint8_t ascii_data[ 4 ]           = { 'T', 'e', 's', 't' };
	uint8_t unicode_data[ 8 ]         = { 'T', 0x00, 'e', 0x00, 's', 0x00, 't', 0x00 };
	uint16_t utf16_string[ 16 ];

	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	size_t utf16_string_size          = 0;
	int result                        = 0;

	/* Test ASCII string
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_STRING_ASCII,
	          ascii_data,
	          4,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
	          &utf16_string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 5 );

	result = libpff_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
	          utf16_string,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) 'T' );

	PFF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 4 ]",
	 utf16_string[ 4 ],
	 (uint16_t) 0 );

	/* Test error cases
	 */
	result = libpff_multi_value_get_value_utf16_string_size(
	          NULL,
	          0,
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

	result = libpff_multi_value_get_value_utf16_string_size(
	          multi_value,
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

	result = libpff_multi_value_get_value_utf16_string(
	          NULL,
	          0,
	          utf16_string,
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

	result = libpff_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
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

	/* Test unsupported value type
	 */
	( (libpff_internal_multi_value_t *) multi_value )->value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_BINARY_DATA;

	result = libpff_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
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

	result = libpff_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
	          utf16_string,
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

	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test UTF-16LE string
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_STRING_UNICODE,
	          unicode_data,
	          8,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
	          &utf16_string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 5 );

	result = libpff_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
	          utf16_string,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) 'T' );

	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_multi_value_get_value_binary_data_size and binary_data functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_get_value_binary_data(
     void )
{
	uint8_t binary_data[ 8 ];
	uint8_t test_data[ 4 ]            = { 0xde, 0xad, 0xbe, 0xef };

	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	size_t binary_data_size           = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_BINARY_DATA,
	          test_data,
	          4,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libpff_multi_value_get_value_binary_data_size(
	          multi_value,
	          0,
	          &binary_data_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_SIZE(
	 "binary_data_size",
	 binary_data_size,
	 (size_t) 4 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          binary_data,
	          8,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  binary_data,
	  test_data,
	  4 ),
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_multi_value_get_value_binary_data_size(
	          NULL,
	          0,
	          &binary_data_size,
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

	result = libpff_multi_value_get_value_binary_data_size(
	          multi_value,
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

	result = libpff_multi_value_get_value_binary_data(
	          NULL,
	          0,
	          binary_data,
	          8,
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

	result = libpff_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          NULL,
	          8,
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

	result = libpff_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          binary_data,
	          2,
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
	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_multi_value_get_value_guid function
 * Returns 1 if successful or 0 if not
 */
int pff_test_multi_value_get_value_guid(
     void )
{
	uint8_t guid[ 16 ];
	uint8_t test_data[ 16 ]           = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

	libcerror_error_t *error          = NULL;
	libpff_multi_value_t *multi_value = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_multi_value_populate(
	          multi_value,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_GUID,
	          test_data,
	          16,
	          LIBPFF_CODEPAGE_WINDOWS_1252 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libpff_multi_value_get_value_guid(
	          multi_value,
	          0,
	          guid,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  guid,
	  test_data,
	  16 ),
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_multi_value_get_value_guid(
	          NULL,
	          0,
	          guid,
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

	result = libpff_multi_value_get_value_guid(
	          multi_value,
	          0,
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

	result = libpff_multi_value_get_value_guid(
	          multi_value,
	          0,
	          guid,
	          8,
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
	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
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
	 "libpff_multi_value_initialize",
	 pff_test_multi_value_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	PFF_TEST_RUN(
	 "libpff_multi_value_free",
	 pff_test_multi_value_free );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "libpff_multi_value_get_number_of_values",
	 pff_test_multi_value_get_number_of_values );

	PFF_TEST_RUN(
	 "libpff_multi_value_get_value",
	 pff_test_multi_value_get_value );

	PFF_TEST_RUN(
	 "libpff_multi_value_get_value_32bit",
	 pff_test_multi_value_get_value_32bit );

	PFF_TEST_RUN(
	 "libpff_multi_value_get_value_64bit",
	 pff_test_multi_value_get_value_64bit );

	PFF_TEST_RUN(
	 "libpff_multi_value_get_value_filetime",
	 pff_test_multi_value_get_value_filetime );

	PFF_TEST_RUN(
	 "libpff_multi_value_get_value_utf8_string",
	 pff_test_multi_value_get_value_utf8_string );

	PFF_TEST_RUN(
	 "libpff_multi_value_get_value_utf16_string",
	 pff_test_multi_value_get_value_utf16_string );

	PFF_TEST_RUN(
	 "libpff_multi_value_get_value_binary_data",
	 pff_test_multi_value_get_value_binary_data );

	PFF_TEST_RUN(
	 "libpff_multi_value_get_value_guid",
	 pff_test_multi_value_get_value_guid );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

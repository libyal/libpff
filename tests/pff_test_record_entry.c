/*
 * Library record_entry type test program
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
#include "pff_test_libuna.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_record_entry.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_record_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_initialize(
     void )
{
	libcerror_error_t *error            = NULL;
	libpff_record_entry_t *record_entry = NULL;
	int result                          = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 1;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
#endif

	/* Test regular cases
	 */
	result = libpff_record_entry_initialize(
	          &record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "record_entry",
	 record_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "record_entry",
	 record_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_record_entry_initialize(
	          NULL,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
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

	record_entry = (libpff_record_entry_t *) 0x12345678UL;

	result = libpff_record_entry_initialize(
	          &record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
	          &error );

	record_entry = NULL;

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
		/* Test libpff_record_entry_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_record_entry_initialize(
		          &record_entry,
		          LIBPFF_CODEPAGE_WINDOWS_1251,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( record_entry != NULL )
			{
				libpff_internal_record_entry_free(
				 (libpff_internal_record_entry_t **) &record_entry,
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
			 "record_entry",
			 record_entry );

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
		/* Test libpff_record_entry_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_record_entry_initialize(
		          &record_entry,
		          LIBPFF_CODEPAGE_WINDOWS_1251,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( record_entry != NULL )
			{
				libpff_internal_record_entry_free(
				 (libpff_internal_record_entry_t **) &record_entry,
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
			 "record_entry",
			 record_entry );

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
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &record_entry,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

/* Tests the libpff_record_entry_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_free(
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

/* Tests the libpff_internal_record_entry_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_internal_record_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_internal_record_entry_free(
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

/* Tests the libpff_record_entry_clone function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_clone(
     void )
{
	libcerror_error_t *error                        = NULL;
	libpff_record_entry_t *destination_record_entry = NULL;
	libpff_record_entry_t *source_record_entry      = NULL;
	int result                                      = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 2;
	int number_of_memcpy_fail_tests                 = 2;
	int test_number                                 = 0;
#endif

	/* Initialize test
	 */
	result = libpff_record_entry_initialize(
	          &source_record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "source_record_entry",
	 source_record_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libpff_record_entry_clone(
	          &destination_record_entry,
	          source_record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_record_entry",
	 destination_record_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &destination_record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_record_entry",
	 destination_record_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_record_entry_clone(
	          &destination_record_entry,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "destination_record_entry",
	 destination_record_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_record_entry_clone(
	          NULL,
	          source_record_entry,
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

	destination_record_entry = (libpff_record_entry_t *) 0x12345678UL;

	result = libpff_record_entry_clone(
	          &destination_record_entry,
	          source_record_entry,
	          &error );

	destination_record_entry = NULL;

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
		/* Test libpff_record_entry_clone with malloc failing in libpff_record_entry_initialize
		 * Test libpff_record_entry_clone with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_record_entry_clone(
		          &destination_record_entry,
		          source_record_entry,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( destination_record_entry != NULL )
			{
				libpff_internal_record_entry_free(
				 (libpff_internal_record_entry_t **) &destination_record_entry,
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
			 "destination_record_entry",
			 destination_record_entry );

			PFF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libpff_record_entry_clone with memcpy failing
		 */
		pff_test_memcpy_attempts_before_fail = test_number;

		result = libpff_record_entry_clone(
		          &destination_record_entry,
		          source_record_entry,
		          &error );

		if( pff_test_memcpy_attempts_before_fail != -1 )
		{
			pff_test_memcpy_attempts_before_fail = -1;

			if( destination_record_entry != NULL )
			{
				libpff_internal_record_entry_free(
				 (libpff_internal_record_entry_t **) &destination_record_entry,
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
			 "destination_record_entry",
			 destination_record_entry );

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
	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &source_record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "source_record_entry",
	 source_record_entry );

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
	if( destination_record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &destination_record_entry,
		 NULL );
	}
	if( source_record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &source_record_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_entry_type function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_entry_type(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	uint32_t entry_type      = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO add test that returns entry type
 */
	result = libpff_record_entry_get_entry_type(
	          record_entry,
	          &entry_type,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_record_entry_get_entry_type(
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

	result = libpff_record_entry_get_entry_type(
	          record_entry,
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

/* Tests the libpff_record_entry_get_value_type function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_value_type(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	uint32_t value_type      = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_type(
	          NULL,
	          &value_type,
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

	result = libpff_record_entry_get_value_type(
	          record_entry,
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

/* Tests the libpff_record_entry_get_name_to_id_map_entry function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_name_to_id_map_entry(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	int result                                          = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_name_to_id_map_entry(
	          NULL,
	          &name_to_id_map_entry,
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

	result = libpff_record_entry_get_name_to_id_map_entry(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_size(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_size(
	          NULL,
	          &data_size,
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

	result = libpff_record_entry_get_data_size(
	          record_entry,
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

/* Tests the libpff_record_entry_get_value_data function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_value_data(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	uint8_t *value_data      = NULL;
	size_t value_data_size   = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_data(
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

	result = libpff_record_entry_get_value_data(
	          record_entry,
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

	result = libpff_record_entry_get_value_data(
	          record_entry,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_set_value_data function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_set_value_data(
     void )
{
	uint8_t value_data[ 32 ];

	libcerror_error_t *error            = NULL;
	libpff_record_entry_t *record_entry = NULL;
	int result                          = 0;

	/* Initialize test
	 */
	result = libpff_record_entry_initialize(
	          &record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "record_entry",
	 record_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libpff_record_entry_set_value_data(
	          record_entry,
	          (uint8_t *) "test value",
	          11,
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
	result = libpff_record_entry_set_value_data(
	          NULL,
	          value_data,
	          32,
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

	result = libpff_record_entry_set_value_data(
	          record_entry,
	          NULL,
	          32,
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

	result = libpff_record_entry_set_value_data(
	          record_entry,
	          value_data,
	          (size_t) SSIZE_MAX + 1,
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
	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "record_entry",
	 record_entry );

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
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &record_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_data function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data(
     libpff_record_entry_t *record_entry )
{
	uint8_t data[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data(
	          NULL,
	          data,
	          32,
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

	result = libpff_record_entry_get_data(
	          record_entry,
	          NULL,
	          32,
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

	result = libpff_record_entry_get_data(
	          record_entry,
	          data,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libpff_record_entry_get_data_as_boolean function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_boolean(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	uint8_t value_boolean    = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_boolean(
	          NULL,
	          &value_boolean,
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

	result = libpff_record_entry_get_data_as_boolean(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_as_16bit_integer function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_16bit_integer(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	uint16_t value_16bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_16bit_integer(
	          NULL,
	          &value_16bit,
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

	result = libpff_record_entry_get_data_as_16bit_integer(
	          record_entry,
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
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &record_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_data_as_32bit_integer function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_32bit_integer(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	uint32_t value_32bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_32bit_integer(
	          NULL,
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

	result = libpff_record_entry_get_data_as_32bit_integer(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_as_64bit_integer function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_64bit_integer(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_64bit_integer(
	          NULL,
	          &value_64bit,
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

	result = libpff_record_entry_get_data_as_64bit_integer(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_as_filetime function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_filetime(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	uint64_t filetime        = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_filetime(
	          NULL,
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

	result = libpff_record_entry_get_data_as_filetime(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_as_floatingtime function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_floatingtime(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	uint64_t floatingtime    = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_floatingtime(
	          NULL,
	          &floatingtime,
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

	result = libpff_record_entry_get_data_as_floatingtime(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_as_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_size(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	size64_t value_size      = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_size(
	          NULL,
	          &value_size,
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

	result = libpff_record_entry_get_data_as_size(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_as_floating_point function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_floating_point(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error    = NULL;
	double value_floating_point = 0.0;
	int result                  = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_floating_point(
	          NULL,
	          &value_floating_point,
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

	result = libpff_record_entry_get_data_as_floating_point(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_as_utf8_string_size_with_codepage function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_utf8_string_size_with_codepage(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_utf8_string_size_with_codepage(
	          NULL,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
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

	result = libpff_record_entry_get_data_as_utf8_string_size_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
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

/* Tests the libpff_record_entry_get_data_as_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_utf8_string_size(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_utf8_string_size(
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

	result = libpff_record_entry_get_data_as_utf8_string_size(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_as_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_utf8_string(
     libpff_record_entry_t *record_entry )
{
	uint8_t utf8_string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_utf8_string(
	          NULL,
	          utf8_string,
	          32,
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

	result = libpff_record_entry_get_data_as_utf8_string(
	          record_entry,
	          NULL,
	          32,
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

	result = libpff_record_entry_get_data_as_utf8_string(
	          record_entry,
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libpff_record_entry_get_data_as_utf16_string_size_with_codepage function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_utf16_string_size_with_codepage(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_utf16_string_size_with_codepage(
	          NULL,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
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

	result = libpff_record_entry_get_data_as_utf16_string_size_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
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

/* Tests the libpff_record_entry_get_data_as_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_utf16_string_size(
     libpff_record_entry_t *record_entry )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_utf16_string_size(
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

	result = libpff_record_entry_get_data_as_utf16_string_size(
	          record_entry,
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

/* Tests the libpff_record_entry_get_data_as_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_utf16_string(
     libpff_record_entry_t *record_entry )
{
	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_utf16_string(
	          NULL,
	          utf16_string,
	          32,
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

	result = libpff_record_entry_get_data_as_utf16_string(
	          record_entry,
	          NULL,
	          32,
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

	result = libpff_record_entry_get_data_as_utf16_string(
	          record_entry,
	          utf16_string,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libpff_record_entry_get_data_as_guid function
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_get_data_as_guid(
     libpff_record_entry_t *record_entry )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_record_entry_get_data_as_guid(
	          NULL,
	          guid_data,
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

	result = libpff_record_entry_get_data_as_guid(
	          record_entry,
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

	result = libpff_record_entry_get_data_as_guid(
	          record_entry,
	          guid_data,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libpff_record_entry_read_buffer and seek_offset functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_read_and_seek(
     void )
{
	uint8_t buffer[ 16 ];
	uint8_t test_data[ 8 ]              = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };

	libcerror_error_t *error            = NULL;
	libpff_record_entry_t *record_entry = NULL;
	off64_t offset                      = 0;
	ssize_t read_count                  = 0;
	int result                          = 0;

	/* Initialize test
	 */
	result = libpff_record_entry_initialize(
	          &record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_set_value_data(
	          record_entry,
	          test_data,
	          8,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular seek and read cases
	 */
	read_count = libpff_record_entry_read_buffer(
	              record_entry,
	              buffer,
	              4,
	              &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 0x01 );

	offset = libpff_record_entry_seek_offset(
	          record_entry,
	          2,
	          SEEK_CUR,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 6 );

	read_count = libpff_record_entry_read_buffer(
	              record_entry,
	              buffer,
	              8,
	              &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 0x07 );

	offset = libpff_record_entry_seek_offset(
	          record_entry,
	          -4,
	          SEEK_END,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 4 );

	offset = libpff_record_entry_seek_offset(
	          record_entry,
	          0,
	          SEEK_SET,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	/* Test error cases
	 */
	read_count = libpff_record_entry_read_buffer(
	              NULL,
	              buffer,
	              4,
	              &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libpff_record_entry_read_buffer(
	              record_entry,
	              NULL,
	              4,
	              &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libpff_record_entry_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libpff_record_entry_seek_offset(
	          record_entry,
	          -1,
	          SEEK_SET,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libpff_record_entry_seek_offset(
	          record_entry,
	          0,
	          -1,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &record_entry,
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
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &record_entry,
		 NULL );
	}
	return( 0 );
}

/* Helper to replace the value data on a record entry for testing
 * Returns 1 if successful or -1 on error
 */
int pff_test_record_entry_replace_value_data(
     libpff_record_entry_t *record_entry,
     uint32_t value_type,
     const uint8_t *value_data,
     size_t value_data_size,
     libcerror_error_t **error )
{
	libpff_internal_record_entry_t *internal_entry = NULL;

	internal_entry = (libpff_internal_record_entry_t *) record_entry;

	if( internal_entry->value_data != NULL )
	{
		memory_free(
		 internal_entry->value_data );

		internal_entry->value_data        = NULL;
		internal_entry->value_data_size   = 0;
		internal_entry->value_data_offset = 0;
	}
	internal_entry->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	internal_entry->identifier.value_type = value_type;

	return( libpff_record_entry_set_value_data(
	         record_entry,
	         value_data,
	         value_data_size,
	         error ) );
}

/* Tests typed value conversions, string comparisons, object identifier and multi-value extraction
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_typed_values(
     void )
{
	uint8_t bool_data[ 1 ]       = { 0x01 };
	uint8_t int16_data[ 2 ]      = { 0x34, 0x12 };
	uint8_t int32_data[ 4 ]      = { 0x78, 0x56, 0x34, 0x12 };
	uint8_t int64_data[ 8 ]      = { 0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01 };
	uint8_t float32_data[ 4 ]    = { 0x00, 0x00, 0x80, 0x3f };
	uint8_t float64_data[ 8 ]    = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x3f };
	uint8_t ascii_data[ 4 ]      = { 'T', 'e', 's', 't' };
	uint8_t unicode_data[ 8 ]    = { 'T', 0x00, 'e', 0x00, 's', 0x00, 't', 0x00 };
	uint8_t guid_data[ 16 ]      = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	uint8_t mv_int32_data[ 8 ]   = { 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00 };
	uint8_t mv_str_data[ 20 ]    = {
		0x02, 0x00, 0x00, 0x00,
		0x0c, 0x00, 0x00, 0x00,
		0x10, 0x00, 0x00, 0x00,
		'A', 'B', 'C', 0x00,
		'D', 'E', 'F', 0x00 };
	uint8_t utf8_buf[ 16 ];
	uint16_t utf16_buf[ 16 ];
	uint16_t utf16_match[ 5 ]    = { 'T', 'e', 's', 't', 0 };
	uint8_t guid_buf[ 16 ];

	libcerror_error_t *error                        = NULL;
	libpff_internal_record_entry_t *internal_entry  = NULL;
	libpff_multi_value_t *multi_value               = NULL;
	libpff_record_entry_t *record_entry             = NULL;
	double floating_point                           = 0.0;
	size64_t value_size                             = 0;
	size_t string_size                              = 0;
	uint64_t value_64bit                            = 0;
	uint32_t object_identifier                      = 0;
	uint32_t value_32bit                            = 0;
	uint16_t value_16bit                            = 0;
	uint8_t value_boolean                           = 0;
	int number_of_values                            = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	result = libpff_record_entry_initialize(
	          &record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_entry = (libpff_internal_record_entry_t *) record_entry;

	/* Boolean
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_BOOLEAN,
	          bool_data,
	          1,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_boolean(
	          record_entry,
	          &value_boolean,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT8(
	 "value_boolean",
	 value_boolean,
	 1 );

	/* 16-bit integer
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_INTEGER_16BIT_SIGNED,
	          int16_data,
	          2,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_16bit_integer(
	          record_entry,
	          &value_16bit,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT16(
	 "value_16bit",
	 value_16bit,
	 0x1234 );

	/* 32-bit integer and size
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          int32_data,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_32bit_integer(
	          record_entry,
	          &value_32bit,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x12345678UL );

	result = libpff_record_entry_get_data_as_size(
	          record_entry,
	          &value_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT64(
	 "value_size",
	 value_size,
	 (uint64_t) 0x12345678ULL );

	/* 64-bit integer, filetime, floatingtime, size
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_INTEGER_64BIT_SIGNED,
	          int64_data,
	          8,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_64bit_integer(
	          record_entry,
	          &value_64bit,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_size(
	          record_entry,
	          &value_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_entry->identifier.value_type = LIBPFF_VALUE_TYPE_FILETIME;

	result = libpff_record_entry_get_data_as_filetime(
	          record_entry,
	          &value_64bit,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_entry->identifier.value_type = LIBPFF_VALUE_TYPE_FLOATINGTIME;

	result = libpff_record_entry_get_data_as_floatingtime(
	          record_entry,
	          &value_64bit,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 32-bit float and 64-bit double
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_FLOAT_32BIT,
	          float32_data,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_floating_point(
	          record_entry,
	          &floating_point,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_DOUBLE_64BIT,
	          float64_data,
	          8,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_floating_point(
	          record_entry,
	          &floating_point,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* ASCII string & UTF-8/UTF-16 getters + compare
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_STRING_ASCII,
	          ascii_data,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_utf8_string_size_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          &string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_utf8_string_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          utf8_buf,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          (const uint8_t *) "Test",
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          (const uint8_t *) "Other",
	          5,
	          &error );

	PFF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_get_data_as_utf16_string_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          utf16_buf,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          utf16_match,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	/* Unicode string
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_STRING_UNICODE,
	          unicode_data,
	          8,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          (const uint8_t *) "Test",
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage(
	          record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          utf16_match,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	/* GUID and object identifier
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_GUID,
	          guid_data,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_data_as_guid(
	          record_entry,
	          guid_buf,
	          16,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_entry->identifier.value_type = LIBPFF_VALUE_TYPE_OBJECT;

	/* Unsupported value data size (16 != 8)
	 */
	result = libpff_record_entry_copy_object_identifier(
	          record_entry,
	          &object_identifier,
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

	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_OBJECT,
	          guid_data,
	          8,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_copy_object_identifier(
	          record_entry,
	          &object_identifier,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT32(
	 "object_identifier",
	 object_identifier,
	 (uint32_t) 0x03020100UL );

	/* Multi-value fixed-size (32-bit integers)
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_INTEGER_32BIT_SIGNED,
	          mv_int32_data,
	          8,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_multi_value(
	          record_entry,
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_multi_value_get_number_of_values(
	          multi_value,
	          &number_of_values,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libpff_multi_value_free(
	 &multi_value,
	 NULL );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 2 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Multi-value variable-size (ASCII strings)
	 */
	result = pff_test_record_entry_replace_value_data(
	          record_entry,
	          LIBPFF_VALUE_TYPE_MULTI_VALUE_STRING_ASCII,
	          mv_str_data,
	          20,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_get_multi_value(
	          record_entry,
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	 2 );

	libpff_multi_value_free(
	 &multi_value,
	 NULL );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Error cases for compare, copy_object_identifier, get_multi_value
	 */
	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage(
	          NULL,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          (const uint8_t *) "Test",
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage(
	          NULL,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          utf16_match,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_record_entry_copy_object_identifier(
	          NULL,
	          &object_identifier,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_record_entry_get_multi_value(
	          NULL,
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &record_entry,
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
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &record_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests string comparisons, codepage getters, GUID, object identifier, multi-value edge cases, and stream/list errors
 * Returns 1 if successful or 0 if not
 */
int pff_test_record_entry_compare_and_multi_value(
     void )
{
	uint8_t utf8_hi[ 3 ]            = { 'H', 'i', 0 };
	uint16_t utf16_hi[ 3 ]          = { 'H', 'i', 0 };
	uint8_t u16le_hi[ 6 ]           = { 'H', 0, 'i', 0, 0, 0 };
	uint8_t guid_data[ 16 ]         = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
	uint8_t obj_data[ 8 ]           = { 0x24, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t mv_i16[ 4 ]             = { 0x01, 0x00, 0x02, 0x00 };
	uint8_t mv_i32[ 8 ]             = { 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00 };
	uint8_t mv_i64[ 8 ]             = { 1, 2, 3, 4, 5, 6, 7, 8 };
	uint8_t mv_bad_align[ 3 ]       = { 1, 2, 3 };
	uint8_t mv_str_valid[ 16 ]      = { 2, 0, 0, 0, 12, 0, 0, 0, 14, 0, 0, 0, 'A', 0, 'B', 0 };
	uint8_t mv_str_short[ 2 ]       = { 1, 0 };
	uint8_t mv_str_trunc[ 6 ]       = { 2, 0, 0, 0, 12, 0 };
	uint8_t mv_str_oob[ 8 ]         = { 1, 0, 0, 0, 99, 0, 0, 0 };
	uint8_t mv_str_decr[ 16 ]       = { 2, 0, 0, 0, 14, 0, 0, 0, 12, 0, 0, 0, 'A', 0, 'B', 0 };
	uint8_t out_utf8[ 32 ];
	uint16_t out_utf16[ 32 ];
	uint8_t out_guid[ 16 ];

	libcerror_error_t *error              = NULL;
	libpff_internal_record_entry_t *ire   = NULL;
	libpff_multi_value_t *multi_value     = NULL;
	libpff_record_entry_t *record_entry   = NULL;
	uint32_t obj_id                       = 0;
	int result                            = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int test_number                       = 0;
#endif

	result = libpff_record_entry_initialize(
	          &record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = 0x0037;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;

	/* Compare on empty value_data returns 0
	 */
	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( record_entry, 1252, utf8_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( record_entry, 1252, utf16_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	/* Error cases for compare_value_with_utf8/utf16
	 */
	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( NULL, 1252, utf8_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( record_entry, 1252, NULL, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( record_entry, 1252, utf8_hi, (size_t) SSIZE_MAX + 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( NULL, 1252, utf16_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( record_entry, 1252, NULL, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( record_entry, 1252, utf16_hi, (size_t) SSIZE_MAX + 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* ASCII value_data ("Hi") across codepages 1252, 65001 (UTF-8), 65000 (UTF-7), 1200 (no zero bytes)
	 */
	result = libpff_record_entry_set_value_data( record_entry, utf8_hi, 3, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( record_entry, 1252, utf8_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( record_entry, 65001, utf8_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( record_entry, 65000, utf8_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( record_entry, 1200, utf8_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( record_entry, 1252, utf16_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( record_entry, 65001, utf16_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( record_entry, 65000, utf16_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( record_entry, 1200, utf16_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	/* Test get_data_as_utf8/utf16_string_with_codepage
	 */
	result = libpff_record_entry_get_data_as_utf8_string_with_codepage( record_entry, 1252, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_data_as_utf8_string_with_codepage( NULL, 1252, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_record_entry_get_data_as_utf8_string_with_codepage( record_entry, 1252, out_utf8, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_record_entry_get_data_as_utf16_string_with_codepage( record_entry, 1252, out_utf16, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_data_as_utf16_string_with_codepage( NULL, 1252, out_utf16, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_record_entry_get_data_as_utf16_string_with_codepage( record_entry, 1252, out_utf16, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* UTF-16LE value_data with ASCII+1200 (contains zero bytes) AND STRING_UNICODE
	 */
	memory_free( ire->value_data );
	ire->value_data      = NULL;
	ire->value_data_size = 0;

	result = libpff_record_entry_set_value_data( record_entry, u16le_hi, 6, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( record_entry, 1200, utf8_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );
	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( record_entry, 1200, utf16_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_UNICODE;
	result = libpff_record_entry_compare_value_with_utf8_string_with_codepage( record_entry, 1252, utf8_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );
	result = libpff_record_entry_compare_value_with_utf16_string_with_codepage( record_entry, 1252, utf16_hi, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, LIBUNA_COMPARE_EQUAL );

	/* Test GUID getter (valid, wrong size, wrong type, buffer too small)
	 */
	memory_free( ire->value_data );
	ire->value_data      = NULL;
	ire->value_data_size = 0;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_GUID;

	result = libpff_record_entry_set_value_data( record_entry, guid_data, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_record_entry_get_data_as_guid( record_entry, out_guid, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_data_as_guid( record_entry, out_guid, 8, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_record_entry_get_data_as_guid( record_entry, NULL, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	ire->value_data_size = 8;
	result = libpff_record_entry_get_data_as_guid( record_entry, out_guid, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	ire->value_data_size = 16;

	/* Test copy_object_identifier (valid, wrong type, short data, NULL args)
	 */
	memory_free( ire->value_data );
	ire->value_data      = NULL;
	ire->value_data_size = 0;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_OBJECT;

	result = libpff_record_entry_set_value_data( record_entry, obj_data, 8, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_record_entry_copy_object_identifier( record_entry, &obj_id, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_UINT32( "obj_id", obj_id, 0x200024 );

	result = libpff_record_entry_copy_object_identifier( NULL, &obj_id, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_record_entry_copy_object_identifier( record_entry, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	ire->value_data_size = 2;
	result = libpff_record_entry_copy_object_identifier( record_entry, &obj_id, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	ire->value_data_size = 8;

	/* Test get_multi_value across all fixed and variable types and error cases
	 */
	result = libpff_record_entry_get_multi_value( NULL, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_record_entry_get_multi_value( record_entry, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	/* Non-multi-value type fails
	 */
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Empty value_data returns 0
	 */
	memory_free( ire->value_data );
	ire->value_data      = NULL;
	ire->value_data_size = 0;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_INTEGER_16BIT_SIGNED;
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	/* 16-bit, 32-bit, 64-bit, FILETIME, GUID fixed multi-values
	 */
	result = libpff_record_entry_set_value_data( record_entry, mv_i16, 4, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	/* Already-set multi_value error
	 */
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_multi_value_free( &multi_value, &error );

	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_INTEGER_32BIT_SIGNED;
	result = libpff_record_entry_set_value_data( record_entry, mv_i32, 8, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_multi_value_free( &multi_value, &error );

	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_INTEGER_64BIT_SIGNED;
	result = libpff_record_entry_set_value_data( record_entry, mv_i64, 8, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_multi_value_free( &multi_value, &error );

	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_FILETIME;
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_multi_value_free( &multi_value, &error );

	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_GUID;
	result = libpff_record_entry_set_value_data( record_entry, guid_data, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_multi_value_free( &multi_value, &error );

	/* Misaligned fixed multi-value & unsupported multi-value type
	 */
	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_INTEGER_32BIT_SIGNED;
	result = libpff_record_entry_set_value_data( record_entry, mv_bad_align, 3, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_FLAG | 0x00ff;
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Variable-width multi-value: valid + short + truncated + OOB + decreasing offsets
	 */
	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_STRING_ASCII;
	result = libpff_record_entry_set_value_data( record_entry, mv_str_valid, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_multi_value_free( &multi_value, &error );

	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_STRING_UNICODE;
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_multi_value_free( &multi_value, &error );

	ire->identifier.value_type = LIBPFF_VALUE_TYPE_MULTI_VALUE_BINARY_DATA;
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_multi_value_free( &multi_value, &error );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			if( multi_value != NULL )
			{
				libpff_multi_value_free( &multi_value, NULL );
			}
		}
		else
		{
			PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
			libcerror_error_free( &error );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	result = libpff_record_entry_set_value_data( record_entry, mv_str_short, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	result = libpff_record_entry_set_value_data( record_entry, mv_str_trunc, 6, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	result = libpff_record_entry_set_value_data( record_entry, mv_str_oob, 8, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	result = libpff_record_entry_set_value_data( record_entry, mv_str_decr, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_entry_get_multi_value( record_entry, &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test set_value_data_from_stream & set_value_data_from_list error cases
	 */
	result = libpff_record_entry_set_value_data_from_stream( NULL, NULL, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_record_entry_set_value_data_from_stream( record_entry, NULL, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	memory_free( ire->value_data );
	ire->value_data = NULL;
	ire->value_data_size = 0;
	result = libpff_record_entry_set_value_data_from_stream( record_entry, NULL, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_record_entry_set_value_data_from_list( record_entry, NULL, NULL, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libpff_internal_record_entry_free(
	 (libpff_internal_record_entry_t **) &record_entry,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &record_entry,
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
#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	libcerror_error_t *error            = NULL;
	libpff_record_entry_t *record_entry = NULL;
	int result                          = 0;

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	PFF_TEST_UNREFERENCED_PARAMETER( argc )
	PFF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "libpff_record_entry_initialize",
	 pff_test_record_entry_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	PFF_TEST_RUN(
	 "libpff_record_entry_free",
	 pff_test_record_entry_free );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "libpff_internal_record_entry_free",
	 pff_test_internal_record_entry_free );

	PFF_TEST_RUN(
	 "libpff_record_entry_clone",
	 pff_test_record_entry_clone );

	PFF_TEST_RUN(
	 "libpff_record_entry_set_value_data",
	 pff_test_record_entry_set_value_data );

	/* TODO: add tests for libpff_record_entry_set_value_data_from_list
	 */

	/* TODO: add tests for libpff_record_entry_set_value_data_from_stream
	 */

	PFF_TEST_RUN(
	 "libpff_record_entry_read_and_seek",
	 pff_test_record_entry_read_and_seek );

	PFF_TEST_RUN(
	 "libpff_record_entry_typed_values",
	 pff_test_record_entry_typed_values );

	PFF_TEST_RUN(
	 "libpff_record_entry_compare_and_multi_value",
	 pff_test_record_entry_compare_and_multi_value );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize test
	 */
	result = libpff_record_entry_initialize(
	          &record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1251,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "record_entry",
	 record_entry );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_record_entry_set_value_data(
	          record_entry,
	          (uint8_t *) "test value",
	          11,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_entry_type",
	 pff_test_record_entry_get_entry_type,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_value_type",
	 pff_test_record_entry_get_value_type,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_name_to_id_map_entry",
	 pff_test_record_entry_get_name_to_id_map_entry,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_size",
	 pff_test_record_entry_get_data_size,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_value_data",
	 pff_test_record_entry_get_value_data,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data",
	 pff_test_record_entry_get_data,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_boolean",
	 pff_test_record_entry_get_data_as_boolean,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_16bit_integer",
	 pff_test_record_entry_get_data_as_16bit_integer,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_32bit_integer",
	 pff_test_record_entry_get_data_as_32bit_integer,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_64bit_integer",
	 pff_test_record_entry_get_data_as_64bit_integer,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_filetime",
	 pff_test_record_entry_get_data_as_filetime,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_floatingtime",
	 pff_test_record_entry_get_data_as_floatingtime,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_size",
	 pff_test_record_entry_get_data_as_size,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_floating_point",
	 pff_test_record_entry_get_data_as_floating_point,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_utf8_string_size_with_codepage",
	 pff_test_record_entry_get_data_as_utf8_string_size_with_codepage,
	 record_entry );

	/* TODO: add tests for libpff_record_entry_get_data_as_utf8_string_with_codepage
	 */

	/* TODO: add tests for libpff_record_entry_compare_value_with_utf8_string_with_codepage
	 */

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_utf8_string_size",
	 pff_test_record_entry_get_data_as_utf8_string_size,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_utf8_string",
	 pff_test_record_entry_get_data_as_utf8_string,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_utf16_string_size_with_codepage",
	 pff_test_record_entry_get_data_as_utf16_string_size_with_codepage,
	 record_entry );

	/* TODO: add tests for libpff_record_entry_get_data_as_utf16_string_with_codepage
	 */

	/* TODO: add tests for libpff_record_entry_compare_value_with_utf16_string_with_codepage
	 */

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_utf16_string_size",
	 pff_test_record_entry_get_data_as_utf16_string_size,
	 record_entry );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_utf16_string",
	 pff_test_record_entry_get_data_as_utf16_string,
	 record_entry );


	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_record_entry_get_data_as_guid",
	 pff_test_record_entry_get_data_as_guid,
	 record_entry );

	/* TODO: add tests for libpff_record_entry_copy_object_identifier
	 */

	/* TODO: add tests for libpff_record_entry_get_multi_value
	 */

	/* Clean up
	 */
	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "record_entry",
	 record_entry );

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
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &record_entry,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_FAILURE );
}


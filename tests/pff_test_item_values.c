/*
 * Library item_values type test program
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
#include "../libpff/libpff_item_values.h"
#include "../libpff/libpff_name_to_id_map.h"
#include "../libpff/libpff_record_entry.h"
#include "../libpff/libpff_table.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_item_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_values_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libpff_item_values_t *item_values = NULL;
	int result                        = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libpff_item_values_initialize(
	          &item_values,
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
	 "item_values",
	 item_values );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_item_values_free(
	          &item_values,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item_values",
	 item_values );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libpff_item_values_initialize(
	          NULL,
	          0,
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

	item_values = (libpff_item_values_t *) 0x12345678UL;

	result = libpff_item_values_initialize(
	          &item_values,
	          0,
	          0,
	          0,
	          0,
	          &error );

	item_values = NULL;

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
		/* Test libpff_item_values_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = libpff_item_values_initialize(
		          &item_values,
		          0,
		          0,
		          0,
		          0,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( item_values != NULL )
			{
				libpff_item_values_free(
				 &item_values,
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
			 "item_values",
			 item_values );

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
		/* Test libpff_item_values_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = libpff_item_values_initialize(
		          &item_values,
		          0,
		          0,
		          0,
		          0,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( item_values != NULL )
			{
				libpff_item_values_free(
				 &item_values,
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
			 "item_values",
			 item_values );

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
	if( item_values != NULL )
	{
		libpff_item_values_free(
		 &item_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_item_values_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_item_values_free(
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

/* Tests the libpff_item_values_read function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_values_read(
     void )
{
	libcerror_error_t *error          = NULL;
	libpff_item_values_t *item_values = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libpff_item_values_initialize(
	          &item_values,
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
	 "item_values",
	 item_values );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
/* TODO implement
 */

	/* Test error cases
	 */
	result = libpff_item_values_read(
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

/* TODO implement
 */

	result = libpff_item_values_read(
	          item_values,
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

	/* Clean up
	 */
	result = libpff_item_values_free(
	          &item_values,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item_values",
	 item_values );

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
	if( item_values != NULL )
	{
		libpff_item_values_free(
		 &item_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_item_values_get_number_of_record_sets function
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_values_get_number_of_record_sets(
     libpff_item_values_t *item_values )
{
	libcerror_error_t *error  = NULL;
	int number_of_record_sets = 0;
	int result                = 0;

	/* Test regular cases
	 */
/* TODO implement
	result = libpff_item_values_get_number_of_record_sets(
	          item_values,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &number_of_record_sets,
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
	result = libpff_item_values_get_number_of_record_sets(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &number_of_record_sets,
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

/* TODO implement
 */

	result = libpff_item_values_get_number_of_record_sets(
	          item_values,
	          NULL,
	          NULL,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests libpff_item_values_clone_copy and record entry getters by type, UTF-8 name, and UTF-16 name
 * Returns 1 if successful or 0 if not
 */
int pff_test_item_values_record_entries(
     void )
{
	uint8_t name_utf16le[ 8 ]                                  = { 'P', 0x00, 'r', 0x00, 'o', 0x00, 'p', 0x00 };
	uint16_t utf16_name[ 5 ]                                   = { 'P', 'r', 'o', 'p', 0 };

	libcerror_error_t *error                                   = NULL;
	libpff_internal_name_to_id_map_entry_t *internal_map_entry = NULL;
	libpff_internal_record_entry_t *internal_record_entry      = NULL;
	libpff_item_values_t *cloned_item_values                   = NULL;
	libpff_item_values_t *item_values                          = NULL;
	libpff_name_to_id_map_entry_t *map_entry                   = NULL;
	libpff_record_entry_t *record_entry                        = NULL;
	void *memcpy_result                                        = NULL;
	int number_of_record_sets                                  = 0;
	int result                                                 = 0;

	/* Initialize test with a populated table
	 */
	result = libpff_item_values_initialize(
	          &item_values,
	          0x20,
	          0x40,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_table_initialize(
	          &( item_values->table ),
	          0x20,
	          0x40,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_table_resize_record_entries(
	          item_values->table,
	          1,
	          1,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_name_to_id_map_entry_initialize(
	          &map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_map_entry                  = (libpff_internal_name_to_id_map_entry_t *) map_entry;
	internal_map_entry->identifier      = 0x8001;
	internal_map_entry->type            = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;
	internal_map_entry->value_size      = 8;
	internal_map_entry->is_ascii_string = 0;
	internal_map_entry->string_value    = (uint8_t *) memory_allocate( 8 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "string_value",
	 internal_map_entry->string_value );

	memcpy_result = memory_copy(
	                 internal_map_entry->string_value,
	                 name_utf16le,
	                 8 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libpff_table_get_record_entry_by_index(
	          item_values->table,
	          0,
	          0,
	          &record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_record_entry                        = (libpff_internal_record_entry_t *) record_entry;
	internal_record_entry->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	internal_record_entry->identifier.entry_type = 0x8001;
	internal_record_entry->identifier.value_type = LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED;
	internal_record_entry->name_to_id_map_entry  = internal_map_entry;
	record_entry                                 = NULL;

	/* Test libpff_item_values_clone_copy
	 */
	result = libpff_item_values_initialize(
	          &cloned_item_values,
	          0,
	          0,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_item_values_clone_copy(
	          cloned_item_values,
	          item_values,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_item_values_clone_copy(
	          NULL,
	          item_values,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_item_values_clone_copy(
	          cloned_item_values,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test getters on populated item_values
	 */
	result = libpff_item_values_get_number_of_record_sets(
	          item_values,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &number_of_record_sets,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "number_of_record_sets",
	 number_of_record_sets,
	 1 );

	result = libpff_item_values_get_record_entry_by_type(
	          item_values,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0x8001,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          &record_entry,
	          LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "record_entry",
	 record_entry );

	record_entry = NULL;

	result = libpff_item_values_get_record_entry_by_utf8_name(
	          item_values,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          (const uint8_t *) "Prop",
	          4,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          &record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "record_entry",
	 record_entry );

	record_entry = NULL;

	result = libpff_item_values_get_record_entry_by_utf16_name(
	          item_values,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          utf16_name,
	          4,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          &record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "record_entry",
	 record_entry );

	record_entry = NULL;

	/* Error cases
	 */
	result = libpff_item_values_get_record_entry_by_type(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0x8001,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          &record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_item_values_get_record_entry_by_utf8_name(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          (const uint8_t *) "Prop",
	          4,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          &record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_item_values_get_record_entry_by_utf16_name(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          utf16_name,
	          4,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          &record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libpff_item_values_free(
	          &cloned_item_values,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_item_values_free(
	          &item_values,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_name_to_id_map_entry_free(
	          &map_entry,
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
	if( cloned_item_values != NULL )
	{
		libpff_item_values_free(
		 &cloned_item_values,
		 NULL );
	}
	if( item_values != NULL )
	{
		libpff_item_values_free(
		 &item_values,
		 NULL );
	}
	if( map_entry != NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &map_entry,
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
	libcerror_error_t *error          = NULL;
	libpff_item_values_t *item_values = NULL;
	int result                        = 0;

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	PFF_TEST_UNREFERENCED_PARAMETER( argc )
	PFF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "libpff_item_values_initialize",
	 pff_test_item_values_initialize );

	PFF_TEST_RUN(
	 "libpff_item_values_free",
	 pff_test_item_values_free );

	/* TODO: add tests for libpff_item_values_clone_copy
	 */

	PFF_TEST_RUN(
	 "libpff_item_values_read",
	 pff_test_item_values_read );

	PFF_TEST_RUN(
	 "libpff_item_values_record_entries",
	 pff_test_item_values_record_entries );

	/* TODO: add tests for libpff_item_values_read_local_descriptor_data
	 */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize test
	 */
	result = libpff_item_values_initialize(
	          &item_values,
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
	 "item_values",
	 item_values );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* TODO: add tests for libpff_item_values_get_local_descriptors_value_by_identifier
	 */

/* TODO set up tests
	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_item_values_get_number_of_record_sets",
	 pff_test_item_values_get_number_of_record_sets,
	 item );
*/

	/* TODO: add tests for libpff_item_values_get_record_entry_by_type
	 */

	/* TODO: add tests for libpff_item_values_get_record_entry_by_utf8_name
	 */

	/* TODO: add tests for libpff_item_values_get_record_entry_by_utf16_name
	 */

	/* Clean up
	 */
	result = libpff_item_values_free(
	          &item_values,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item_values",
	 item_values );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item_values != NULL )
	{
		libpff_item_values_free(
		 &item_values,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */
}


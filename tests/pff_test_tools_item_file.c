/*
 * Tools item_file type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "pff_test_function_hooks.h"
#include "pff_test_getopt.h"
#include "pff_test_libcerror.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_record_entry.h"
#include "../libpff/libpff_record_set.h"
#include "../pfftools/item_file.h"
#include "../pfftools/pfftools_libfdatetime.h"
#include "../pfftools/pfftools_libfguid.h"

/* Custom callback for testing item_file_write_record_set_value
 * Returns 1 if successful or -1 on error
 */
int pff_test_tools_item_file_custom_write_callback(
     item_file_t *item_file,
     libpff_record_entry_t *record_entry PFF_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	PFF_TEST_UNREFERENCED_PARAMETER( record_entry )

	return( item_file_write_string(
	         item_file,
	         _SYSTEM_STRING( "custom\n" ),
	         7,
	         error ) );
}

/* Tests the item_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_item_file_initialize(
     void )
{
	item_file_t *item_file          = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 2;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = item_file_initialize(
	          &item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_file",
	 item_file );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_free(
	          &item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item_file",
	 item_file );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = item_file_initialize(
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

	item_file = (item_file_t *) 0x12345678UL;

	result = item_file_initialize(
	          &item_file,
	          &error );

	item_file = NULL;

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
		/* Test item_file_initialize with malloc failing
		 */
		pff_test_malloc_attempts_before_fail = test_number;

		result = item_file_initialize(
		          &item_file,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( item_file != NULL )
			{
				item_file_free(
				 &item_file,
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
			 "item_file",
			 item_file );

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
		/* Test item_file_initialize with memset failing
		 */
		pff_test_memset_attempts_before_fail = test_number;

		result = item_file_initialize(
		          &item_file,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( item_file != NULL )
			{
				item_file_free(
				 &item_file,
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
			 "item_file",
			 item_file );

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
	if( item_file != NULL )
	{
		item_file_free(
		 &item_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the item_file_free function
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_item_file_free(
     void )
{
	item_file_t *item_file   = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = item_file_free(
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

	result = item_file_free(
	          &item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	return( 0 );
}

/* Tests the item_file_open, item_file_close and write functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_item_file_write_functions(
     void )
{
	uint8_t guid_data[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10
	};
	uint8_t hexdump_data[ 21 ] = {
		0x00, 0x09, 0x0a, 0x1f, 0x20, 0x41, 0x42, 0x7e,
		0x7f, 0x80, 0x9a, 0xab, 0xbc, 0xcd, 0xde, 0xef,
		0xf0, 0x55, 0x66, 0x77, 0xff
	};

	item_file_t *item_file            = NULL;
	libcerror_error_t *error          = NULL;
	libfdatetime_filetime_t *filetime = NULL;
	libfguid_identifier_t *guid       = NULL;
	int result                        = 0;

	/* Initialize test objects
	 */
	result = item_file_initialize(
	          &item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdatetime_filetime_initialize(
	          &filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdatetime_filetime_copy_from_64bit(
	          filetime,
	          0x01cb3a623d0a17ceULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfguid_identifier_initialize(
	          &guid,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfguid_identifier_copy_from_byte_stream(
	          guid,
	          guid_data,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open/close error cases
	 */
	result = item_file_open(
	          NULL,
	          _SYSTEM_STRING( "pff_test_item_file.txt" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "/nonexistent_dir_pff_test/item.txt" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_close(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test write error cases with unopened file and invalid arguments
	 */
	result = item_file_write_buffer(
	          NULL,
	          hexdump_data,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_buffer(
	          item_file,
	          NULL,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_buffer(
	          item_file,
	          hexdump_data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_buffer(
	          item_file,
	          hexdump_data,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_buffer_as_hexdump(
	          NULL,
	          hexdump_data,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_buffer_as_hexdump(
	          item_file,
	          hexdump_data,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_integer_32bit_as_decimal(
	          item_file,
	          42,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_integer_32bit_as_hexadecimal(
	          item_file,
	          0x1234,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_floating_point(
	          item_file,
	          3.14,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_string(
	          item_file,
	          NULL,
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_string(
	          item_file,
	          _SYSTEM_STRING( "test" ),
	          4,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_new_line(
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_filetime(
	          item_file,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_filetime(
	          item_file,
	          filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_guid(
	          item_file,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_guid(
	          item_file,
	          guid,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_value_description(
	          item_file,
	          _SYSTEM_STRING( "Desc:" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_value_integer_32bit_as_decimal(
	          item_file,
	          _SYSTEM_STRING( "Int:" ),
	          123,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_value_integer_32bit_as_hexadecimal(
	          item_file,
	          _SYSTEM_STRING( "Hex:" ),
	          0x123,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_value_string(
	          item_file,
	          _SYSTEM_STRING( "Str:" ),
	          _SYSTEM_STRING( "val" ),
	          3,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_value_filetime(
	          item_file,
	          _SYSTEM_STRING( "Time:" ),
	          filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Open file and test all write functions in regular cases
	 */
	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "pff_test_item_file.txt" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_buffer(
	          item_file,
	          (const uint8_t *) "hello",
	          5,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test hexdump with NULL buffer (no-op), 5 bytes, 10 bytes, and 21 bytes
	 */
	result = item_file_write_buffer_as_hexdump(
	          item_file,
	          NULL,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_buffer_as_hexdump(
	          item_file,
	          hexdump_data,
	          5,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_buffer_as_hexdump(
	          item_file,
	          hexdump_data,
	          10,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_buffer_as_hexdump(
	          item_file,
	          hexdump_data,
	          21,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_integer_32bit_as_decimal(
	          item_file,
	          12345,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_integer_32bit_as_hexadecimal(
	          item_file,
	          0xabcdef01UL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_floating_point(
	          item_file,
	          123.456,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_string(
	          item_file,
	          _SYSTEM_STRING( "sample" ),
	          6,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_new_line(
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_filetime(
	          item_file,
	          filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_guid(
	          item_file,
	          guid,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_value_description(
	          item_file,
	          _SYSTEM_STRING( "Description:" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_value_integer_32bit_as_decimal(
	          item_file,
	          _SYSTEM_STRING( "Decimal:\t" ),
	          98765,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_value_integer_32bit_as_hexadecimal(
	          item_file,
	          _SYSTEM_STRING( "Hex:\t" ),
	          0x00ff,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_value_string(
	          item_file,
	          _SYSTEM_STRING( "String:\t" ),
	          _SYSTEM_STRING( "value" ),
	          5,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_value_filetime(
	          item_file,
	          _SYSTEM_STRING( "Filetime:\t" ),
	          filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Close and clean up
	 */
	result = item_file_close(
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "pff_test_item_file.txt" );

	result = libfguid_identifier_free(
	          &guid,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdatetime_filetime_free(
	          &filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_free(
	          &item_file,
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
	if( guid != NULL )
	{
		libfguid_identifier_free(
		 &guid,
		 NULL );
	}
	if( filetime != NULL )
	{
		libfdatetime_filetime_free(
		 &filetime,
		 NULL );
	}
	if( item_file != NULL )
	{
		item_file_close(
		 item_file,
		 NULL );
		item_file_free(
		 &item_file,
		 NULL );
	}
	remove(
	 "pff_test_item_file.txt" );

	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Helper to set synthetic value data on an internal record entry
 * Returns 1 if successful or 0 if not
 */
static int pff_test_tools_item_file_set_record_entry(
            libpff_internal_record_entry_t *internal_record_entry,
            uint32_t entry_type,
            uint32_t value_type,
            const uint8_t *data,
            size_t data_size )
{
	void *memcpy_result = NULL;

	if( internal_record_entry->value_data != NULL )
	{
		memory_free(
		 internal_record_entry->value_data );

		internal_record_entry->value_data      = NULL;
		internal_record_entry->value_data_size = 0;
	}
	internal_record_entry->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	internal_record_entry->identifier.entry_type = entry_type;
	internal_record_entry->identifier.value_type = value_type;
	internal_record_entry->ascii_codepage        = LIBPFF_CODEPAGE_WINDOWS_1252;

	if( ( data != NULL )
	 && ( data_size > 0 ) )
	{
		internal_record_entry->value_data = (uint8_t *) memory_allocate(
		                                                 data_size );

		PFF_TEST_ASSERT_IS_NOT_NULL(
		 "value_data",
		 internal_record_entry->value_data );

		memcpy_result = memory_copy(
		                 internal_record_entry->value_data,
		                 data,
		                 data_size );

		PFF_TEST_ASSERT_IS_NOT_NULL(
		 "memcpy_result",
		 memcpy_result );

		internal_record_entry->value_data_size = data_size;
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the item_file_write_record_entry_value and item_file_write_record_set_value functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_item_file_write_record_entry_and_set(
     void )
{
	uint8_t ascii_data[ 6 ]       = { 'H', 'e', 'l', 'l', 'o', 0 };
	uint8_t bool_false[ 2 ]       = { 0x00, 0x00 };
	uint8_t bool_true[ 2 ]        = { 0x01, 0x00 };
	uint8_t double_data[ 8 ]      = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x3f };
	uint8_t filetime_data[ 8 ]    = { 0xce, 0x17, 0x0a, 0x3d, 0x62, 0x3a, 0xcb, 0x01 };
	uint8_t int32_five[ 4 ]       = { 0x05, 0x00, 0x00, 0x00 };
	uint8_t int32_one[ 4 ]        = { 0x01, 0x00, 0x00, 0x00 };
	uint8_t int32_zero[ 4 ]       = { 0x00, 0x00, 0x00, 0x00 };
	uint8_t utf16_data[ 8 ]       = { 'H', 0x00, 'i', 0x00, '!', 0x00, 0x00, 0x00 };

	item_file_t *item_file                                = NULL;
	libcerror_error_t *error                              = NULL;
	libpff_internal_record_entry_t *internal_record_entry = NULL;
	libpff_record_entry_t *record_entry                   = NULL;
	libpff_record_entry_t *set_record_entry               = NULL;
	libpff_record_set_t *record_set                       = NULL;
	int result                                            = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int test_number                                       = 0;
#endif

#if defined( PFF_TEST_FUNCTION_HOOKS )
	uint8_t hook_hexdump_data[ 21 ] = {
		0x00, 0x09, 0x0a, 0x1f, 0x20, 0x41, 0x42, 0x7e,
		0x7f, 0x80, 0x9a, 0xab, 0xbc, 0xcd, 0xde, 0xef,
		0xf0, 0x55, 0x66, 0x77, 0xff
	};
	int write_fail_index            = 0;
#endif

	/* Initialize test objects
	 */
	result = item_file_initialize(
	          &item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "pff_test_item_file_rec.txt" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_initialize(
	          &record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_record_entry = (libpff_internal_record_entry_t *) record_entry;

	/* Test error cases
	 */
	result = item_file_write_record_entry_value(
	          item_file,
	          NULL,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test BOOLEAN false and true
	 */
	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0001,
	          LIBPFF_VALUE_TYPE_BOOLEAN,
	          bool_false,
	          1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0001,
	          LIBPFF_VALUE_TYPE_BOOLEAN,
	          bool_true,
	          1 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test INTEGER_32BIT_SIGNED (decimal, hex, duration 0, 1 minute, 5 minutes)
	 */
	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0002,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          int32_zero,
	          4 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          ITEM_FILE_FORMAT_FLAG_DURATION_IN_MINUTES,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0002,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          int32_one,
	          4 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          ITEM_FILE_FORMAT_FLAG_DURATION_IN_MINUTES,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0002,
	          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	          int32_five,
	          4 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          ITEM_FILE_FORMAT_FLAG_HEXADECIMAL | ITEM_FILE_FORMAT_FLAG_DURATION_IN_MINUTES,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test DOUBLE_64BIT
	 */
	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0003,
	          LIBPFF_VALUE_TYPE_DOUBLE_64BIT,
	          double_data,
	          8 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test FILETIME
	 */
	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0004,
	          LIBPFF_VALUE_TYPE_FILETIME,
	          filetime_data,
	          8 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test STRING_ASCII and STRING_UNICODE
	 */
	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0005,
	          LIBPFF_VALUE_TYPE_STRING_ASCII,
	          ascii_data,
	          6 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0006,
	          LIBPFF_VALUE_TYPE_STRING_UNICODE,
	          utf16_data,
	          8 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test item_file_write_record_set_value error cases and regular cases
	 */
	result = libpff_record_set_initialize(
	          &record_set,
	          1,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_set_get_entry_by_index(
	          record_set,
	          0,
	          &set_record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_tools_item_file_set_record_entry(
	          (libpff_internal_record_entry_t *) set_record_entry,
	          0x0037,
	          LIBPFF_VALUE_TYPE_STRING_ASCII,
	          ascii_data,
	          6 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_record_entry_free(
	          &set_record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_record_set_value(
	          item_file,
	          NULL,
	          record_set,
	          0x0037,
	          LIBPFF_VALUE_TYPE_UNSPECIFIED,
	          0,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_record_set_value(
	          item_file,
	          _SYSTEM_STRING( "Subject:\t" ),
	          NULL,
	          0x0037,
	          LIBPFF_VALUE_TYPE_UNSPECIFIED,
	          0,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Missing entry type returns 1 (no-op)
	 */
	result = item_file_write_record_set_value(
	          item_file,
	          _SYSTEM_STRING( "Missing:\t" ),
	          record_set,
	          0x9999,
	          LIBPFF_VALUE_TYPE_UNSPECIFIED,
	          0,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Present entry type with default writer
	 */
	result = item_file_write_record_set_value(
	          item_file,
	          _SYSTEM_STRING( "Subject:\t" ),
	          record_set,
	          0x0037,
	          LIBPFF_VALUE_TYPE_UNSPECIFIED,
	          0,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Present entry type with custom callback
	 */
	result = item_file_write_record_set_value(
	          item_file,
	          _SYSTEM_STRING( "Custom:\t" ),
	          record_set,
	          0x0037,
	          LIBPFF_VALUE_TYPE_STRING_ASCII,
	          0,
	          pff_test_tools_item_file_custom_write_callback,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test item_file_write_item_value with NULL item
	 */
	result = item_file_write_item_value(
	          item_file,
	          NULL,
	          0,
	          0x0037,
	          _SYSTEM_STRING( "Subject:\t" ),
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;

		result = item_file_write_integer_32bit_as_decimal(
		          item_file,
		          42,
		          &error );

		pff_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		pff_test_malloc_attempts_before_fail = test_number;

		result = item_file_write_integer_32bit_as_hexadecimal(
		          item_file,
		          0x42,
		          &error );

		pff_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		pff_test_malloc_attempts_before_fail = test_number;

		result = item_file_write_floating_point(
		          item_file,
		          3.14,
		          &error );

		pff_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	/* Test FILETIME and STRING malloc failures in write_record_entry_value
	 */
	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0004,
	          LIBPFF_VALUE_TYPE_FILETIME,
	          filetime_data,
	          8 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;

		result = item_file_write_record_entry_value(
		          item_file,
		          record_entry,
		          0,
		          &error );

		pff_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	result = pff_test_tools_item_file_set_record_entry(
	          internal_record_entry,
	          0x0005,
	          LIBPFF_VALUE_TYPE_STRING_ASCII,
	          ascii_data,
	          6 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;

		result = item_file_write_record_entry_value(
		          item_file,
		          record_entry,
		          0,
		          &error );

		pff_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

#if defined( PFF_TEST_FUNCTION_HOOKS )
	/* Exercise write failure paths in hexdump and value writers
	 */
	for( write_fail_index = 0;
	     write_fail_index < 60;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;

		result = item_file_write_buffer_as_hexdump(
		          item_file,
		          hook_hexdump_data,
		          21,
		          &error );

		pff_test_write_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		if( result == 1 )
		{
			break;
		}
	}
	for( write_fail_index = 0;
	     write_fail_index < 4;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;
		item_file_write_value_description( item_file, _SYSTEM_STRING( "Desc:" ), &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		item_file_write_value_integer_32bit_as_decimal( item_file, _SYSTEM_STRING( "Int:" ), 42, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		item_file_write_value_integer_32bit_as_hexadecimal( item_file, _SYSTEM_STRING( "Hex:" ), 0x42, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		item_file_write_value_string( item_file, _SYSTEM_STRING( "Str:" ), _SYSTEM_STRING( "val" ), 3, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		item_file_write_record_set_value( item_file, _SYSTEM_STRING( "Subj:" ), record_set, 0x0037, LIBPFF_VALUE_TYPE_UNSPECIFIED, 0, NULL, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0002, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_five, 4 );
	for( write_fail_index = 0;
	     write_fail_index < 4;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;
		item_file_write_record_entry_value( item_file, record_entry, ITEM_FILE_FORMAT_FLAG_DURATION_IN_MINUTES, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		item_file_write_floating_point( item_file, 12.34, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		item_file_write_integer_32bit_as_decimal( item_file, 123, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		item_file_write_integer_32bit_as_hexadecimal( item_file, 0x123, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
#endif /* defined( PFF_TEST_FUNCTION_HOOKS ) */

	/* Test wrong-sized data error paths in item_file_write_record_entry_value
	 */
	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0001, LIBPFF_VALUE_TYPE_BOOLEAN, int32_five, 4 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0002, LIBPFF_VALUE_TYPE_INTEGER_16BIT_SIGNED, int32_five, 1 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0003, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_five, 1 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0004, LIBPFF_VALUE_TYPE_INTEGER_64BIT_SIGNED, int32_five, 1 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0005, LIBPFF_VALUE_TYPE_FLOAT_32BIT, int32_five, 1 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0006, LIBPFF_VALUE_TYPE_DOUBLE_64BIT, int32_five, 1 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0007, LIBPFF_VALUE_TYPE_CURRENCY, int32_five, 1 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0008, LIBPFF_VALUE_TYPE_FLOATINGTIME, int32_five, 1 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0009, LIBPFF_VALUE_TYPE_FILETIME, int32_five, 1 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x000a, LIBPFF_VALUE_TYPE_GUID, int32_five, 1 );
	item_file_write_record_entry_value( item_file, record_entry, 0, &error );
	libcerror_error_free( &error );

	pff_test_tools_item_file_set_record_entry( internal_record_entry, 0x0002, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_five, 4 );

	/* Test write error paths with closed item_file
	 */
	result = item_file_close(
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = item_file_write_record_entry_value(
	          item_file,
	          record_entry,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = item_file_write_record_set_value(
	          item_file,
	          _SYSTEM_STRING( "Subject:\t" ),
	          record_set,
	          0x0037,
	          LIBPFF_VALUE_TYPE_UNSPECIFIED,
	          0,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Re-open briefly before final close below
	 */
	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "pff_test_item_file_rec.txt" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = libpff_internal_record_set_free(
	          (libpff_internal_record_set_t **) &record_set,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_close(
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "pff_test_item_file_rec.txt" );

	result = item_file_free(
	          &item_file,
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
	if( set_record_entry != NULL )
	{
		libpff_record_entry_free(
		 &set_record_entry,
		 NULL );
	}
	if( record_set != NULL )
	{
		libpff_internal_record_set_free(
		 (libpff_internal_record_set_t **) &record_set,
		 NULL );
	}
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &record_entry,
		 NULL );
	}
	if( item_file != NULL )
	{
		item_file_close(
		 item_file,
		 NULL );
		item_file_free(
		 &item_file,
		 NULL );
	}
	remove(
	 "pff_test_item_file_rec.txt" );

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

/* Tests item_file_write_item_value with an input PFF file
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_item_file_write_item_value_with_source(
     const system_character_t *source )
{
	item_file_t *item_file       = NULL;
	libcerror_error_t *error     = NULL;
	libpff_file_t *file          = NULL;
	libpff_item_t *message_store = NULL;
	int result                   = 0;

	if( source == NULL )
	{
		return( 1 );
	}
	result = libpff_file_initialize(
	          &file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libpff_file_open_wide(
	          file,
	          source,
	          LIBPFF_OPEN_READ,
	          &error );
#else
	result = libpff_file_open(
	          file,
	          source,
	          LIBPFF_OPEN_READ,
	          &error );
#endif
	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_file_get_message_store(
	          file,
	          &message_store,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_initialize(
	          &item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "pff_test_item_file_src.txt" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_write_item_value(
	          item_file,
	          message_store,
	          0,
	          LIBPFF_ENTRY_TYPE_DISPLAY_NAME,
	          _SYSTEM_STRING( "Display name:\t" ),
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = item_file_close(
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "pff_test_item_file_src.txt" );

	result = item_file_free(
	          &item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_item_free(
	          &message_store,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_file_close(
	          file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libpff_file_free(
	          &file,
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
	if( item_file != NULL )
	{
		item_file_close(
		 item_file,
		 NULL );
		item_file_free(
		 &item_file,
		 NULL );
	}
	if( message_store != NULL )
	{
		libpff_item_free(
		 &message_store,
		 NULL );
	}
	if( file != NULL )
	{
		libpff_file_close(
		 file,
		 NULL );
		libpff_file_free(
		 &file,
		 NULL );
	}
	remove(
	 "pff_test_item_file_src.txt" );

	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = pff_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	PFF_TEST_RUN(
	 "item_file_initialize",
	 pff_test_tools_item_file_initialize );

	PFF_TEST_RUN(
	 "item_file_free",
	 pff_test_tools_item_file_free );

	PFF_TEST_RUN(
	 "item_file_write_functions",
	 pff_test_tools_item_file_write_functions );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "item_file_write_record_entry_and_set",
	 pff_test_tools_item_file_write_record_entry_and_set );

#endif

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	PFF_TEST_RUN_WITH_ARGS(
	 "item_file_write_item_value_with_source",
	 pff_test_tools_item_file_write_item_value_with_source,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

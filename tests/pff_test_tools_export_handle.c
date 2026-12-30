/*
 * Tools export_handle type test program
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
#include "pff_test_libcdata.h"
#include "pff_test_libcerror.h"
#include "pff_test_libclocale.h"
#include "pff_test_libcnotify.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_file.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_item.h"
#include "../libpff/libpff_item_descriptor.h"
#include "../libpff/libpff_item_values.h"
#include "../libpff/libpff_multi_value.h"
#include "../libpff/libpff_name_to_id_map.h"
#include "../libpff/libpff_record_entry.h"
#include "../libpff/libpff_record_set.h"
#include "../libpff/libpff_table.h"
#include "../pfftools/export_handle.h"
#include "../pfftools/item_file.h"
#include "../pfftools/log_handle.h"
#include "../pfftools/pfftools_libcpath.h"

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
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

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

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

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( pff_test_memset_attempts_before_fail != -1 )
		{
			pff_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free, signal_abort, and setter functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_export_handle_setters(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	system_character_t *path       = NULL;
	size_t path_size               = 0;
	int result                     = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int fail_index                 = 0;
#endif

	/* Test free error and empty cases
	 */
	result = export_handle_free(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Initialize handle
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = export_handle_signal_abort(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->abort = 0;

	/* Test set_export_mode
	 */
	result = export_handle_set_export_mode(
	          NULL,
	          _SYSTEM_STRING( "all" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_mode(
	          export_handle,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "debug" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "items" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "noatt" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "recovered" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "unknown" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test set_preferred_export_format
	 */
	result = export_handle_set_preferred_export_format(
	          NULL,
	          _SYSTEM_STRING( "all" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_preferred_export_format(
	          export_handle,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_preferred_export_format(
	          export_handle,
	          _SYSTEM_STRING( "html" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_preferred_export_format(
	          export_handle,
	          _SYSTEM_STRING( "invalid" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test set_ascii_codepage
	 */
	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test set_target_path and set_export_path
	 */
	result = export_handle_set_target_path(
	          NULL,
	          _SYSTEM_STRING( "pff_test_target" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_target_path(
	          export_handle,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "pff_test_target_1" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Resetting target_path frees previous allocation
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "pff_test_target_2" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_export_path error cases
	 */
	result = export_handle_set_export_path(
	          NULL,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &path,
	          &path_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          NULL,
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &path,
	          &path_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          NULL,
	          7,
	          &path,
	          &path_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          NULL,
	          &path_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &path,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test create_*_export_path error cases
	 */
	result = export_handle_create_items_export_path(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_create_orphans_export_path(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_create_recovered_export_path(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test create_items/orphans/recovered_export_path regular cases
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libcpath_path_make_directory_wide(
	          export_handle->items_export_path,
	          &error );
#else
	result = libcpath_path_make_directory(
	          export_handle->items_export_path,
	          &error );
#endif

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Calling again returns 0 (already exists)
	 */
	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_create_orphans_export_path(
	          export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libcpath_path_make_directory_wide(
	          export_handle->orphans_export_path,
	          &error );
#else
	result = libcpath_path_make_directory(
	          export_handle->orphans_export_path,
	          &error );
#endif

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_create_orphans_export_path(
	          export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_create_recovered_export_path(
	          export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libcpath_path_make_directory_wide(
	          export_handle->recovered_export_path,
	          &error );
#else
	result = libcpath_path_make_directory(
	          export_handle->recovered_export_path,
	          &error );
#endif

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_create_recovered_export_path(
	          export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( fail_index = 0;
	     fail_index < 6;
	     fail_index++ )
	{
		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_set_target_path( export_handle, _SYSTEM_STRING( "pff_test_target_mem" ), &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_memcpy_attempts_before_fail = fail_index;
		export_handle_set_target_path( export_handle, _SYSTEM_STRING( "pff_test_target_mem2" ), &error );
		pff_test_memcpy_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_set_export_path( export_handle, _SYSTEM_STRING( "base" ), 4, _SYSTEM_STRING( ".exp" ), 4, &path, &path_size, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );
		if( path != NULL )
		{
			memory_free( path );
			path      = NULL;
			path_size = 0;
		}
		pff_test_memcpy_attempts_before_fail = fail_index;
		export_handle_set_export_path( export_handle, _SYSTEM_STRING( "base" ), 4, _SYSTEM_STRING( ".exp" ), 4, &path, &path_size, &error );
		pff_test_memcpy_attempts_before_fail = -1;
		libcerror_error_free( &error );
		if( path != NULL )
		{
			memory_free( path );
			path      = NULL;
			path_size = 0;
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	/* Clean up handle
	 */
	result = export_handle_free(
	          &export_handle,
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
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Helper to set synthetic value data on an internal record entry
 * Returns 1 if successful or 0 if not
 */
static int pff_test_tools_export_handle_set_record_entry(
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

/* Tests message flags, status, importance, priority, sensitivity, recipient type,
 * subject, conversation index, and record entry formatters
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_export_handle_formatters(
     void )
{
	uint8_t ascii_data[ 10 ]       = { 'T', 'e', 's', 't', ' ', 'S', 'u', 'b', 'j', 0 };
	uint8_t bin_data[ 8 ]          = { 0xde, 0xad, 0xbe, 0xef, 0x01, 0x02, 0x03, 0x04 };
	uint8_t bool_data[ 2 ]         = { 0x01, 0x00 };
	uint8_t conv_index[ 32 ]       = {
		0x01, 0xca, 0x12, 0x34, 0x56, 0x78,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x00,
		0x00, 0x01, 0x02, 0x03, 0x12,
		0x80, 0x01, 0x02, 0x03, 0x34
	};
	uint8_t conv_index_bad[ 22 ]   = {
		0x02, 0xca, 0x12, 0x34, 0x56, 0x78,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x00
	};
	uint8_t float32_data[ 4 ]      = { 0x00, 0x00, 0x80, 0x3f };
	uint8_t float64_data[ 8 ]      = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x3f };
	uint8_t guid_data[ 16 ]        = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10
	};
	uint8_t int16_data[ 2 ]        = { 0x34, 0x12 };
	uint8_t int32_buf[ 4 ];
	uint8_t int64_data[ 8 ]        = { 0xce, 0x17, 0x0a, 0x3d, 0x62, 0x3a, 0xcb, 0x01 };
	uint8_t subj_prefix[ 10 ]      = { 0x01, 0x05, 'R', 'e', ':', ' ', 'H', 'i', '!', 0 };
	uint8_t utf16_data[ 8 ]        = { 'H', 0x00, 'i', 0x00, '!', 0x00, 0x00, 0x00 };

	export_handle_t *export_handle                        = NULL;
	item_file_t *item_file                                = NULL;
	libcerror_error_t *error                              = NULL;
	libpff_internal_multi_value_t *imulti_value           = NULL;
	libpff_internal_name_to_id_map_entry_t *imap_entry    = NULL;
	libpff_internal_record_entry_t *internal_record_entry = NULL;
	libpff_multi_value_t *multi_value                     = NULL;
	libpff_name_to_id_map_entry_t *map_entry              = NULL;
	libpff_record_entry_t *record_entry                   = NULL;
	libpff_record_entry_t *set_record_entry               = NULL;
	libpff_record_set_t *record_set                       = NULL;
	void *memcpy_result                                   = NULL;
	uint32_t value_32bit                                  = 0;
	int idx                                               = 0;
	int result                                            = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int mem_fail_index                                    = 0;
#endif

#if defined( PFF_TEST_FUNCTION_HOOKS )
	int write_fail_index                                  = 0;
#endif

	uint32_t flag_values[ 3 ]        = { 0x00000000UL, 0xffffffffUL, 0x00000101UL };
	uint32_t importance_values[ 4 ]  = { 0, 1, 2, 99 };
	uint32_t priority_values[ 4 ]    = { 0xffffffffUL, 0, 1, 99 };
	uint32_t sensitivity_values[ 5 ] = { 0, 1, 2, 3, 99 };
	uint32_t status_values[ 3 ]      = { 0x00000000UL, 0xffffffffUL, 0x00000001UL };
	uint32_t recipient_values[ 7 ]   = { 0, 1, 2, 3, 0x10000001UL, 0x80000002UL, 99 };

	/* Initialize test objects
	 */
	result = export_handle_initialize(
	          &export_handle,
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
	          _SYSTEM_STRING( "pff_test_export_fmt.txt" ),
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

	/* Test message flags (0, all bits set, partial bits)
	 */
	for( idx = 0;
	     idx < 3;
	     idx++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 int32_buf,
		 flag_values[ idx ] );

		result = pff_test_tools_export_handle_set_record_entry(
		          internal_record_entry,
		          LIBPFF_ENTRY_TYPE_MESSAGE_FLAGS,
		          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
		          int32_buf,
		          4 );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_export_message_flags_to_item_file(
		          item_file,
		          record_entry,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test message importance
	 */
	for( idx = 0;
	     idx < 4;
	     idx++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 int32_buf,
		 importance_values[ idx ] );

		result = pff_test_tools_export_handle_set_record_entry(
		          internal_record_entry,
		          LIBPFF_ENTRY_TYPE_MESSAGE_IMPORTANCE,
		          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
		          int32_buf,
		          4 );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_export_message_importance_to_item_file(
		          item_file,
		          record_entry,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test message priority
	 */
	for( idx = 0;
	     idx < 4;
	     idx++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 int32_buf,
		 priority_values[ idx ] );

		result = pff_test_tools_export_handle_set_record_entry(
		          internal_record_entry,
		          LIBPFF_ENTRY_TYPE_MESSAGE_PRIORITY,
		          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
		          int32_buf,
		          4 );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_export_message_priority_to_item_file(
		          item_file,
		          record_entry,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test message sensitivity
	 */
	for( idx = 0;
	     idx < 5;
	     idx++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 int32_buf,
		 sensitivity_values[ idx ] );

		result = pff_test_tools_export_handle_set_record_entry(
		          internal_record_entry,
		          LIBPFF_ENTRY_TYPE_MESSAGE_SENSITIVITY,
		          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
		          int32_buf,
		          4 );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_export_message_sensitivity_to_item_file(
		          item_file,
		          record_entry,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test message status
	 */
	for( idx = 0;
	     idx < 3;
	     idx++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 int32_buf,
		 status_values[ idx ] );

		result = pff_test_tools_export_handle_set_record_entry(
		          internal_record_entry,
		          LIBPFF_ENTRY_TYPE_MESSAGE_STATUS,
		          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
		          int32_buf,
		          4 );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_export_message_status_to_item_file(
		          item_file,
		          record_entry,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test recipient type
	 */
	for( idx = 0;
	     idx < 7;
	     idx++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 int32_buf,
		 recipient_values[ idx ] );

		result = pff_test_tools_export_handle_set_record_entry(
		          internal_record_entry,
		          LIBPFF_ENTRY_TYPE_RECIPIENT_TYPE,
		          LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
		          int32_buf,
		          4 );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_export_recipient_type_to_item_file(
		          item_file,
		          record_entry,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test message subject (plain and with 0x01 control prefix)
	 */
	result = pff_test_tools_export_handle_set_record_entry(
	          internal_record_entry,
	          LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	          LIBPFF_VALUE_TYPE_STRING_ASCII,
	          ascii_data,
	          10 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_message_subject_to_item_file(
	          item_file,
	          record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_tools_export_handle_set_record_entry(
	          internal_record_entry,
	          LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	          LIBPFF_VALUE_TYPE_STRING_ASCII,
	          subj_prefix,
	          10 );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_message_subject_to_item_file(
	          item_file,
	          record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test conversation index data (valid 32 bytes, non-0x01 header, short < 22, NULL)
	 */
	result = export_handle_export_message_conversation_index_data_to_item_file(
	          NULL,
	          item_file,
	          conv_index,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_message_conversation_index_data_to_item_file(
	          export_handle,
	          item_file,
	          conv_index,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_message_conversation_index_data_to_item_file(
	          export_handle,
	          item_file,
	          conv_index_bad,
	          22,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_message_conversation_index_data_to_item_file(
	          export_handle,
	          item_file,
	          bin_data,
	          8,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_record_entry_to_item_file across value types
	 */
	result = export_handle_export_record_entry_to_item_file(
	          NULL,
	          record_entry,
	          0,
	          0,
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0001, LIBPFF_VALUE_TYPE_BOOLEAN, bool_data, 1 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0002, LIBPFF_VALUE_TYPE_INTEGER_16BIT_SIGNED, int16_data, 2 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 1, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	byte_stream_copy_from_uint32_little_endian( int32_buf, 42 );
	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0003, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_buf, 4 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 2, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0004, LIBPFF_VALUE_TYPE_INTEGER_64BIT_SIGNED, int64_data, 8 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 3, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0005, LIBPFF_VALUE_TYPE_FLOAT_32BIT, float32_data, 4 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 4, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0006, LIBPFF_VALUE_TYPE_DOUBLE_64BIT, float64_data, 8 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 5, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0007, LIBPFF_VALUE_TYPE_CURRENCY, int64_data, 8 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 6, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0008, LIBPFF_VALUE_TYPE_FLOATINGTIME, int64_data, 8 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 7, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0009, LIBPFF_VALUE_TYPE_ERROR, int32_buf, 4 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 8, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000a, LIBPFF_VALUE_TYPE_FILETIME, int64_data, 8 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 9, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000b, LIBPFF_VALUE_TYPE_STRING_ASCII, ascii_data, 10 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 10, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000c, LIBPFF_VALUE_TYPE_STRING_UNICODE, utf16_data, 8 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 11, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000d, LIBPFF_VALUE_TYPE_BINARY_DATA, bin_data, 8 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 12, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000e, LIBPFF_VALUE_TYPE_GUID, guid_data, 16 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 13, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000f, LIBPFF_VALUE_TYPE_OBJECT, bin_data, 8 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 14, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0010, LIBPFF_VALUE_TYPE_UNSPECIFIED, bin_data, 4 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 15, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test export_record_entry_to_item_file with name-to-id map entries (NUMERIC and STRING)
	 */
	result = libpff_name_to_id_map_entry_initialize(
	          &map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	imap_entry             = (libpff_internal_name_to_id_map_entry_t *) map_entry;
	imap_entry->identifier = 0x8001;
	imap_entry->type       = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_NUMERIC;
	imap_entry->numeric_value = 0x1234;
	internal_record_entry->name_to_id_map_entry = imap_entry;

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x8001, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_buf, 4 );
	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 16, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	imap_entry->type            = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;
	imap_entry->is_ascii_string = 0;
	imap_entry->value_size      = 8;
	imap_entry->string_value    = (uint8_t *) memory_allocate( 8 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "string_value", imap_entry->string_value );
	memcpy_result = memory_copy( imap_entry->string_value, utf16_data, 8 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "memcpy_result", memcpy_result );

	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 17, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

#if defined( PFF_TEST_FUNCTION_HOOKS )
	for( write_fail_index = 0;
	     write_fail_index < 8;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 17, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
	imap_entry->type = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_NUMERIC;
	for( write_fail_index = 0;
	     write_fail_index < 8;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 16, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
	imap_entry->type = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;
#endif /* defined( PFF_TEST_FUNCTION_HOOKS ) */

	/* Test multi-value and empty-value paths in export_record_entry_to_item_file
	 */
	internal_record_entry->name_to_id_map_entry = NULL;
	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0011, LIBPFF_VALUE_TYPE_MULTI_VALUE_BINARY_DATA, bin_data, 2 );
	export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 18, item_file, &error );
	libcerror_error_free( &error );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0012, LIBPFF_VALUE_TYPE_BINARY_DATA, bin_data, 0 );
	export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 19, item_file, &error );
	libcerror_error_free( &error );
#if defined( PFF_TEST_FUNCTION_HOOKS )
	for( write_fail_index = 0;
	     write_fail_index < 8;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 19, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
#endif
	internal_record_entry->name_to_id_map_entry = imap_entry;
	pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x8001, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_buf, 4 );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( mem_fail_index = 0;
	     mem_fail_index < 10;
	     mem_fail_index++ )
	{
		pff_test_malloc_attempts_before_fail = mem_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 17, item_file, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = mem_fail_index;
		export_handle_export_message_conversation_index_data_to_item_file( export_handle, item_file, conv_index, 32, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	internal_record_entry->name_to_id_map_entry = NULL;

	result = libpff_name_to_id_map_entry_free(
	          &map_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test multi-value export (with empty value and non-empty value + write/malloc faults)
	 */
	result = libpff_multi_value_initialize(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	imulti_value                   = (libpff_internal_multi_value_t *) multi_value;
	imulti_value->value_type       = LIBPFF_VALUE_TYPE_MULTI_VALUE_BINARY_DATA;
	imulti_value->ascii_codepage   = LIBPFF_CODEPAGE_WINDOWS_1252;
	imulti_value->number_of_values = 2;
	imulti_value->value_data       = (uint8_t *) memory_allocate( 4 );
	imulti_value->value_offset     = (uint32_t *) memory_allocate( sizeof( uint32_t ) * 2 );
	imulti_value->value_size       = (size_t *) memory_allocate( sizeof( size_t ) * 2 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", imulti_value->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_offset", imulti_value->value_offset );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_size", imulti_value->value_size );
	memcpy_result = memory_copy( imulti_value->value_data, bin_data, 4 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "memcpy_result", memcpy_result );
	imulti_value->value_data_size  = 4;
	imulti_value->value_offset[ 0 ] = 0;
	imulti_value->value_size[ 0 ]   = 0;
	imulti_value->value_offset[ 1 ] = 0;
	imulti_value->value_size[ 1 ]   = 4;

	result = export_handle_export_multi_value_to_item_file(
	          export_handle,
	          multi_value,
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( PFF_TEST_FUNCTION_HOOKS )
	for( write_fail_index = 0;
	     write_fail_index < 12;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_multi_value_to_item_file( export_handle, multi_value, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
#endif
#if defined( HAVE_PFF_TEST_MEMORY )
	for( mem_fail_index = 0;
	     mem_fail_index < 6;
	     mem_fail_index++ )
	{
		pff_test_malloc_attempts_before_fail = mem_fail_index;
		export_handle_export_multi_value_to_item_file( export_handle, multi_value, item_file, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
#endif

	result = libpff_multi_value_free(
	          &multi_value,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test record set helpers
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

	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &record_entry,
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

	byte_stream_copy_from_uint32_little_endian( int32_buf, 77 );
	pff_test_tools_export_handle_set_record_entry(
	 (libpff_internal_record_entry_t *) set_record_entry,
	 0x0036,
	 LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	 int32_buf,
	 4 );

	result = libpff_record_entry_free(
	          &set_record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_record_set_to_item_file(
	          export_handle,
	          record_set,
	          0,
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_record_set_get_value_32bit_by_type(
	          export_handle,
	          record_set,
	          0x0036,
	          &value_32bit,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 77 );

	result = export_handle_record_set_get_value_32bit_by_type(
	          export_handle,
	          record_set,
	          0x9999,
	          &value_32bit,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	export_handle_write_record_set_value_to_item_file(
	 item_file,
	 _SYSTEM_STRING( "Test:\t" ),
	 record_set,
	 0x0036,
	 LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED,
	 0,
	 NULL );

	/* Clean up
	 */
	result = libpff_internal_record_set_free(
	          (libpff_internal_record_set_t **) &record_set,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Re-initialize record_entry for write-hook and closed-file tests
	 */
	result = libpff_record_entry_initialize(
	          &record_entry,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_record_entry = (libpff_internal_record_entry_t *) record_entry;

	/* Test write error paths of formatters with write hook
	 */
#if defined( PFF_TEST_FUNCTION_HOOKS )
	byte_stream_copy_from_uint32_little_endian( int32_buf, 0xffffffffUL );
	pff_test_tools_export_handle_set_record_entry( internal_record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_FLAGS, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_buf, 4 );
	for( write_fail_index = 0;
	     write_fail_index < 36;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;
		result = export_handle_export_message_flags_to_item_file( item_file, record_entry, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
		if( result == 1 )
		{
			break;
		}
	}
	pff_test_tools_export_handle_set_record_entry( internal_record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_STATUS, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_buf, 4 );
	for( write_fail_index = 0;
	     write_fail_index < 24;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;
		result = export_handle_export_message_status_to_item_file( item_file, record_entry, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
		if( result == 1 )
		{
			break;
		}
	}
	for( write_fail_index = 0;
	     write_fail_index < 30;
	     write_fail_index++ )
	{
		pff_test_write_attempts_before_fail = write_fail_index;
		result = export_handle_export_message_conversation_index_data_to_item_file( export_handle, item_file, conv_index, 32, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
		if( result == 1 )
		{
			break;
		}
	}
	for( write_fail_index = 0;
	     write_fail_index < 6;
	     write_fail_index++ )
	{
		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0001, LIBPFF_VALUE_TYPE_BOOLEAN, bool_data, 1 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0002, LIBPFF_VALUE_TYPE_INTEGER_16BIT_SIGNED, int16_data, 2 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0003, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_buf, 4 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0004, LIBPFF_VALUE_TYPE_INTEGER_64BIT_SIGNED, int64_data, 8 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0005, LIBPFF_VALUE_TYPE_FLOAT_32BIT, float32_data, 4 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0006, LIBPFF_VALUE_TYPE_DOUBLE_64BIT, float64_data, 8 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0007, LIBPFF_VALUE_TYPE_CURRENCY, int64_data, 8 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0008, LIBPFF_VALUE_TYPE_FLOATINGTIME, int64_data, 8 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0009, LIBPFF_VALUE_TYPE_ERROR, int32_buf, 4 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000a, LIBPFF_VALUE_TYPE_FILETIME, int64_data, 8 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000b, LIBPFF_VALUE_TYPE_STRING_ASCII, ascii_data, 10 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000c, LIBPFF_VALUE_TYPE_STRING_UNICODE, utf16_data, 8 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000d, LIBPFF_VALUE_TYPE_BINARY_DATA, bin_data, 8 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000e, LIBPFF_VALUE_TYPE_GUID, guid_data, 16 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x000f, LIBPFF_VALUE_TYPE_OBJECT, bin_data, 8 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, 0x0010, LIBPFF_VALUE_TYPE_UNSPECIFIED, bin_data, 4 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( internal_record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, LIBPFF_VALUE_TYPE_STRING_ASCII, subj_prefix, 10 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_message_subject_to_item_file( item_file, record_entry, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		byte_stream_copy_from_uint32_little_endian( int32_buf, 1 );
		pff_test_tools_export_handle_set_record_entry( internal_record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_IMPORTANCE, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_buf, 4 );
		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_message_importance_to_item_file( item_file, record_entry, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_message_priority_to_item_file( item_file, record_entry, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_message_sensitivity_to_item_file( item_file, record_entry, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = write_fail_index;
		export_handle_export_recipient_type_to_item_file( item_file, record_entry, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
#endif /* defined( PFF_TEST_FUNCTION_HOOKS ) */

	result = item_file_close(
	          item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	byte_stream_copy_from_uint32_little_endian( int32_buf, 0xffffffffUL );
	pff_test_tools_export_handle_set_record_entry( internal_record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_FLAGS, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_buf, 4 );
	result = export_handle_export_message_flags_to_item_file( item_file, record_entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_importance_to_item_file( item_file, record_entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_priority_to_item_file( item_file, record_entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_sensitivity_to_item_file( item_file, record_entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_status_to_item_file( item_file, record_entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_recipient_type_to_item_file( item_file, record_entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	pff_test_tools_export_handle_set_record_entry( internal_record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, LIBPFF_VALUE_TYPE_STRING_ASCII, ascii_data, 10 );
	result = export_handle_export_message_subject_to_item_file( item_file, record_entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_conversation_index_data_to_item_file( export_handle, item_file, conv_index, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_record_entry_to_item_file( export_handle, record_entry, 0, 0, item_file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test NULL record_entry on formatters
	 */
	result = export_handle_export_message_flags_to_item_file( item_file, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_importance_to_item_file( item_file, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_priority_to_item_file( item_file, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_sensitivity_to_item_file( item_file, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_status_to_item_file( item_file, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_recipient_type_to_item_file( item_file, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = export_handle_export_message_subject_to_item_file( item_file, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_internal_record_entry_free(
	          (libpff_internal_record_entry_t **) &record_entry,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "pff_test_export_fmt.txt" );

	result = item_file_free(
	          &item_file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_free(
	          &export_handle,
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
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free(
		 (libpff_internal_record_entry_t **) &record_entry,
		 NULL );
	}
	if( record_set != NULL )
	{
		libpff_internal_record_set_free(
		 (libpff_internal_record_set_t **) &record_set,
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	remove(
	 "pff_test_export_fmt.txt" );

	return( 0 );
}

/* Tests synthetic rich item with RTF, HTML, plain text, transport headers,
 * conversation index, distribution list members, attachment methods, and pre-existing files
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_export_handle_synthetic_items(
     void )
{
	uint8_t attach_data[ 16 ]     = { 'H', 'e', 'l', 'l', 'o', ' ', 'a', 't', 't', 'a', 'c', 'h', 'm', 'e', 'n', 't' };
	uint8_t attach_fname[ 12 ]    = { 's', 'a', 'm', 'p', 'l', 'e', '.', 't', 'x', 't', 0, 0 };
	uint8_t conv_index[ 32 ]      = {
		0x01, 0xca, 0x12, 0x34, 0x56, 0x78,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x00,
		0x00, 0x01, 0x02, 0x03, 0x12,
		0x80, 0x01, 0x02, 0x03, 0x34
	};
	uint8_t dl_mv_data[ 52 ]      = {
		0x01, 0x00, 0x00, 0x00,
		0x08, 0x00, 0x00, 0x00,
		/* 44-byte one-off entry identifier */
		0x00, 0x00, 0x00, 0x00,
		0x81, 0x2b, 0x1f, 0xa4, 0xbe, 0xa3, 0x10, 0x19,
		0x9d, 0x6e, 0x00, 0xdd, 0x01, 0x0f, 0x54, 0x02,
		0x00, 0x00, 0x00, 0x00,
		'A', 'l', 'i', 'c', 'e', 0x00,
		'S', 'M', 'T', 'P', 0x00,
		'a', '@', 'b', '.', 'c', 'o', 'm', 0x00
	};
	uint8_t html_data[ 20 ]       = { '<', 'h', 't', 'm', 'l', '>', 'H', 'i', '<', '/', 'h', 't', 'm', 'l', '>', 0, 0, 0, 0, 0 };
	uint8_t method_buf[ 4 ];
	uint8_t plain_data[ 12 ]      = { 'P', 'l', 'a', 'i', 'n', ' ', 'b', 'o', 'd', 'y', 0, 0 };
	uint8_t rtf_data[ 29 ]        = {
		0x19, 0x00, 0x00, 0x00,
		0x0d, 0x00, 0x00, 0x00,
		'M', 'E', 'L', 'A',
		0x00, 0x00, 0x00, 0x00,
		'{', '\\', 'r', 't', 'f', '1', ' ', 'H', 'e', 'l', 'l', 'o', '}'
	};
	uint8_t trans_hdr[ 18 ]       = { 'F', 'r', 'o', 'm', ':', ' ', 'a', '@', 'b', '.', 'c', 'o', 'm', '\r', '\n', 0, 0, 0 };

	FILE *stream                                  = NULL;
	export_handle_t *export_handle                = NULL;
	item_file_t *item_file                        = NULL;
	libcdata_tree_node_t *att_child_node          = NULL;
	libcdata_tree_node_t *tree_node               = NULL;
	libcerror_error_t *error                      = NULL;
	libpff_internal_item_t *internal_item         = NULL;
	libpff_io_handle_t *io_handle                 = NULL;
	libpff_item_descriptor_t *item_descriptor     = NULL;
	libpff_item_t *item                           = NULL;
	libpff_record_entry_t *record_entry           = NULL;
	libpff_record_set_t *record_set               = NULL;
	libpff_table_t *saved_table                   = NULL;
	log_handle_t *log_handle                      = NULL;
	system_character_t *att_filename              = NULL;
	size_t att_filename_size                      = 0;
	size_t dir_len                                = 0;
	int entry_index                               = 0;
	int fmt_index                                 = 0;
	int idx                                       = 0;
	int result                                    = 0;

	const system_character_t *formats[ 5 ] = {
		_SYSTEM_STRING( "all" ),
		_SYSTEM_STRING( "ftk" ),
		_SYSTEM_STRING( "html" ),
		_SYSTEM_STRING( "rtf" ),
		_SYSTEM_STRING( "text" )
	};
	const system_character_t *existing_dirs[ 10 ] = {
		_SYSTEM_STRING( "pff_test_syn.export/Activity00001" ),
		_SYSTEM_STRING( "pff_test_syn.export/Appointment00002" ),
		_SYSTEM_STRING( "pff_test_syn.export/Contact00003" ),
		_SYSTEM_STRING( "pff_test_syn.export/DistributionList00004" ),
		_SYSTEM_STRING( "pff_test_syn.export/Document00005" ),
		_SYSTEM_STRING( "pff_test_syn.export/Message00006" ),
		_SYSTEM_STRING( "pff_test_syn.export/Meeting00007" ),
		_SYSTEM_STRING( "pff_test_syn.export/Note00008" ),
		_SYSTEM_STRING( "pff_test_syn.export/RSSFeed00009" ),
		_SYSTEM_STRING( "pff_test_syn.export/Task00010" )
	};
	const system_character_t *existing_files[ 10 ] = {
		_SYSTEM_STRING( "pff_test_syn.export/Activity00001/Activity.txt" ),
		_SYSTEM_STRING( "pff_test_syn.export/Appointment00002/Appointment.txt" ),
		_SYSTEM_STRING( "pff_test_syn.export/Contact00003/Contact.txt" ),
		_SYSTEM_STRING( "pff_test_syn.export/DistributionList00004/DistributionList.txt" ),
		_SYSTEM_STRING( "pff_test_syn.export/Document00005/Document.txt" ),
		_SYSTEM_STRING( "pff_test_syn.export/Message00006/Message.txt" ),
		_SYSTEM_STRING( "pff_test_syn.export/Meeting00007/Meeting.txt" ),
		_SYSTEM_STRING( "pff_test_syn.export/Note00008/Note.txt" ),
		_SYSTEM_STRING( "pff_test_syn.export/RSSFeed00009/RSSFeed.txt" ),
		_SYSTEM_STRING( "pff_test_syn.export/Task00010/Task.txt" )
	};
	uint32_t attach_methods[ 4 ] = { 1, 2, 5, 99 };

	/* Build synthetic item with all rich MAPI properties
	 */
	result = libpff_item_descriptor_initialize(
	          &item_descriptor,
	          0x200024,
	          0,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libcdata_tree_node_initialize(
	          &tree_node,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libcdata_tree_node_set_value(
	          tree_node,
	          (intptr_t *) item_descriptor,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	item_descriptor = NULL;

	result = libpff_io_handle_initialize(
	          &io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_item_initialize(
	          &item,
	          io_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          tree_node,
	          LIBPFF_ITEM_FLAGS_DEFAULT,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	internal_item                 = (libpff_internal_item_t *) item;
	internal_item->type           = LIBPFF_ITEM_TYPE_EMAIL;
	internal_item->ascii_codepage = LIBPFF_CODEPAGE_WINDOWS_1252;

	if( internal_item->item_values == NULL )
	{
		result = libpff_item_values_initialize(
		          &( internal_item->item_values ),
		          0x200024,
		          0,
		          0,
		          0,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	result = libpff_table_initialize(
	          &( internal_item->item_values->table ),
	          0x200024,
	          0,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_record_set_initialize(
	          &record_set,
	          9,
	          LIBPFF_CODEPAGE_WINDOWS_1252,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Entry 0: TRANSPORT_HEADERS */
	libpff_record_set_get_entry_by_index( record_set, 0, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_TRANSPORT_HEADERS, LIBPFF_VALUE_TYPE_STRING_ASCII, trans_hdr, 16 );
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 1: CONVERSATION_INDEX */
	libpff_record_set_get_entry_by_index( record_set, 1, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_CONVERSATION_INDEX, LIBPFF_VALUE_TYPE_BINARY_DATA, conv_index, 32 );
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 2: BODY_COMPRESSED_RTF */
	libpff_record_set_get_entry_by_index( record_set, 2, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_COMPRESSED_RTF, LIBPFF_VALUE_TYPE_BINARY_DATA, rtf_data, 29 );
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 3: BODY_HTML */
	libpff_record_set_get_entry_by_index( record_set, 3, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_HTML, LIBPFF_VALUE_TYPE_BINARY_DATA, html_data, 15 );
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 4: BODY_PLAIN_TEXT */
	libpff_record_set_get_entry_by_index( record_set, 4, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_PLAIN_TEXT, LIBPFF_VALUE_TYPE_STRING_ASCII, plain_data, 11 );
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 5: DISTRIBUTION_LIST_MEMBER_ONE_OFF_ENTRY_IDENTIFIERS */
	libpff_record_set_get_entry_by_index( record_set, 5, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_DISTRIBUTION_LIST_MEMBER_ONE_OFF_ENTRY_IDENTIFIERS, LIBPFF_VALUE_TYPE_MULTI_VALUE_BINARY_DATA, dl_mv_data, 52 );
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 6: ATTACHMENT_METHOD */
	byte_stream_copy_from_uint32_little_endian( method_buf, 1 );
	libpff_record_set_get_entry_by_index( record_set, 6, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_ATTACHMENT_METHOD, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, method_buf, 4 );
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 7: ATTACHMENT_FILENAME_LONG */
	libpff_record_set_get_entry_by_index( record_set, 7, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_ATTACHMENT_FILENAME_LONG, LIBPFF_VALUE_TYPE_STRING_ASCII, attach_fname, 11 );
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 8: ATTACHMENT_DATA_OBJECT */
	libpff_record_set_get_entry_by_index( record_set, 8, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_ATTACHMENT_DATA_OBJECT, LIBPFF_VALUE_TYPE_BINARY_DATA, attach_data, 16 );
	libpff_record_entry_free( &record_entry, &error );

	result = libcdata_array_append_entry(
	          internal_item->item_values->table->record_sets_array,
	          &entry_index,
	          (intptr_t *) record_set,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	record_set = NULL;

	/* Initialize export handle, log handle, and stream
	 */
	result = export_handle_initialize( &export_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	stream = tmpfile();
	PFF_TEST_ASSERT_IS_NOT_NULL( "stream", stream );

	export_handle->notify_stream    = stream;
	export_handle->dump_item_values = 1;
	export_handle->export_mode      = EXPORT_MODE_DEBUG;

	libcnotify_stream_set( stream, NULL );
	libcnotify_verbose_set( 1 );

	result = log_handle_initialize( &log_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = log_handle_open( log_handle, _SYSTEM_STRING( "pff_test_syn.log" ), &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = export_handle_set_target_path( export_handle, _SYSTEM_STRING( "pff_test_syn" ), &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = export_handle_create_items_export_path( export_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libcpath_path_make_directory_wide( export_handle->items_export_path, &error );
#else
	result = libcpath_path_make_directory( export_handle->items_export_path, &error );
#endif
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	dir_len = export_handle->items_export_path_size - 1;

	/* Test message body across ALL 5 preferred export formats (covers RTF, HTML, TEXT, FTK, ALL!)
	 */
	for( fmt_index = 0;
	     fmt_index < 5;
	     fmt_index++ )
	{
		export_handle_set_preferred_export_format( export_handle, formats[ fmt_index ], &error );
		export_handle_export_message_body( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
	}
	export_handle_set_preferred_export_format( export_handle, _SYSTEM_STRING( "all" ), &error );

	/* Test transport headers, conversation index, RTF body, FTK email, distribution list (with real member!)
	 */
	export_handle_export_message_transport_headers( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_conversation_index( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body_rtf( export_handle, item, 13, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email_ftk( export_handle, item, 15, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_distribution_list( export_handle, item, 40, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email( export_handle, item, 41, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_activity( export_handle, item, 42, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_appointment( export_handle, item, 43, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_contact( export_handle, item, 44, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_document( export_handle, item, 45, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_meeting( export_handle, item, 46, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_note( export_handle, item, 47, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_rss_feed( export_handle, item, 48, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_task( export_handle, item, 49, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );

	/* Test attachment methods (0..7, 99) and filename retrieval
	 */
	internal_item->type = LIBPFF_ITEM_TYPE_ATTACHMENT;

	for( idx = 0;
	     idx < 8;
	     idx++ )
	{
		byte_stream_copy_from_uint32_little_endian( method_buf, (uint32_t) idx );
		libpff_table_get_record_entry_by_index( internal_item->item_values->table, 0, 6, &record_entry, &error );
		pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_ATTACHMENT_METHOD, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, method_buf, 4 );
		libpff_record_entry_free( &record_entry, &error );

		export_handle_export_attachment( export_handle, item, idx, 8, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );

		/* Also trigger export_attachment_data / export_attachment_item failure via NULL export_path
		 */
		export_handle_export_attachment( export_handle, item, idx, 8, NULL, 0, log_handle, &error );
		libcerror_error_free( &error );
	}
	byte_stream_copy_from_uint32_little_endian( method_buf, 1 );
	libpff_table_get_record_entry_by_index( internal_item->item_values->table, 0, 6, &record_entry, &error );
	pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_ATTACHMENT_METHOD, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, method_buf, 4 );
	libpff_record_entry_free( &record_entry, &error );

	/* Test item_get_value_32bit / string / create_value_string error paths (wrong type, NULL args)
	 */
	export_handle_item_get_value_32bit_by_type( export_handle, item, 0, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_PLAIN_TEXT, &attach_methods[ 0 ], &error );
	libcerror_error_free( &error );
	export_handle_item_get_value_string_by_type( export_handle, item, 0, LIBPFF_ENTRY_TYPE_ATTACHMENT_METHOD, (system_character_t *) method_buf, 4, &error );
	libcerror_error_free( &error );
	export_handle_item_create_value_string_by_type( export_handle, item, 0, LIBPFF_ENTRY_TYPE_ATTACHMENT_METHOD, NULL, &att_filename_size, &error );
	libcerror_error_free( &error );
	export_handle_item_create_value_string_by_type( export_handle, item, 0, LIBPFF_ENTRY_TYPE_ATTACHMENT_METHOD, &att_filename, NULL, &error );
	libcerror_error_free( &error );
	export_handle_item_create_value_string_by_type( export_handle, item, 0, LIBPFF_ENTRY_TYPE_ATTACHMENT_METHOD, &att_filename, &att_filename_size, &error );
	libcerror_error_free( &error );
	export_handle_item_create_value_string_by_type( export_handle, item, 0, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_PLAIN_TEXT, &att_filename, &att_filename_size, &error );
	libcerror_error_free( &error );
	if( att_filename != NULL )
	{
		memory_free( att_filename );
		att_filename = NULL;
	}
#if defined( HAVE_PFF_TEST_MEMORY )
	for( idx = 0;
	     idx < 5;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_item_create_value_string_by_type( export_handle, item, 0, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_PLAIN_TEXT, &att_filename, &att_filename_size, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );
		if( att_filename != NULL )
		{
			memory_free( att_filename );
			att_filename = NULL;
		}
	}
#endif
	export_handle_export_message_body_rtf_to_item_file( export_handle, item, (size_t) SSIZE_MAX + 1, item_file, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body_html( export_handle, item, (size_t) SSIZE_MAX + 1, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body_html( export_handle, item, 10, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body_html_to_item_file( export_handle, item, (size_t) SSIZE_MAX + 1, item_file, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body_plain_text( export_handle, item, (size_t) SSIZE_MAX + 1, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body_plain_text( export_handle, item, 10, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body_plain_text_to_item_file( export_handle, item, (size_t) SSIZE_MAX + 1, item_file, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body_rtf( export_handle, item, (size_t) SSIZE_MAX + 1, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body_rtf( export_handle, item, 10, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_transport_headers( export_handle, item, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_transport_headers_to_item_file( export_handle, item, (size_t) SSIZE_MAX + 1, item_file, &error );
	libcerror_error_free( &error );
	export_handle_export_message_conversation_index( export_handle, item, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_recipients( export_handle, item, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_recipients_to_item_file( export_handle, item, -1, item_file, &error );
	libcerror_error_free( &error );
	export_handle_export_recipients_to_item_file( export_handle, item, 1, NULL, &error );
	libcerror_error_free( &error );
	export_handle_export_sub_items( export_handle, item, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_sub_items( export_handle, item, export_handle->items_export_path, (size_t) SSIZE_MAX + 1, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_item_values( export_handle, item, NULL, 0, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_item_values( export_handle, item, _SYSTEM_STRING( "ItemValues.txt" ), 14, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_item_values( export_handle, item, _SYSTEM_STRING( "ItemValues.txt" ), (size_t) SSIZE_MAX + 1, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_item_values( export_handle, item, _SYSTEM_STRING( "ItemValues.txt" ), 14, export_handle->items_export_path, (size_t) SSIZE_MAX + 1, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_create_default_item_directory( export_handle, -1, _SYSTEM_STRING( "Item" ), 4, export_handle->items_export_path, dir_len, &att_filename, &att_filename_size, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_create_default_item_directory( export_handle, 0, _SYSTEM_STRING( "Item" ), (size_t) SSIZE_MAX + 1, export_handle->items_export_path, dir_len, &att_filename, &att_filename_size, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_create_default_item_directory( export_handle, 0, _SYSTEM_STRING( "Item" ), 4, export_handle->items_export_path, (size_t) SSIZE_MAX + 1, &att_filename, &att_filename_size, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_create_item_file( export_handle, export_handle->items_export_path, (size_t) SSIZE_MAX + 1, _SYSTEM_STRING( "a.txt" ), 5, &item_file, &error );
	libcerror_error_free( &error );
	export_handle_create_item_file( export_handle, export_handle->items_export_path, dir_len, _SYSTEM_STRING( "a.txt" ), (size_t) SSIZE_MAX + 1, &item_file, &error );
	libcerror_error_free( &error );
	export_handle_export_item( export_handle, item, -1, 1, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_item( export_handle, item, 0, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body( export_handle, item, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body( export_handle, item, export_handle->items_export_path, (size_t) SSIZE_MAX + 1, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_header( export_handle, item, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_header( export_handle, item, export_handle->items_export_path, (size_t) SSIZE_MAX + 1, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_get_attachment_filename( export_handle, item, 0, 1, &att_filename, &att_filename_size, log_handle, &error );
	libcerror_error_free( &error );
	if( att_filename != NULL )
	{
		memory_free( att_filename );
		att_filename = NULL;
	}
	internal_item->type = LIBPFF_ITEM_TYPE_EMAIL;

	/* Pre-create directories and item files to exercise the "file already exists" paths
	 */
	for( idx = 0;
	     idx < 10;
	     idx++ )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		libcpath_path_make_directory_wide( existing_dirs[ idx ], &error );
#else
		libcpath_path_make_directory( existing_dirs[ idx ], &error );
#endif
		libcerror_error_free( &error );

		if( item_file_initialize( &item_file, &error ) == 1 )
		{
			if( item_file_open( item_file, existing_files[ idx ], &error ) == 1 )
			{
				item_file_close( item_file, &error );
			}
			item_file_free( &item_file, &error );
		}
		libcerror_error_free( &error );
	}
	export_handle_export_activity( export_handle, item, 0, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_appointment( export_handle, item, 1, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_contact( export_handle, item, 2, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_distribution_list( export_handle, item, 3, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_document( export_handle, item, 4, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email( export_handle, item, 5, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_meeting( export_handle, item, 6, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_note( export_handle, item, 7, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_rss_feed( export_handle, item, 8, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_task( export_handle, item, 9, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );

	/* Disable dump_item_values so write/malloc fault loops hit the main item file and body/attachments directly
	 */
	export_handle->dump_item_values = 0;

	/* Exercise malloc and write faults on all item exporters with our rich synthetic item
	 */
#if defined( HAVE_PFF_TEST_MEMORY )
	for( idx = 0;
	     idx < 80;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_activity( export_handle, item, 200 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 80;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_appointment( export_handle, item, 300 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 80;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_contact( export_handle, item, 400 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 100;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_distribution_list( export_handle, item, 500 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 80;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_document( export_handle, item, 600 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 100;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_email( export_handle, item, 700 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 80;
	     idx++ )
	{
		remove( "pff_test_syn.export/Message.txt" );
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_email_ftk( export_handle, item, 15, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 80;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_meeting( export_handle, item, 800 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 80;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_note( export_handle, item, 900 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 80;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_rss_feed( export_handle, item, 1000 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 80;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_task( export_handle, item, 1100 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 40;
	     idx++ )
	{
		remove( "pff_test_syn.export/TransportHeaders.txt" );
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_message_transport_headers( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 40;
	     idx++ )
	{
		remove( "pff_test_syn.export/ConversationIndex.txt" );
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_message_conversation_index( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 40;
	     idx++ )
	{
		remove( "pff_test_syn.export/Message.rtf" );
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_message_body_rtf( export_handle, item, 13, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 40;
	     idx++ )
	{
		remove( "pff_test_syn.export/Message.txt" );
		remove( "pff_test_syn.export/Message.html" );
		remove( "pff_test_syn.export/Message.rtf" );
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_message_body( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	internal_item->type = LIBPFF_ITEM_TYPE_ATTACHMENT;
	for( idx = 0;
	     idx < 40;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_get_attachment_filename( export_handle, item, 0, 1, &att_filename, &att_filename_size, log_handle, &error );
		libcerror_error_free( &error );
		if( att_filename != NULL )
		{
			memory_free( att_filename );
			att_filename = NULL;
		}
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 40;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_attachment_data( export_handle, item, 50 + idx, 100, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	for( idx = 0;
	     idx < 30;
	     idx++ )
	{
		pff_test_malloc_attempts_before_fail = idx;
		export_handle_export_attachment_item( export_handle, item, 100 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
	}
	internal_item->type = LIBPFF_ITEM_TYPE_EMAIL;
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

#if defined( PFF_TEST_FUNCTION_HOOKS )
	/* Exercise write failures across all 10 item-type exporters on the synthetic item
	 * (which has 0 message header properties, so writes 0..12 hit header, body, attachments, etc.)
	 */
	for( idx = 0;
	     idx < 14;
	     idx++ )
	{
		pff_test_write_attempts_before_fail = idx;
		export_handle_export_activity( export_handle, item, 1200 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = idx;
		export_handle_export_appointment( export_handle, item, 1220 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = idx;
		export_handle_export_contact( export_handle, item, 1240 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = idx;
		export_handle_export_distribution_list( export_handle, item, 1260 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = idx;
		export_handle_export_document( export_handle, item, 1280 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = idx;
		export_handle_export_email( export_handle, item, 1300 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = idx;
		export_handle_export_meeting( export_handle, item, 1320 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = idx;
		export_handle_export_note( export_handle, item, 1340 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = idx;
		export_handle_export_rss_feed( export_handle, item, 1360 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = idx;
		export_handle_export_task( export_handle, item, 1380 + idx, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
	for( idx = 0;
	     idx < 20;
	     idx++ )
	{
		remove( "pff_test_syn.export/TransportHeaders.txt" );
		pff_test_write_attempts_before_fail = idx;
		export_handle_export_message_transport_headers( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		remove( "pff_test_syn.export/ConversationIndex.txt" );
		pff_test_write_attempts_before_fail = idx;
		export_handle_export_message_conversation_index( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		remove( "pff_test_syn.export/Message.rtf" );
		pff_test_write_attempts_before_fail = idx;
		export_handle_export_message_body_rtf( export_handle, item, 13, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		remove( "pff_test_syn.export/Message.txt" );
		pff_test_write_attempts_before_fail = idx;
		export_handle_export_email_ftk( export_handle, item, 15, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		remove( "pff_test_syn.export/Message.txt" );
		pff_test_close_attempts_before_fail = idx;
		export_handle_export_email_ftk( export_handle, item, 15, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_close_attempts_before_fail = -1;
		libcerror_error_free( &error );

		internal_item->type = LIBPFF_ITEM_TYPE_ATTACHMENT;
		pff_test_write_attempts_before_fail = idx;
		export_handle_export_attachment_data( export_handle, item, 80 + idx, 100, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
		internal_item->type = LIBPFF_ITEM_TYPE_EMAIL;
	}
#endif /* defined( PFF_TEST_FUNCTION_HOOKS ) */

	/* Test LIBPFF_ITEM_TYPE_UNKNOWN in export_handle_export_item (without and with MESSAGE_CLASS)
	 * in non-DEBUG mode so lines 1698-1804 execute
	 */
	export_handle->export_mode = EXPORT_MODE_ALL;
	internal_item->type = LIBPFF_ITEM_TYPE_UNKNOWN;
	export_handle_export_item( export_handle, item, 1450, 1, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );

	if( libpff_table_get_record_entry_by_index( internal_item->item_values->table, 0, 7, &record_entry, &error ) == 1 )
	{
		pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_CLASS, LIBPFF_VALUE_TYPE_STRING_ASCII, attach_fname, 11 );

		export_handle_export_item( export_handle, item, 1451, 1, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );

#if defined( HAVE_PFF_TEST_MEMORY )
		for( idx = 0;
		     idx < 5;
		     idx++ )
		{
			pff_test_malloc_attempts_before_fail = idx;
			export_handle_export_item( export_handle, item, 1452, 1, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_malloc_attempts_before_fail = -1;
			libcerror_error_free( &error );
		}
#endif
		/* While entry 7 is NOT ATTACHMENT_FILENAME_LONG, test default attachment filename fallback
		 */
		internal_item->type = LIBPFF_ITEM_TYPE_ATTACHMENT;
		export_handle_get_attachment_filename( export_handle, item, 0, 1, &att_filename, &att_filename_size, log_handle, &error );
		libcerror_error_free( &error );
		if( att_filename != NULL )
		{
			memory_free( att_filename );
			att_filename = NULL;
		}
		export_handle_get_attachment_filename( export_handle, item, -1, 1, &att_filename, &att_filename_size, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_get_attachment_filename( export_handle, item, 0, -1, &att_filename, &att_filename_size, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_get_attachment_filename( export_handle, item, 0, 1, NULL, &att_filename_size, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_get_attachment_filename( export_handle, item, 0, 1, &att_filename, NULL, log_handle, &error );
		libcerror_error_free( &error );
#if defined( PFF_TEST_FUNCTION_HOOKS )
		pff_test_close_attempts_before_fail = 0;
		export_handle_export_attachment_data( export_handle, item, 95, 100, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_close_attempts_before_fail = -1;
		libcerror_error_free( &error );
#endif
		export_handle_export_attachment_data( export_handle, item, -1, 100, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_attachment_data( export_handle, item, 0, -1, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_attachment_data( export_handle, item, 0, 1, NULL, 0, log_handle, &error );
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_ATTACHMENT_FILENAME_LONG, LIBPFF_VALUE_TYPE_STRING_ASCII, attach_fname, 11 );
		libpff_record_entry_free( &record_entry, &error );
	}
	/* Exercise export_handle_export_email across all 5 preferred formats (including FTK, RTF, HTML, TEXT)
	 */
	internal_item->type = LIBPFF_ITEM_TYPE_EMAIL;
	for( fmt_index = 0;
	     fmt_index < 5;
	     fmt_index++ )
	{
		export_handle_set_preferred_export_format( export_handle, formats[ fmt_index ], &error );
		export_handle_export_email( export_handle, item, 1460 + fmt_index, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
	}
	/* Hide plain_text and html briefly to exercise RTF/HTML fallback format selection in export_email
	 */
	if( libpff_table_get_record_entry_by_index( internal_item->item_values->table, 0, 4, &record_entry, &error ) == 1 )
	{
		pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x9904, LIBPFF_VALUE_TYPE_STRING_ASCII, plain_data, 11 );
		export_handle_set_preferred_export_format( export_handle, _SYSTEM_STRING( "text" ), &error );
		export_handle_export_email( export_handle, item, 1470, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_set_preferred_export_format( export_handle, _SYSTEM_STRING( "html" ), &error );
		export_handle_export_email( export_handle, item, 1471, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_PLAIN_TEXT, LIBPFF_VALUE_TYPE_STRING_ASCII, plain_data, 11 );
		libpff_record_entry_free( &record_entry, &error );
	}
	if( libpff_table_get_record_entry_by_index( internal_item->item_values->table, 0, 3, &record_entry, &error ) == 1 )
	{
		pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x9903, LIBPFF_VALUE_TYPE_BINARY_DATA, html_data, 15 );
		export_handle_set_preferred_export_format( export_handle, _SYSTEM_STRING( "html" ), &error );
		export_handle_export_email( export_handle, item, 1472, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_HTML, LIBPFF_VALUE_TYPE_BINARY_DATA, html_data, 15 );
		libpff_record_entry_free( &record_entry, &error );
	}
	export_handle_set_preferred_export_format( export_handle, _SYSTEM_STRING( "all" ), &error );

	/* Exercise export_handle_export_unknowns and export_handle_get_folder_name on synthetic folder
	 */
	internal_item->type = LIBPFF_ITEM_TYPE_FOLDER;
	internal_item->sub_item_tree_node[ 3 ] = tree_node;
	internal_item->sub_item_values[ 3 ] = internal_item->item_values;
	export_handle_export_unknowns( export_handle, item, &error );
	libcerror_error_free( &error );
	internal_item->sub_item_tree_node[ 3 ] = NULL;
	internal_item->sub_item_values[ 3 ] = NULL;

	export_handle_get_folder_name( export_handle, item, 0, &att_filename, &att_filename_size, log_handle, &error );
	libcerror_error_free( &error );
	if( att_filename != NULL )
	{
		memory_free( att_filename );
		att_filename = NULL;
	}
	export_handle_get_folder_name( export_handle, item, -1, &att_filename, &att_filename_size, log_handle, &error );
	libcerror_error_free( &error );
	if( att_filename != NULL )
	{
		memory_free( att_filename );
		att_filename = NULL;
	}
	export_handle_get_folder_name( export_handle, item, 0, NULL, &att_filename_size, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_get_folder_name( export_handle, item, 0, &att_filename, NULL, log_handle, &error );
	libcerror_error_free( &error );

	export_handle_export_sub_messages( export_handle, NULL, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_sub_messages( export_handle, item, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_sub_messages( export_handle, item, export_handle->items_export_path, (size_t) SSIZE_MAX + 1, log_handle, &error );
	libcerror_error_free( &error );

	export_handle_export_sub_folders( export_handle, NULL, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_sub_folders( export_handle, item, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_sub_folders( export_handle, item, export_handle->items_export_path, (size_t) SSIZE_MAX + 1, log_handle, &error );
	libcerror_error_free( &error );

	export_handle_export_attachment_item( export_handle, item, -1, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_attachment_item( export_handle, item, 0, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_attachment_item( export_handle, item, 0, export_handle->items_export_path, (size_t) SSIZE_MAX + 1, log_handle, &error );
	libcerror_error_free( &error );

	export_handle->export_mode = EXPORT_MODE_DEBUG;
	internal_item->type = LIBPFF_ITEM_TYPE_EMAIL;

	/* Test sub-item / table failure branches across all 10 item exporters:
	 * 1) Temporarily set internal_item->type = LIBPFF_ITEM_TYPE_FOLDER so
	 *    libpff_message_get_recipients and libpff_message_get_number_of_attachments
	 *    return -1 (unsupported item type) inside all 10 exporters!
	 */
	internal_item->type = LIBPFF_ITEM_TYPE_FOLDER;

	export_handle_export_activity( export_handle, item, 1500, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_appointment( export_handle, item, 1501, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_contact( export_handle, item, 1502, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_distribution_list( export_handle, item, 1503, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_document( export_handle, item, 1504, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email( export_handle, item, 1505, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	remove( "pff_test_syn.export/Message.txt" );
	export_handle_export_email_ftk( export_handle, item, 15, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_meeting( export_handle, item, 1506, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_note( export_handle, item, 1507, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_rss_feed( export_handle, item, 1508, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_task( export_handle, item, 1509, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );

	/* Trigger export_attachments error when get_number_of_attachments fails
	 */
	export_handle_export_attachments( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );

	internal_item->type = LIBPFF_ITEM_TYPE_EMAIL;

	/* Also test export_attachments & export_email & export_email_ftk with sub_item_tree_node[ 0 ] / [ 1 ]
	 */
	if( libcdata_tree_node_get_value( tree_node, (intptr_t **) &item_descriptor, &error ) == 1 )
	{
		item_descriptor->data_identifier = 1;
	}
	internal_item->sub_item_tree_node[ 0 ] = tree_node;
	internal_item->sub_item_tree_node[ 1 ] = tree_node;
	/* With sub_item_values == NULL and data_identifier == 1, export_recipients and export_attachments
	 * fail inside export_email!
	 */
	export_handle_export_email( export_handle, item, 1510, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );

	/* Attach a child node to tree_node so libpff_message_get_number_of_attachments == 1,
	 * exercising the full attachments directory + ItemValues + attachment loop & error paths!
	 */
	if( libcdata_tree_node_initialize( &att_child_node, &error ) == 1 )
	{
		libcdata_tree_node_set_value( att_child_node, (intptr_t *) item_descriptor, &error );
		libcdata_tree_node_append_node( tree_node, att_child_node, &error );

		internal_item->sub_item_values[ 0 ] = internal_item->item_values;
		internal_item->sub_item_values[ 1 ] = internal_item->item_values;
		export_handle->dump_item_values = 1;

		export_handle_export_attachments( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		/* Second call -> "Attachments already exists"
		 */
		export_handle_export_attachments( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		/* Non-existent parent -> make_directory failure
		 */
		export_handle_export_attachments( export_handle, item, _SYSTEM_STRING( "pff_no_such_dir_xyz" ), 19, log_handle, &error );
		libcerror_error_free( &error );
		/* Also test export_email with sub_item_values[ 0 ] -> triggers export_attachments inside export_email
		 */
		export_handle_export_email( export_handle, item, 1511, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );

		/* Remove and free att_child_node (without freeing item_descriptor which belongs to tree_node)
		 */
		libcdata_tree_node_remove_node( tree_node, att_child_node, &error );
		libcdata_tree_node_free( &att_child_node, NULL, &error );
	}
	internal_item->sub_item_values[ 0 ] = internal_item->item_values;
	internal_item->sub_item_values[ 1 ] = internal_item->item_values;
	remove( "pff_test_syn.export/Message.txt" );
	export_handle_export_email_ftk( export_handle, item, 15, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
#if defined( PFF_TEST_FUNCTION_HOOKS )
	for( idx = 0;
	     idx < 8;
	     idx++ )
	{
		remove( "pff_test_syn.export/Message.txt" );
		pff_test_write_attempts_before_fail = idx;
		export_handle_export_email_ftk( export_handle, item, 15, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
#endif
	export_handle->dump_item_values = 0;
	internal_item->sub_item_values[ 0 ] = NULL;
	internal_item->sub_item_values[ 1 ] = NULL;

	if( item_descriptor != NULL )
	{
		item_descriptor->data_identifier = 0;
		item_descriptor = NULL;
	}
	internal_item->sub_item_tree_node[ 0 ] = NULL;
	internal_item->sub_item_tree_node[ 1 ] = NULL;

	/* 1b) Temporarily set item_descriptor = NULL to trigger libpff_item_get_identifier failure
	 */
	item_descriptor = internal_item->item_descriptor;
	internal_item->item_descriptor = NULL;
	export_handle_export_activity( export_handle, item, 1550, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_appointment( export_handle, item, 1551, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_contact( export_handle, item, 1552, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_distribution_list( export_handle, item, 1553, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_document( export_handle, item, 1554, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email( export_handle, item, 1555, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_meeting( export_handle, item, 1556, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_note( export_handle, item, 1557, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_rss_feed( export_handle, item, 1558, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_task( export_handle, item, 1559, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_folder( export_handle, item, 1560, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	internal_item->item_descriptor = item_descriptor;
	item_descriptor = NULL;

	/* 1c) Temporarily set BODY_PLAIN_TEXT entry to an unsupported value type (INTEGER_32BIT_SIGNED)
	 *     so libpff_message_get_plain_text_body_size returns -1 inside all item exporters!
	 */
	if( libpff_table_get_record_entry_by_index( internal_item->item_values->table, 0, 4, &record_entry, &error ) == 1 )
	{
		pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_PLAIN_TEXT, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, method_buf, 4 );

		export_handle_export_activity( export_handle, item, 1570, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_appointment( export_handle, item, 1571, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_contact( export_handle, item, 1572, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_distribution_list( export_handle, item, 1573, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_document( export_handle, item, 1574, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_email( export_handle, item, 1575, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_meeting( export_handle, item, 1576, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_note( export_handle, item, 1577, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_rss_feed( export_handle, item, 1578, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );
		export_handle_export_task( export_handle, item, 1579, export_handle->items_export_path, dir_len, log_handle, &error );
		libcerror_error_free( &error );

		pff_test_tools_export_handle_set_record_entry( (libpff_internal_record_entry_t *) record_entry, LIBPFF_ENTRY_TYPE_MESSAGE_BODY_PLAIN_TEXT, LIBPFF_VALUE_TYPE_STRING_ASCII, plain_data, 11 );
		libpff_record_entry_free( &record_entry, &error );
	}
	/* 2) Temporarily clear item_values->table to trigger message_header_to_item_file failure
	 */
	saved_table = internal_item->item_values->table;
	internal_item->item_values->table = NULL;

	export_handle_export_activity( export_handle, item, 1600, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_appointment( export_handle, item, 1601, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_contact( export_handle, item, 1602, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_distribution_list( export_handle, item, 1603, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_document( export_handle, item, 1604, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email( export_handle, item, 1605, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_meeting( export_handle, item, 1606, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_note( export_handle, item, 1607, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_rss_feed( export_handle, item, 1608, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_task( export_handle, item, 1609, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body( export_handle, item, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );

	internal_item->item_values->table = saved_table;
	internal_item->item_values->data_identifier = 0;

	libcnotify_verbose_set( 0 );
	libcnotify_stream_set( stderr, NULL );

	export_handle->notify_stream = stdout;
	export_handle_free( &export_handle, &error );
	file_stream_close( stream );
	stream = NULL;
	log_handle_close( log_handle, &error );
	log_handle_free( &log_handle, &error );
	libpff_item_free( &item, &error );
	libpff_io_handle_free( &io_handle, &error );
	libcdata_tree_node_free( &tree_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, &error );

	return( 1 );

on_error:
	libcnotify_verbose_set( 0 );
	libcnotify_stream_set( stderr, NULL );

	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( att_filename != NULL )
	{
		memory_free( att_filename );
	}
	if( item_file != NULL )
	{
		item_file_free( &item_file, NULL );
	}
	if( export_handle != NULL )
	{
		export_handle->notify_stream = stdout;
		export_handle_free( &export_handle, NULL );
	}
	if( stream != NULL )
	{
		file_stream_close( stream );
	}
	if( log_handle != NULL )
	{
		log_handle_close( log_handle, NULL );
		log_handle_free( &log_handle, NULL );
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
	if( io_handle != NULL )
	{
		libpff_io_handle_free( &io_handle, NULL );
	}
	if( tree_node != NULL )
	{
		libcdata_tree_node_free( &tree_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( item_descriptor != NULL )
	{
		libpff_item_descriptor_free( &item_descriptor, NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

/* Helper to find the richest message item recursively under a folder
 * (prefers messages with plain text, HTML, RTF, transport headers, conversation index, attachments, recipients)
 * Returns 1 if found, 0 if not found, or -1 on error
 */
static int pff_test_tools_export_handle_find_rich_message(
            libpff_item_t *folder,
            libpff_item_t **best_message,
            int *best_score,
            libcerror_error_t **error )
{
	libpff_item_t *candidate  = NULL;
	libpff_item_t *sub_folder = NULL;
	size_t body_size          = 0;
	int count                 = 0;
	int index                 = 0;
	int number_of_items       = 0;
	int result                = 0;
	int score                 = 0;

	result = libpff_folder_get_number_of_sub_messages(
	          folder,
	          &number_of_items,
	          error );

	if( ( result == 1 )
	 && ( number_of_items > 0 ) )
	{
		for( index = 0;
		     index < number_of_items;
		     index++ )
		{
			if( libpff_folder_get_sub_message(
			     folder,
			     index,
			     &candidate,
			     error ) != 1 )
			{
				continue;
			}
			score = 1;
			body_size = 0;
			if( ( libpff_message_get_plain_text_body_size( candidate, &body_size, NULL ) == 1 )
			 && ( body_size > 0 ) )
			{
				score += 4;
			}
			body_size = 0;
			if( ( libpff_message_get_html_body_size( candidate, &body_size, NULL ) == 1 )
			 && ( body_size > 0 ) )
			{
				score += 4;
			}
			body_size = 0;
			if( ( libpff_message_get_rtf_body_size( candidate, &body_size, NULL ) == 1 )
			 && ( body_size > 0 ) )
			{
				score += 4;
			}
			body_size = 0;
			if( ( libpff_message_get_utf8_transport_headers_size( candidate, &body_size, NULL ) == 1 )
			 && ( body_size > 0 ) )
			{
				score += 4;
			}
			count = 0;
			if( ( libpff_message_get_number_of_attachments( candidate, &count, NULL ) == 1 )
			 && ( count > 0 ) )
			{
				score += 8;
			}
			if( score > *best_score )
			{
				if( *best_message != NULL )
				{
					libpff_item_free(
					 best_message,
					 NULL );
				}
				*best_message = candidate;
				*best_score   = score;
				candidate     = NULL;
			}
			if( candidate != NULL )
			{
				libpff_item_free(
				 &candidate,
				 NULL );
			}
		}
	}
	result = libpff_folder_get_number_of_sub_folders(
	          folder,
	          &number_of_items,
	          error );

	if( result != 1 )
	{
		return( ( *best_message != NULL ) ? 1 : 0 );
	}
	for( index = 0;
	     index < number_of_items;
	     index++ )
	{
		if( libpff_folder_get_sub_folder(
		     folder,
		     index,
		     &sub_folder,
		     error ) != 1 )
		{
			continue;
		}
		pff_test_tools_export_handle_find_rich_message(
		 sub_folder,
		 best_message,
		 best_score,
		 error );

		libpff_item_free(
		 &sub_folder,
		 NULL );
	}
	return( ( *best_message != NULL ) ? 1 : 0 );
}

/* Helper to find first message item recursively under a folder
 * Returns 1 if found, 0 if not found, or -1 on error
 */
static int pff_test_tools_export_handle_find_first_message(
            libpff_item_t *folder,
            libpff_item_t **message,
            libcerror_error_t **error )
{
	int best_score = 0;

	return( pff_test_tools_export_handle_find_rich_message(
	         folder,
	         message,
	         &best_score,
	         error ) );
}

/* Tests export_handle_export_file and all item-type exporters with an input PFF file
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_export_handle_export_with_source(
     const system_character_t *source )
{
	system_character_t value_string[ 64 ];

	FILE *stream                   = NULL;
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	libpff_file_t *file            = NULL;
	libpff_item_t *message         = NULL;
	libpff_item_t *root_folder     = NULL;
	log_handle_t *log_handle       = NULL;
	system_character_t *alloc_str  = NULL;
	size_t alloc_str_size          = 0;
	size_t dir_len                 = 0;
	uint32_t value_32bit           = 0;
	int mode_index                 = 0;
	int result                     = 0;

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
	libcdata_list_element_t *temp_list_elem = NULL;
	libpff_internal_file_t *internal_file   = NULL;
	libpff_internal_item_t *internal_item   = NULL;
	uint8_t orig_item_type                  = 0;
	int type_index                          = 0;

	uint8_t item_types[ 22 ] = {
		LIBPFF_ITEM_TYPE_ACTIVITY,
		LIBPFF_ITEM_TYPE_APPOINTMENT,
		LIBPFF_ITEM_TYPE_ATTACHMENT,
		LIBPFF_ITEM_TYPE_CONFLICT_MESSAGE,
		LIBPFF_ITEM_TYPE_COMMON,
		LIBPFF_ITEM_TYPE_CONFIGURATION,
		LIBPFF_ITEM_TYPE_CONTACT,
		LIBPFF_ITEM_TYPE_DISTRIBUTION_LIST,
		LIBPFF_ITEM_TYPE_DOCUMENT,
		LIBPFF_ITEM_TYPE_EMAIL,
		LIBPFF_ITEM_TYPE_EMAIL_SMIME,
		LIBPFF_ITEM_TYPE_FAX,
		LIBPFF_ITEM_TYPE_MEETING,
		LIBPFF_ITEM_TYPE_MMS,
		LIBPFF_ITEM_TYPE_NOTE,
		LIBPFF_ITEM_TYPE_POSTING_NOTE,
		LIBPFF_ITEM_TYPE_RSS_FEED,
		LIBPFF_ITEM_TYPE_SHARING,
		LIBPFF_ITEM_TYPE_SMS,
		LIBPFF_ITEM_TYPE_TASK,
		LIBPFF_ITEM_TYPE_TASK_REQUEST,
		LIBPFF_ITEM_TYPE_VOICEMAIL
	};
#endif

#if defined( HAVE_PFF_TEST_MEMORY )
	int fail_index                        = 0;
#endif

#if defined( PFF_TEST_FUNCTION_HOOKS )
	int hook_index                        = 0;
#endif

	const system_character_t *modes[ 5 ] = {
		_SYSTEM_STRING( "all" ),
		_SYSTEM_STRING( "debug" ),
		_SYSTEM_STRING( "items" ),
		_SYSTEM_STRING( "noatt" ),
		_SYSTEM_STRING( "recovered" )
	};
	const system_character_t *formats[ 5 ] = {
		_SYSTEM_STRING( "all" ),
		_SYSTEM_STRING( "ftk" ),
		_SYSTEM_STRING( "html" ),
		_SYSTEM_STRING( "rtf" ),
		_SYSTEM_STRING( "text" )
	};
	const system_character_t *targets[ 5 ] = {
		_SYSTEM_STRING( "pff_test_exp_all" ),
		_SYSTEM_STRING( "pff_test_exp_debug" ),
		_SYSTEM_STRING( "pff_test_exp_items" ),
		_SYSTEM_STRING( "pff_test_exp_noatt" ),
		_SYSTEM_STRING( "pff_test_exp_recov" )
	};

	if( source == NULL )
	{
		return( 1 );
	}
	/* Open PFF file
	 */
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

	/* Prepare log handle and temporary notify stream
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "pff_test_export_handle.log" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stream = tmpfile();

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	libcnotify_stream_set(
	 stream,
	 NULL );

	/* Run export_handle_export_file across all 5 modes & 5 preferred formats
	 */
	for( mode_index = 0;
	     mode_index < 5;
	     mode_index++ )
	{
		result = export_handle_initialize(
		          &export_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		export_handle->notify_stream            = stream;
		export_handle->print_status_information = 1;
		export_handle->dump_item_values         = ( mode_index == 0 ) ? 1 : 0;

		result = export_handle_set_export_mode(
		          export_handle,
		          modes[ mode_index ],
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_set_preferred_export_format(
		          export_handle,
		          formats[ mode_index ],
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_set_target_path(
		          export_handle,
		          targets[ mode_index ],
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_create_items_export_path(
		          export_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_create_orphans_export_path(
		          export_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_create_recovered_export_path(
		          export_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( mode_index == 4 )
		{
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
		}
		result = export_handle_export_file(
		          export_handle,
		          file,
		          log_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		export_handle->notify_stream = stdout;

		result = export_handle_free(
		          &export_handle,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Exercise all specific item-type exporters directly on a message from outlook.pst
	 */
	result = libpff_file_get_root_folder(
	          file,
	          &root_folder,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = pff_test_tools_export_handle_find_first_message(
	          root_folder,
	          &message,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "message",
	 message );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream    = stream;
	export_handle->dump_item_values = 1;
	export_handle->export_mode      = EXPORT_MODE_DEBUG;

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "pff_test_exp_types" ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libcpath_path_make_directory_wide(
	          export_handle->items_export_path,
	          &error );
#else
	result = libcpath_path_make_directory(
	          export_handle->items_export_path,
	          &error );
#endif
	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	dir_len = export_handle->items_export_path_size - 1;

	result = export_handle_export_activity(
	          export_handle,
	          message,
	          1,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_appointment(
	          export_handle,
	          message,
	          2,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_contact(
	          export_handle,
	          message,
	          3,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_distribution_list(
	          export_handle,
	          message,
	          4,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_document(
	          export_handle,
	          message,
	          5,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_email(
	          export_handle,
	          message,
	          6,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_meeting(
	          export_handle,
	          message,
	          7,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_note(
	          export_handle,
	          message,
	          8,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_rss_feed(
	          export_handle,
	          message,
	          9,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_task(
	          export_handle,
	          message,
	          10,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_unknowns(
	          export_handle,
	          root_folder,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_item_get_value_32bit_by_type(
	          export_handle,
	          message,
	          0,
	          LIBPFF_ENTRY_TYPE_MESSAGE_FLAGS,
	          &value_32bit,
	          &error );

	PFF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = export_handle_item_get_value_string_by_type(
	          export_handle,
	          message,
	          0,
	          LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	          value_string,
	          64,
	          &error );

	PFF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = export_handle_item_create_value_string_by_type(
	          export_handle,
	          message,
	          0,
	          LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	          &alloc_str,
	          &alloc_str_size,
	          &error );

	PFF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( alloc_str != NULL )
	{
		memory_free(
		 alloc_str );

		alloc_str = NULL;
	}
	/* Exercise export_item across all item types
	 */
#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
	internal_item  = (libpff_internal_item_t *) message;
	orig_item_type = internal_item->type;

	for( type_index = 0;
	     type_index < 22;
	     type_index++ )
	{
		internal_item->type = item_types[ type_index ];

		result = export_handle_export_item(
		          export_handle,
		          message,
		          100 + type_index,
		          22,
		          export_handle->items_export_path,
		          dir_len,
		          log_handle,
		          &error );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	internal_item->type = 0xff;

	result = export_handle_export_item(
	          export_handle,
	          message,
	          200,
	          1,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	internal_item->type = orig_item_type;

	/* Temporarily add message tree node to orphan_item_list and recovered_item_list
	 * to exercise export_handle_export_orphan_items and export_handle_export_recovered_items
	 */
	internal_file = (libpff_internal_file_t *) file;

	if( ( internal_file->orphan_item_list != NULL )
	 && ( internal_item->item_tree_node != NULL ) )
	{
		if( libcdata_list_append_value(
		     internal_file->orphan_item_list,
		     (intptr_t *) internal_item->item_tree_node,
		     &error ) == 1 )
		{
			export_handle_export_orphan_items(
			 export_handle,
			 file,
			 _SYSTEM_STRING( "pff_test_exp_orphans_syn" ),
			 24,
			 log_handle,
			 &error );
			libcerror_error_free( &error );

			/* Calling again on same path hits "already exists" error path
			 */
			export_handle_export_orphan_items(
			 export_handle,
			 file,
			 _SYSTEM_STRING( "pff_test_exp_orphans_syn" ),
			 24,
			 log_handle,
			 &error );
			libcerror_error_free( &error );

			/* Calling on non-existent parent path hits make_directory failure
			 */
			export_handle_export_orphan_items(
			 export_handle,
			 file,
			 _SYSTEM_STRING( "pff_no_such_dir_xyz/o" ),
			 21,
			 log_handle,
			 &error );
			libcerror_error_free( &error );

#if defined( HAVE_PFF_TEST_MEMORY )
			for( type_index = 0;
			     type_index < 12;
			     type_index++ )
			{
				pff_test_malloc_attempts_before_fail = type_index;
				export_handle_export_orphan_items(
				 export_handle,
				 file,
				 _SYSTEM_STRING( "pff_test_exp_orphans_mf" ),
				 23,
				 log_handle,
				 &error );
				pff_test_malloc_attempts_before_fail = -1;
				libcerror_error_free( &error );
			}
#endif
			export_handle->abort = 1;
			export_handle_export_orphan_items(
			 export_handle,
			 file,
			 _SYSTEM_STRING( "pff_test_exp_orphans_ab" ),
			 23,
			 log_handle,
			 &error );
			libcerror_error_free( &error );
			export_handle->abort = 0;

			if( libcdata_list_get_last_element(
			     internal_file->orphan_item_list,
			     &temp_list_elem,
			     NULL ) == 1 )
			{
				libcdata_list_remove_element(
				 internal_file->orphan_item_list,
				 temp_list_elem,
				 NULL );
				libcdata_list_element_free(
				 &temp_list_elem,
				 NULL,
				 NULL );
			}
		}
	}
	if( ( internal_file->recovered_item_list != NULL )
	 && ( internal_item->item_tree_node != NULL ) )
	{
		if( libcdata_list_append_value(
		     internal_file->recovered_item_list,
		     (intptr_t *) internal_item->item_tree_node,
		     &error ) == 1 )
		{
			export_handle_export_recovered_items(
			 export_handle,
			 file,
			 _SYSTEM_STRING( "pff_test_exp_recov_syn" ),
			 22,
			 log_handle,
			 &error );
			libcerror_error_free( &error );

			export_handle_export_recovered_items(
			 export_handle,
			 file,
			 _SYSTEM_STRING( "pff_test_exp_recov_syn" ),
			 22,
			 log_handle,
			 &error );
			libcerror_error_free( &error );

			export_handle_export_recovered_items(
			 export_handle,
			 file,
			 _SYSTEM_STRING( "pff_no_such_dir_xyz/r" ),
			 21,
			 log_handle,
			 &error );
			libcerror_error_free( &error );

#if defined( HAVE_PFF_TEST_MEMORY )
			for( type_index = 0;
			     type_index < 12;
			     type_index++ )
			{
				pff_test_malloc_attempts_before_fail = type_index;
				export_handle_export_recovered_items(
				 export_handle,
				 file,
				 _SYSTEM_STRING( "pff_test_exp_recov_mf" ),
				 21,
				 log_handle,
				 &error );
				pff_test_malloc_attempts_before_fail = -1;
				libcerror_error_free( &error );
			}
#endif
			export_handle->abort = 1;
			export_handle_export_recovered_items(
			 export_handle,
			 file,
			 _SYSTEM_STRING( "pff_test_exp_recov_ab" ),
			 21,
			 log_handle,
			 &error );
			libcerror_error_free( &error );
			export_handle->abort = 0;

			if( libcdata_list_get_last_element(
			     internal_file->recovered_item_list,
			     &temp_list_elem,
			     NULL ) == 1 )
			{
				libcdata_list_remove_element(
				 internal_file->recovered_item_list,
				 temp_list_elem,
				 NULL );
				libcdata_list_element_free(
				 &temp_list_elem,
				 NULL,
				 NULL );
			}
		}
	}
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	/* Exercise export_email_ftk, export_attachment_item, export_message_body_rtf,
	 * export_message_transport_headers, and invalid path error handling
	 */
	result = export_handle_export_email_ftk(
	          export_handle,
	          message,
	          0,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	result = export_handle_export_message_body_rtf(
	          export_handle,
	          message,
	          16,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	result = export_handle_export_message_body_html(
	          export_handle,
	          message,
	          16,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	result = export_handle_export_message_body_plain_text(
	          export_handle,
	          message,
	          16,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	result = export_handle_export_message_transport_headers(
	          export_handle,
	          message,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	result = export_handle_export_attachment_item(
	          export_handle,
	          message,
	          1,
	          export_handle->items_export_path,
	          dir_len,
	          log_handle,
	          &error );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	/* Exercise invalid path and NULL export_path errors across all item-type exporters
	 */
	export_handle_export_activity( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_appointment( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_contact( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_distribution_list( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_document( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email_ftk( export_handle, message, 16, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_meeting( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_note( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_rss_feed( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_task( export_handle, message, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_folder( export_handle, root_folder, 1, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_header( export_handle, message, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_body( export_handle, message, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_conversation_index( export_handle, message, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_transport_headers( export_handle, message, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_attachments( export_handle, message, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_recipients( export_handle, message, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_item_values( export_handle, message, _SYSTEM_STRING( "ItemValues.txt" ), 14, NULL, 0, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_activity( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_appointment( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_contact( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_distribution_list( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_document( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email_ftk( export_handle, message, 16, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_meeting( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_note( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_rss_feed( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_task( export_handle, message, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_folder( export_handle, root_folder, 1, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_header( export_handle, message, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_message_conversation_index( export_handle, message, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_item_values( export_handle, message, _SYSTEM_STRING( "ItemValues.txt" ), 14, _SYSTEM_STRING( "/nonexistent_pff_dir/x" ), 22, log_handle, &error );
	libcerror_error_free( &error );

	/* Exercise abort paths
	 */
	export_handle->abort = 1;
	export_handle_export_file( export_handle, file, log_handle, &error );
	libcerror_error_free( &error );
	export_handle->abort = 1;
	export_handle_export_items( export_handle, file, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle->abort = 1;
	export_handle_export_sub_folders( export_handle, root_folder, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle->abort = 1;
	export_handle_export_sub_messages( export_handle, root_folder, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle->abort = 1;
	export_handle_export_sub_items( export_handle, root_folder, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle->abort = 1;
	export_handle_export_attachments( export_handle, message, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle->abort = 0;

	/* Exercise malloc failure paths across all item exporters
	 */
	libcnotify_stream_set(
	 stream,
	 NULL );
	libcnotify_verbose_set(
	 1 );

	/* Calling each exporter a second time on the same index exercises the "already exists" path
	 */
	export_handle_export_activity( export_handle, message, 1, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_appointment( export_handle, message, 2, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_contact( export_handle, message, 3, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_distribution_list( export_handle, message, 4, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_document( export_handle, message, 5, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_email( export_handle, message, 6, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_meeting( export_handle, message, 7, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_note( export_handle, message, 8, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_rss_feed( export_handle, message, 9, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );
	export_handle_export_task( export_handle, message, 10, export_handle->items_export_path, dir_len, log_handle, &error );
	libcerror_error_free( &error );

#if defined( PFF_TEST_FUNCTION_HOOKS )
	for( hook_index = 0;
	     hook_index < 40;
	     hook_index++ )
	{
		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_activity( export_handle, message, 600 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_appointment( export_handle, message, 650 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_contact( export_handle, message, 700 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_distribution_list( export_handle, message, 750 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_document( export_handle, message, 800 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_email( export_handle, message, 850 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_email_ftk( export_handle, message, 16, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_meeting( export_handle, message, 900 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_note( export_handle, message, 950 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_rss_feed( export_handle, message, 1000 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_write_attempts_before_fail = hook_index;
		export_handle_export_task( export_handle, message, 1050 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_write_attempts_before_fail = -1;
		libcerror_error_free( &error );

		if( hook_index < 15 )
		{
			pff_test_write_attempts_before_fail = hook_index;
			export_handle_export_message_body( export_handle, message, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_write_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_write_attempts_before_fail = hook_index;
			export_handle_export_item_values( export_handle, message, _SYSTEM_STRING( "ItemValuesW.txt" ), 15, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_write_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_write_attempts_before_fail = hook_index;
			export_handle_export_recipients( export_handle, message, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_write_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_write_attempts_before_fail = hook_index;
			export_handle_export_message_header( export_handle, message, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_write_attempts_before_fail = -1;
			libcerror_error_free( &error );
		}
		if( hook_index < 4 )
		{
			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_activity( export_handle, message, 1100 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_note( export_handle, message, 1110 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_rss_feed( export_handle, message, 1120 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_task( export_handle, message, 1130 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_contact( export_handle, message, 1140 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_appointment( export_handle, message, 1150 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_meeting( export_handle, message, 1160 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_document( export_handle, message, 1170 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_distribution_list( export_handle, message, 1180 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_close_attempts_before_fail = hook_index;
			export_handle_export_email( export_handle, message, 1190 + hook_index, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_close_attempts_before_fail = -1;
			libcerror_error_free( &error );
		}
	}
#endif /* defined( PFF_TEST_FUNCTION_HOOKS ) */

#if defined( HAVE_PFF_TEST_MEMORY )
	for( fail_index = 0;
	     fail_index < 24;
	     fail_index++ )
	{
		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_activity( export_handle, message, 300 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_appointment( export_handle, message, 320 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_contact( export_handle, message, 340 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_distribution_list( export_handle, message, 360 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_document( export_handle, message, 380 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_email( export_handle, message, 400 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_meeting( export_handle, message, 420 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_note( export_handle, message, 440 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_rss_feed( export_handle, message, 460 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_task( export_handle, message, 480 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_folder( export_handle, root_folder, 500 + fail_index, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_item_values( export_handle, message, _SYSTEM_STRING( "ItemValues.txt" ), 14, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_message_body( export_handle, message, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_attachments( export_handle, message, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = fail_index;
		export_handle_export_recipients( export_handle, message, export_handle->items_export_path, dir_len, log_handle, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		if( fail_index < 16 )
		{
			pff_test_malloc_attempts_before_fail = fail_index;
			export_handle_export_sub_folders( export_handle, root_folder, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_malloc_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_malloc_attempts_before_fail = fail_index;
			export_handle_export_sub_messages( export_handle, root_folder, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_malloc_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_malloc_attempts_before_fail = fail_index;
			export_handle_export_sub_items( export_handle, root_folder, export_handle->items_export_path, dir_len, log_handle, &error );
			pff_test_malloc_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_malloc_attempts_before_fail = fail_index;
			export_handle_export_unknowns( export_handle, root_folder, &error );
			pff_test_malloc_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_malloc_attempts_before_fail = fail_index;
			export_handle_export_items( export_handle, file, _SYSTEM_STRING( "pff_test_exp_mf" ), 15, log_handle, &error );
			pff_test_malloc_attempts_before_fail = -1;
			libcerror_error_free( &error );

			pff_test_malloc_attempts_before_fail = fail_index;
			export_handle_export_file( export_handle, file, log_handle, &error );
			pff_test_malloc_attempts_before_fail = -1;
			libcerror_error_free( &error );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	libcnotify_verbose_set(
	 0 );
	libcnotify_stream_set(
	 stderr,
	 NULL );

	export_handle->abort = 1;
	export_handle_export_folder(
	 export_handle,
	 root_folder,
	 599,
	 export_handle->items_export_path,
	 dir_len,
	 log_handle,
	 &error );
	libcerror_error_free( &error );

	export_handle->export_mode = EXPORT_MODE_ALL;
	export_handle->abort = 1;
	export_handle_export_file( export_handle, file, log_handle, &error );
	libcerror_error_free( &error );
	export_handle->export_mode = EXPORT_MODE_ITEMS;
	export_handle->abort = 1;
	export_handle_export_file( export_handle, file, log_handle, &error );
	libcerror_error_free( &error );
	export_handle->export_mode = EXPORT_MODE_RECOVERED;
	export_handle->abort = 1;
	export_handle_export_file( export_handle, file, log_handle, &error );
	libcerror_error_free( &error );
	export_handle->abort = 0;

	/* Clean up
	 */
	export_handle->notify_stream = stdout;

	result = export_handle_free(
	          &export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 stream );

	stream = NULL;

	result = log_handle_close(
	          log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_item_free(
	          &message,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_item_free(
	          &root_folder,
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
		PFF_TEST_FPRINT_ERROR(
		 error );

		libcerror_error_free(
		 &error );
	}
	if( alloc_str != NULL )
	{
		memory_free(
		 alloc_str );
	}
	if( export_handle != NULL )
	{
		export_handle->notify_stream = stdout;

		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	if( log_handle != NULL )
	{
		log_handle_close(
		 log_handle,
		 NULL );
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( message != NULL )
	{
		libpff_item_free(
		 &message,
		 NULL );
	}
	if( root_folder != NULL )
	{
		libpff_item_free(
		 &root_folder,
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
	return( 0 );
}

/* Tests NULL argument error cases across export_handle functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_export_handle_null_args(
     void )
{
	FILE *stream                        = NULL;
	export_handle_t *export_handle      = NULL;
	item_file_t *item_file              = NULL;
	libcerror_error_t *error            = NULL;
	libpff_record_entry_t *record_entry = NULL;
	libpff_record_set_t *record_set     = NULL;
	system_character_t *str_out         = NULL;
	size_t str_out_size                 = 0;
	uint32_t value_32bit                = 0;
	int result                          = 0;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stream = tmpfile();

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	libcnotify_stream_set(
	 stream,
	 NULL );

	export_handle->notify_stream = stream;

	/* Test NULL arguments on every export_handle function
	 */
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_create_default_item_directory( NULL, 0, NULL, 0, NULL, 0, NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_create_default_item_directory( export_handle, 0, NULL, 0, NULL, 0, NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_create_default_item_directory( export_handle, 0, _SYSTEM_STRING( "Item" ), 4, NULL, 0, NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_create_default_item_directory( export_handle, 0, _SYSTEM_STRING( "Item" ), 4, _SYSTEM_STRING( "." ), 1, NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_create_default_item_directory( export_handle, 0, _SYSTEM_STRING( "Item" ), 4, _SYSTEM_STRING( "." ), 1, &str_out, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_create_item_file( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_create_item_file( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_create_item_file( export_handle, _SYSTEM_STRING( "." ), 1, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_create_item_file( export_handle, _SYSTEM_STRING( "." ), 1, _SYSTEM_STRING( "a.txt" ), 5, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_item( NULL, NULL, 0, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	result = export_handle_export_item( export_handle, NULL, 0, 0, NULL, 0, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_record_set_to_item_file( NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_record_set_to_item_file( export_handle, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_multi_value_to_item_file( NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_multi_value_to_item_file( export_handle, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_item_values( NULL, NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_item_values( export_handle, NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_sub_items( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_sub_items( export_handle, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_item_get_record_entry_by_type( NULL, NULL, 0, 0, 0, NULL, NULL, 0, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_item_get_record_entry_by_type( export_handle, NULL, 0, 0, 0, &record_set, &record_entry, 0, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_record_set_get_value_32bit_by_type( NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_record_set_get_value_32bit_by_type( export_handle, NULL, 0, &value_32bit, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_item_get_value_32bit_by_type( NULL, NULL, 0, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_item_get_value_32bit_by_type( export_handle, NULL, 0, 0, &value_32bit, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_item_get_value_string_by_type( NULL, NULL, 0, 0, NULL, 0, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_item_get_value_string_by_type( export_handle, NULL, 0, 0, NULL, 0, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_item_create_value_string_by_type( NULL, NULL, 0, 0, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_item_create_value_string_by_type( export_handle, NULL, 0, 0, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_item_create_value_string_by_type( export_handle, NULL, 0, 0, &str_out, &str_out_size, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_item_value_to_item_file( NULL, NULL, NULL, NULL, 0, NULL, 0, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_item_value_to_item_file( export_handle, NULL, NULL, NULL, 0, NULL, 0, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_header( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_header( export_handle, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_header_to_item_file( NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_body( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_body_html( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_body_html_to_item_file( NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_body_rtf( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_body_rtf_to_item_file( NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_body_plain_text( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_body_plain_text_to_item_file( NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_conversation_index( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_conversation_index_to_item_file( NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_transport_headers( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_message_transport_headers_to_item_file( NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_attachments( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_attachment( NULL, NULL, 0, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_get_attachment_filename( NULL, NULL, 0, 0, NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_attachment_data( NULL, NULL, 0, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_attachment_item( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_recipients( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_recipients_to_item_file( NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_activity( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_activity( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_appointment( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_appointment( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_contact( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_contact( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_distribution_list( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_distribution_list( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_document( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_document( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_email( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_email( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_email_ftk( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_email_ftk( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_meeting( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_meeting( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_note( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_note( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_rss_feed( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_rss_feed( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_task( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_task( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );

	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_get_folder_name( NULL, NULL, 0, NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_folder( NULL, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_folder( export_handle, NULL, 0, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_sub_folders( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_sub_messages( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_unknowns( NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_items( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_items( export_handle, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_orphan_items( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_orphan_items( export_handle, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_recovered_items( NULL, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_recovered_items( export_handle, NULL, NULL, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_file( NULL, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "res", export_handle_export_file( export_handle, NULL, NULL, &error ), -1 );
	libcerror_error_free( &error );

	(void) item_file;

	export_handle->notify_stream = stdout;

	file_stream_close(
	 stream );

	stream = NULL;

	result = export_handle_free(
	          &export_handle,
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
	if( export_handle != NULL )
	{
		export_handle->notify_stream = stdout;

		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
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
	 "export_handle_initialize",
	 pff_test_tools_export_handle_initialize );

	PFF_TEST_RUN(
	 "export_handle_setters",
	 pff_test_tools_export_handle_setters );

	PFF_TEST_RUN(
	 "export_handle_null_args",
	 pff_test_tools_export_handle_null_args );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "export_handle_formatters",
	 pff_test_tools_export_handle_formatters );

	PFF_TEST_RUN(
	 "export_handle_synthetic_items",
	 pff_test_tools_export_handle_synthetic_items );

#endif

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	PFF_TEST_RUN_WITH_ARGS(
	 "export_handle_export_with_source",
	 pff_test_tools_export_handle_export_with_source,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

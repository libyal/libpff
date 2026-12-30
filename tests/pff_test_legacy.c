/*
 * Library legacy functions test program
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
#include <byte_stream.h>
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

#include "../libpff/libpff_codepage.h"
#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_file.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_item.h"
#include "../libpff/libpff_item_descriptor.h"
#include "../libpff/libpff_item_values.h"
#include "../libpff/libpff_legacy.h"
#include "../libpff/libpff_name_to_id_map.h"
#include "../libpff/libpff_record_entry.h"
#include "../libpff/libpff_record_set.h"
#include "../libpff/libpff_table.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_file_get_orphan_item function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_file_get_orphan_item(
     void )
{
	libcerror_error_t *error      = NULL;
	libpff_item_t *orphan_item    = NULL;
	int result                    = 0;

	/* Test error cases
	 */
	result = libpff_file_get_orphan_item(
	          NULL,
	          0,
	          &orphan_item,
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

/* Tests the libpff_file_get_recovered_item function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_file_get_recovered_item(
     void )
{
	libcerror_error_t *error            = NULL;
	libpff_item_t *recovered_item       = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_file_get_recovered_item(
	          NULL,
	          0,
	          &recovered_item,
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

/* Tests the libpff_item_clone function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_clone(
     void )
{
	libcerror_error_t *error            = NULL;
	libpff_item_t *item                 = NULL;
	int result                          = 0;

	/* Test regular cases
	 */
	item = NULL;

	result = libpff_item_clone(
	          &item,
	          NULL,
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
	result = libpff_item_clone(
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

	item = (libpff_item_t *) 0x12345678UL;

	result = libpff_item_clone(
	          &item,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_item_get_number_of_sets function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_number_of_sets(
     void )
{
	libcerror_error_t *error            = NULL;
	uint32_t number_of_sets             = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_number_of_sets(
	          NULL,
	          &number_of_sets,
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

/* Tests the libpff_item_get_entry_type function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_type(
     void )
{
	libcerror_error_t *error                            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	uint32_t entry_type                                 = 0;
	uint32_t value_type                                 = 0;
	int result                                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_type(
	          NULL,
	          0,
	          0,
	          &entry_type,
	          &value_type,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_item_get_value_type function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_value_type(
     void )
{
	libcerror_error_t *error            = NULL;
	uint32_t value_type                 = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_value_type(
	          NULL,
	          0,
	          0,
	          &value_type,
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

/* Tests the libpff_item_get_entry_value functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "Subject";
	uint8_t *value_data                 = NULL;
	uint16_t utf16_entry_name           = L'S';
	uint32_t value_type                 = 0;
	size_t utf8_string_size             = 0;
	size_t value_data_size              = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value(
	          NULL,
	          0,
	          0,
	          &value_type,
	          &value_data,
	          &value_data_size,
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

	result = libpff_item_get_entry_value_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          7,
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

	result = libpff_item_get_entry_value_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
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

	result = libpff_item_get_entry_value_utf8_string(
	          NULL,
	          0,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          utf8_string_size,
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

	result = libpff_item_get_entry_value_utf8_string_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          7,
	          &( utf8_entry_name[ 0 ] ),
	          utf8_string_size,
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

	result = libpff_item_get_entry_value_utf8_string_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &( utf8_entry_name[ 0 ] ),
	          utf8_string_size,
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

/* Tests the libpff_item_get_entry_value_boolean functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_boolean(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "Read";
	uint8_t entry_value                 = 0;
	uint16_t utf16_entry_name           = L'R';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_boolean(
	          NULL,
	          0,
	          0,
	          &entry_value,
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

	result = libpff_item_get_entry_value_boolean_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          4,
	          &entry_value,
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

	result = libpff_item_get_entry_value_boolean_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &entry_value,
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

/* Tests the libpff_item_get_entry_value_16bit functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_16bit(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "UnreadCount";
	uint16_t entry_value                = 0;
	uint16_t utf16_entry_name           = L'U';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_16bit(
	          NULL,
	          0,
	          0,
	          &entry_value,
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

	result = libpff_item_get_entry_value_16bit_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          11,
	          &entry_value,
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

	result = libpff_item_get_entry_value_16bit_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &entry_value,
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

/* Tests the libpff_item_get_entry_value_32bit functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_32bit(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "MessageCount";
	uint32_t entry_value                = 0;
	uint16_t utf16_entry_name           = L'M';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_32bit(
	          NULL,
	          0,
	          0,
	          &entry_value,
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

	result = libpff_item_get_entry_value_32bit_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          12,
	          &entry_value,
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

	result = libpff_item_get_entry_value_32bit_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &entry_value,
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

/* Tests the libpff_item_get_entry_value_64bit functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_64bit(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "ConversationIndex";
	uint64_t entry_value                = 0;
	uint16_t utf16_entry_name           = L'C';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_64bit(
	          NULL,
	          0,
	          0,
	          &entry_value,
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

	result = libpff_item_get_entry_value_64bit_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          17,
	          &entry_value,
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

	result = libpff_item_get_entry_value_64bit_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &entry_value,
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

/* Tests the libpff_item_get_entry_value_filetime functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_filetime(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "CreationTime";
	uint64_t entry_value                = 0;
	uint16_t utf16_entry_name           = L'C';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_filetime(
	          NULL,
	          0,
	          0,
	          &entry_value,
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

	result = libpff_item_get_entry_value_filetime_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          12,
	          &entry_value,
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

	result = libpff_item_get_entry_value_filetime_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &entry_value,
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

/* Tests the libpff_item_get_entry_value_size functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_size(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "MessageSize";
	size_t entry_value                  = 0;
	uint16_t utf16_entry_name           = L'M';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_size(
	          NULL,
	          0,
	          0,
	          &entry_value,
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

	result = libpff_item_get_entry_value_size_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          11,
	          &entry_value,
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

	result = libpff_item_get_entry_value_size_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &entry_value,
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

/* Tests the libpff_item_get_entry_value_floating_point functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_floating_point(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "Priority";
	double entry_value                  = 0.0;
	uint16_t utf16_entry_name           = L'P';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_floating_point(
	          NULL,
	          0,
	          0,
	          &entry_value,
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

	result = libpff_item_get_entry_value_floating_point_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          8,
	          &entry_value,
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

	result = libpff_item_get_entry_value_floating_point_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &entry_value,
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

/* Tests the libpff_item_get_entry_value_utf8_string_size functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_utf8_string_size(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "Subject";
	size_t utf8_string_size             = 0;
	uint16_t utf16_entry_name           = L'S';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_utf8_string_size(
	          NULL,
	          0,
	          0,
	          &utf8_string_size,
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

	result = libpff_item_get_entry_value_utf8_string_size_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          7,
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

	result = libpff_item_get_entry_value_utf8_string_size_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_item_get_entry_value_utf16_string_size functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_utf16_string_size(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "Subject";
	size_t utf16_string_size            = 0;
	uint16_t utf16_entry_name           = L'S';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_utf16_string_size(
	          NULL,
	          0,
	          0,
	          &utf16_string_size,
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

	result = libpff_item_get_entry_value_utf16_string_size_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          7,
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

	result = libpff_item_get_entry_value_utf16_string_size_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_item_get_entry_value_utf16_string functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_utf16_string(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "Subject";
	uint16_t utf16_entry_name           = L'S';
	uint16_t utf16_string               = 0x00;
	size_t utf16_string_size            = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_utf16_string(
	          NULL,
	          0,
	          0,
	          &utf16_string,
	          utf16_string_size,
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

	result = libpff_item_get_entry_value_utf16_string_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          7,
	          &utf16_string,
	          utf16_string_size,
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

	result = libpff_item_get_entry_value_utf16_string_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &utf16_string,
	          utf16_string_size,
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

/* Tests the libpff_item_get_entry_value_binary_data_size functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_binary_data_size(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *utf8_entry_name            = (uint8_t *) "Attachment";
	size_t binary_data_size             = 0;
	uint16_t utf16_entry_name           = L'A';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_binary_data_size(
	          NULL,
	          0,
	          0,
	          &binary_data_size,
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

	result = libpff_item_get_entry_value_binary_data_size_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          10,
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

	result = libpff_item_get_entry_value_binary_data_size_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_item_get_entry_value_binary_data functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_binary_data(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *binary_data                = (uint8_t *) "Attachment";
	uint8_t *utf8_entry_name            = (uint8_t *) "Attachment";
	size_t binary_data_size             = 0;
	uint16_t utf16_entry_name           = L'A';
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_binary_data(
	          NULL,
	          0,
	          0,
	          &( binary_data[ 0 ] ),
	          binary_data_size,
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

	result = libpff_item_get_entry_value_binary_data_by_utf8_name(
	          NULL,
	          0,
	          &( utf8_entry_name[ 0 ] ),
	          10,
	          &( binary_data[ 0 ] ),
	          binary_data_size,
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

	result = libpff_item_get_entry_value_binary_data_by_utf16_name(
	          NULL,
	          0,
	          &utf16_entry_name,
	          1,
	          &( binary_data[ 0 ] ),
	          binary_data_size,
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

/* Tests the libpff_item_get_entry_value_guid function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_value_guid(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t guid[ 16 ]                  = { 0 };
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_value_guid(
	          NULL,
	          0,
	          0,
	          &( guid[ 0 ] ),
	          sizeof( guid ),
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

/* Tests the libpff_item_get_entry_multi_value function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_item_get_entry_multi_value(
     void )
{
	libcerror_error_t *error            = NULL;
	libpff_multi_value_t *multi_value   = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_item_get_entry_multi_value(
	          NULL,
	          0,
	          0,
	          &multi_value,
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

/* Tests the libpff_record_entry_get_value_data_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_data_size(
     void )
{
	libcerror_error_t *error            = NULL;
	size_t value_data_size              = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_data_size(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_copy_value_data function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_copy_value_data(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t value_data[ 8 ]             = { 0 };
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_copy_value_data(
	          NULL,
	          &( value_data[ 0 ] ),
	          sizeof( value_data ),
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

/* Tests the libpff_record_entry_get_value_boolean function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_boolean(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t value_boolean               = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_boolean(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_value_16bit function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_16bit(
     void )
{
	libcerror_error_t *error            = NULL;
	uint16_t value_16bit                = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_16bit(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_value_32bit function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_32bit(
     void )
{
	libcerror_error_t *error            = NULL;
	uint32_t value_32bit                = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_32bit(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_value_64bit function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_64bit(
     void )
{
	libcerror_error_t *error            = NULL;
	uint64_t value_64bit                = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_64bit(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_value_filetime function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_filetime(
     void )
{
	libcerror_error_t *error            = NULL;
	uint64_t value_64bit                = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_filetime(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_value_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_size(
     void )
{
	libcerror_error_t *error            = NULL;
	size_t value_size                   = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_size(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_value_floating_point function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_floating_point(
     void )
{
	libcerror_error_t *error            = NULL;
	double value_floating_point         = 0.0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_floating_point(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_value_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_utf8_string_size(
     void )
{
	libcerror_error_t *error            = NULL;
	size_t utf8_string_size             = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_utf8_string_size(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_value_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_utf8_string(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t utf8_string[ 64 ]           = { 0 };
	size_t utf8_string_size             = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_utf8_string(
	          NULL,
	          &( utf8_string[ 0 ] ),
	          utf8_string_size,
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

/* Tests the libpff_record_entry_get_value_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_utf16_string_size(
     void )
{
	libcerror_error_t *error            = NULL;
	size_t utf16_string_size            = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_utf16_string_size(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_record_entry_get_value_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_record_entry_get_value_utf16_string(
     void )
{
	libcerror_error_t *error            = NULL;
	uint16_t utf16_string[ 64 ]         = { 0 };
	size_t utf16_string_size            = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_record_entry_get_value_utf16_string(
	          NULL,
	          &( utf16_string[ 0 ] ),
	          utf16_string_size,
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

/* Helper to populate a record entry for legacy tests
 * Returns 1 if successful or -1 on error
 */
static int pff_test_legacy_set_record_entry(
            libpff_internal_record_entry_t *internal_record_entry,
            uint32_t entry_type,
            uint32_t value_type,
            const uint8_t *data,
            size_t data_size )
{
	if( internal_record_entry == NULL )
	{
		return( -1 );
	}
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
		                                                 sizeof( uint8_t ) * data_size );

		if( internal_record_entry->value_data == NULL )
		{
			return( -1 );
		}
		if( memory_copy(
		     internal_record_entry->value_data,
		     data,
		     data_size ) == NULL )
		{
			memory_free(
			 internal_record_entry->value_data );

			internal_record_entry->value_data = NULL;

			return( -1 );
		}
		internal_record_entry->value_data_size = data_size;
	}
	return( 1 );
}

/* Helper to append a named entry to name_to_id_map_list (ASCII name)
 * Returns 1 if successful or -1 on error
 */
static int pff_test_legacy_add_map_entry(
            libcdata_list_t *name_to_id_map_list,
            uint32_t identifier,
            const char *name,
            size_t name_length,
            libpff_internal_name_to_id_map_entry_t **out_entry,
            libcerror_error_t **error )
{
	libpff_internal_name_to_id_map_entry_t *imap = NULL;
	libpff_name_to_id_map_entry_t *map_entry     = NULL;

	if( libpff_name_to_id_map_entry_initialize(
	     &map_entry,
	     error ) != 1 )
	{
		return( -1 );
	}
	imap                  = (libpff_internal_name_to_id_map_entry_t *) map_entry;
	imap->identifier      = identifier;
	imap->type            = LIBPFF_NAME_TO_ID_MAP_ENTRY_TYPE_STRING;
	imap->is_ascii_string = 1;
	imap->value_size      = name_length + 1;
	imap->string_value    = (uint8_t *) memory_allocate(
	                                     sizeof( uint8_t ) * ( name_length + 1 ) );

	if( imap->string_value == NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &map_entry,
		 NULL );

		return( -1 );
	}
	if( memory_copy(
	     imap->string_value,
	     name,
	     name_length + 1 ) == NULL )
	{
		libpff_name_to_id_map_entry_free(
		 &map_entry,
		 NULL );

		return( -1 );
	}
	if( libcdata_list_append_value(
	     name_to_id_map_list,
	     (intptr_t *) map_entry,
	     error ) != 1 )
	{
		libpff_name_to_id_map_entry_free(
		 &map_entry,
		 NULL );

		return( -1 );
	}
	if( out_entry != NULL )
	{
		*out_entry = imap;
	}
	return( 1 );
}

/* Tests all legacy item functions with a populated synthetic item
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_with_synthetic_item(
     void )
{
	uint8_t bin_buf[ 16 ];
	uint8_t bin_data[ 8 ]         = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88 };
	uint8_t bool_data[ 1 ]        = { 0x01 };
	uint8_t float32_data[ 4 ]     = { 0x00, 0x00, 0xc0, 0x3f };
	uint8_t float64_data[ 8 ]     = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40 };
	uint8_t guid_buf[ 16 ];
	uint8_t guid_data[ 16 ]       = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10
	};
	uint8_t int16_data[ 2 ]       = { 0x34, 0x12 };
	uint8_t int32_data[ 4 ]       = { 0x78, 0x56, 0x34, 0x12 };
	uint8_t int64_data[ 8 ]       = { 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11 };
	uint8_t mv_data[ 16 ]         = {
		0x01, 0x00, 0x00, 0x00,
		0x08, 0x00, 0x00, 0x00,
		0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x00, 0x11
	};
	uint8_t str_ascii[ 6 ]        = { 'H', 'e', 'l', 'l', 'o', 0 };
	uint8_t str_utf16_le[ 6 ]     = { 'H', 0, 'i', 0, 0, 0 };
	uint8_t utf8_buf[ 32 ];
	uint16_t utf16_buf[ 32 ];
	uint16_t u16_missing[ 5 ]     = { 'N', 'o', 'n', 'e', 0 };
	uint16_t u16_p1[ 3 ]          = { 'P', '1', 0 };
	uint16_t u16_p2[ 3 ]          = { 'P', '2', 0 };
	uint16_t u16_p3[ 3 ]          = { 'P', '3', 0 };
	uint16_t u16_p4[ 3 ]          = { 'P', '4', 0 };
	uint16_t u16_p5[ 3 ]          = { 'P', '5', 0 };
	uint16_t u16_p7[ 3 ]          = { 'P', '7', 0 };
	uint16_t u16_p9[ 3 ]          = { 'P', '9', 0 };
	uint16_t u16_pa[ 3 ]          = { 'P', 'A', 0 };

	libcdata_list_t *map_list                = NULL;
	libcdata_tree_node_t *tree_node          = NULL;
	libcerror_error_t *error                 = NULL;
	libpff_internal_name_to_id_map_entry_t *imap[ 10 ];
	libpff_internal_item_t *internal_item    = NULL;
	libpff_io_handle_t *io_handle            = NULL;
	libpff_item_descriptor_t *item_desc      = NULL;
	libpff_item_t *cloned_item               = NULL;
	libpff_item_t *item                      = NULL;
	libpff_multi_value_t *multi_value        = NULL;
	libpff_name_to_id_map_entry_t *map_entry = NULL;
	libpff_record_entry_t *record_entry      = NULL;
	libpff_record_set_t *record_set          = NULL;
	uint8_t *val_data                        = NULL;
	double val_double                        = 0.0;
	size_t val_size                          = 0;
	uint64_t val_64bit                       = 0;
	uint32_t entry_type                      = 0;
	uint32_t number_of_sets                  = 0;
	uint32_t val_32bit                       = 0;
	uint32_t value_type                      = 0;
	uint16_t val_16bit                       = 0;
	uint8_t val_bool                         = 0;
	int entry_index                          = 0;
	int result                               = 0;

	/* Build synthetic item with name-to-id map and 12 typed entries
	 */
	result = libcdata_list_initialize(
	          &map_list,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x8001, "P1", 2, &( imap[ 0 ] ), &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x8002, "P2", 2, &( imap[ 1 ] ), &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x8003, "P3", 2, &( imap[ 2 ] ), &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x8004, "P4", 2, &( imap[ 3 ] ), &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x8005, "P5", 2, &( imap[ 4 ] ), &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x8006, "P6", 2, &( imap[ 5 ] ), &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x8007, "P7", 2, &( imap[ 6 ] ), &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x8008, "P8", 2, &( imap[ 7 ] ), &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x8009, "P9", 2, &( imap[ 8 ] ), &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "add", pff_test_legacy_add_map_entry( map_list, 0x800a, "PA", 2, &( imap[ 9 ] ), &error ), 1 );

	result = libpff_item_descriptor_initialize( &item_desc, 0x200024, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &tree_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_set_value( tree_node, (intptr_t *) item_desc, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	item_desc = NULL;

	result = libpff_io_handle_initialize( &io_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_item_initialize( &item, io_handle, NULL, map_list, NULL, NULL, NULL, tree_node, LIBPFF_ITEM_FLAGS_DEFAULT, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	internal_item                 = (libpff_internal_item_t *) item;
	internal_item->type           = LIBPFF_ITEM_TYPE_EMAIL;
	internal_item->ascii_codepage = LIBPFF_CODEPAGE_WINDOWS_1252;

	if( internal_item->item_values == NULL )
	{
		result = libpff_item_values_initialize( &( internal_item->item_values ), 0x200024, 0, 0, 0, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	result = libpff_table_initialize( &( internal_item->item_values->table ), 0x200024, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_record_set_initialize( &record_set, 12, LIBPFF_CODEPAGE_WINDOWS_1252, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	libpff_record_set_get_entry_by_index( record_set, 0, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8001, LIBPFF_VALUE_TYPE_BOOLEAN, bool_data, 1 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 0 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 1, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8002, LIBPFF_VALUE_TYPE_INTEGER_16BIT_SIGNED, int16_data, 2 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 1 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 2, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8003, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_data, 4 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 2 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 3, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8004, LIBPFF_VALUE_TYPE_INTEGER_64BIT_SIGNED, int64_data, 8 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 3 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 4, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8005, LIBPFF_VALUE_TYPE_FILETIME, int64_data, 8 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 4 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 5, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8006, LIBPFF_VALUE_TYPE_FLOAT_32BIT, float32_data, 4 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 5 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 6, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8007, LIBPFF_VALUE_TYPE_DOUBLE_64BIT, float64_data, 8 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 6 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 7, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8008, LIBPFF_VALUE_TYPE_STRING_ASCII, str_ascii, 6 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 7 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 8, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8009, LIBPFF_VALUE_TYPE_STRING_UNICODE, str_utf16_le, 6 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 8 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 9, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x800a, LIBPFF_VALUE_TYPE_BINARY_DATA, bin_data, 8 );
	( (libpff_internal_record_entry_t *) record_entry )->name_to_id_map_entry = imap[ 9 ];
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 10, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x800b, LIBPFF_VALUE_TYPE_GUID, guid_data, 16 );
	libpff_record_entry_free( &record_entry, &error );

	libpff_record_set_get_entry_by_index( record_set, 11, &record_entry, &error );
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x800c, LIBPFF_VALUE_TYPE_MULTI_VALUE_BINARY_DATA, mv_data, 16 );
	libpff_record_entry_free( &record_entry, &error );

	result = libcdata_array_append_entry( internal_item->item_values->table->record_sets_array, &entry_index, (intptr_t *) record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	record_set = NULL;

	/* Test libpff_item_clone
	 */
	result = libpff_item_clone( &cloned_item, item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "cloned_item", cloned_item );
	result = libpff_item_free( &cloned_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test libpff_item_get_number_of_sets
	 */
	result = libpff_item_get_number_of_sets( item, &number_of_sets, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_UINT32( "number_of_sets", number_of_sets, 1 );

	/* Test libpff_item_get_entry_type and libpff_item_get_value_type
	 */
	result = libpff_item_get_entry_type( item, 0, 0, &entry_type, &value_type, &map_entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_UINT32( "entry_type", entry_type, 0x8001 );
	result = libpff_item_get_entry_type( item, 0, 99, &entry_type, &value_type, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_value_type( item, 0, 0x8001, &value_type, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_UINT32( "value_type", value_type, LIBPFF_VALUE_TYPE_BOOLEAN );
	result = libpff_item_get_value_type( item, 0, 0x9999, &value_type, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	/* Test libpff_item_get_entry_value (+ by_utf8_name / by_utf16_name)
	 */
	result = libpff_item_get_entry_value( item, 0, 0x8003, &value_type, &val_data, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP | LIBPFF_ENTRY_VALUE_FLAG_MATCH_ANY_VALUE_TYPE, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_SIZE( "val_size", val_size, (size_t) 4 );
	result = libpff_item_get_entry_value( item, 0, 0x9999, &value_type, &val_data, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP | LIBPFF_ENTRY_VALUE_FLAG_MATCH_ANY_VALUE_TYPE, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libpff_item_get_entry_value_by_utf8_name( item, 0, (uint8_t *) "P3", 2, &value_type, &val_data, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_by_utf8_name( item, 0, (uint8_t *) "None", 4, &value_type, &val_data, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_by_utf8_name( item, 0, (uint8_t *) "P3", 2, NULL, &val_data, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_by_utf8_name( item, 0, (uint8_t *) "P3", 2, &value_type, NULL, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_by_utf8_name( item, 0, (uint8_t *) "P3", 2, &value_type, &val_data, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_entry_value_by_utf16_name( item, 0, u16_p3, 2, &value_type, &val_data, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_by_utf16_name( item, 0, u16_missing, 4, &value_type, &val_data, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_by_utf16_name( item, 0, u16_p3, 2, NULL, &val_data, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_by_utf16_name( item, 0, u16_p3, 2, &value_type, NULL, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_by_utf16_name( item, 0, u16_p3, 2, &value_type, &val_data, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test boolean (by type, utf8 name, utf16 name + missing + NULL out)
	 */
	result = libpff_item_get_entry_value_boolean( item, 0, 0x8001, &val_bool, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_boolean( item, 0, 0x9999, &val_bool, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_boolean( item, 0, 0x8001, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_boolean_by_utf8_name( item, 0, (uint8_t *) "P1", 2, &val_bool, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_boolean_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_bool, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_boolean_by_utf8_name( item, 0, (uint8_t *) "P1", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_boolean_by_utf16_name( item, 0, u16_p1, 2, &val_bool, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_boolean_by_utf16_name( item, 0, u16_missing, 4, &val_bool, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_boolean_by_utf16_name( item, 0, u16_p1, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test 16bit
	 */
	result = libpff_item_get_entry_value_16bit( item, 0, 0x8002, &val_16bit, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_16bit( item, 0, 0x9999, &val_16bit, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_16bit( item, 0, 0x8002, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_16bit_by_utf8_name( item, 0, (uint8_t *) "P2", 2, &val_16bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_16bit_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_16bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_16bit_by_utf8_name( item, 0, (uint8_t *) "P2", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_16bit_by_utf16_name( item, 0, u16_p2, 2, &val_16bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_16bit_by_utf16_name( item, 0, u16_missing, 4, &val_16bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_16bit_by_utf16_name( item, 0, u16_p2, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test 32bit
	 */
	result = libpff_item_get_entry_value_32bit( item, 0, 0x8003, &val_32bit, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_32bit( item, 0, 0x9999, &val_32bit, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_32bit( item, 0, 0x8003, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_32bit_by_utf8_name( item, 0, (uint8_t *) "P3", 2, &val_32bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_32bit_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_32bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_32bit_by_utf8_name( item, 0, (uint8_t *) "P3", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_32bit_by_utf16_name( item, 0, u16_p3, 2, &val_32bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_32bit_by_utf16_name( item, 0, u16_missing, 4, &val_32bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_32bit_by_utf16_name( item, 0, u16_p3, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test 64bit
	 */
	result = libpff_item_get_entry_value_64bit( item, 0, 0x8004, &val_64bit, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_64bit( item, 0, 0x9999, &val_64bit, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_64bit( item, 0, 0x8004, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_64bit_by_utf8_name( item, 0, (uint8_t *) "P4", 2, &val_64bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_64bit_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_64bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_64bit_by_utf8_name( item, 0, (uint8_t *) "P4", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_64bit_by_utf16_name( item, 0, u16_p4, 2, &val_64bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_64bit_by_utf16_name( item, 0, u16_missing, 4, &val_64bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_64bit_by_utf16_name( item, 0, u16_p4, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test filetime
	 */
	result = libpff_item_get_entry_value_filetime( item, 0, 0x8005, &val_64bit, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_filetime( item, 0, 0x9999, &val_64bit, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_filetime( item, 0, 0x8005, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_filetime_by_utf8_name( item, 0, (uint8_t *) "P5", 2, &val_64bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_filetime_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_64bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_filetime_by_utf8_name( item, 0, (uint8_t *) "P5", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_filetime_by_utf16_name( item, 0, u16_p5, 2, &val_64bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_filetime_by_utf16_name( item, 0, u16_missing, 4, &val_64bit, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_filetime_by_utf16_name( item, 0, u16_p5, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test size (32-bit and 64-bit)
	 */
	result = libpff_item_get_entry_value_size( item, 0, 0x8003, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_size( item, 0, 0x8004, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_size( item, 0, 0x9999, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_size( item, 0, 0x8003, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_size_by_utf8_name( item, 0, (uint8_t *) "P3", 2, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_size_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_size_by_utf8_name( item, 0, (uint8_t *) "P3", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_size_by_utf16_name( item, 0, u16_p4, 2, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_size_by_utf16_name( item, 0, u16_missing, 4, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_size_by_utf16_name( item, 0, u16_p4, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test floating point (32-bit and 64-bit)
	 */
	result = libpff_item_get_entry_value_floating_point( item, 0, 0x8006, &val_double, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_floating_point( item, 0, 0x8007, &val_double, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_floating_point( item, 0, 0x9999, &val_double, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_floating_point( item, 0, 0x8007, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_floating_point_by_utf8_name( item, 0, (uint8_t *) "P6", 2, &val_double, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_floating_point_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_double, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_floating_point_by_utf8_name( item, 0, (uint8_t *) "P6", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_floating_point_by_utf16_name( item, 0, u16_p7, 2, &val_double, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_floating_point_by_utf16_name( item, 0, u16_missing, 4, &val_double, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_floating_point_by_utf16_name( item, 0, u16_p7, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test UTF-8 string size and value (ASCII + Unicode entries)
	 */
	result = libpff_item_get_entry_value_utf8_string_size( item, 0, 0x8008, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf8_string_size( item, 0, 0x9999, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf8_string_size( item, 0, 0x8008, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_utf8_string_size_by_utf8_name( item, 0, (uint8_t *) "P8", 2, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf8_string_size_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf8_string_size_by_utf8_name( item, 0, (uint8_t *) "P8", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_utf8_string_size_by_utf16_name( item, 0, u16_p9, 2, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf8_string_size_by_utf16_name( item, 0, u16_missing, 4, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf8_string_size_by_utf16_name( item, 0, u16_p9, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_entry_value_utf8_string( item, 0, 0x8008, utf8_buf, 32, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf8_string( item, 0, 0x9999, utf8_buf, 32, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf8_string( item, 0, 0x8008, utf8_buf, 1, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_utf8_string_by_utf8_name( item, 0, (uint8_t *) "P8", 2, utf8_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf8_string_by_utf8_name( item, 0, (uint8_t *) "None", 4, utf8_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf8_string_by_utf8_name( item, 0, (uint8_t *) "P8", 2, utf8_buf, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_utf8_string_by_utf16_name( item, 0, u16_p9, 2, utf8_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf8_string_by_utf16_name( item, 0, u16_missing, 4, utf8_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf8_string_by_utf16_name( item, 0, u16_p9, 2, utf8_buf, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test UTF-16 string size and value
	 */
	result = libpff_item_get_entry_value_utf16_string_size( item, 0, 0x8008, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf16_string_size( item, 0, 0x9999, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf16_string_size( item, 0, 0x8008, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_utf16_string_size_by_utf8_name( item, 0, (uint8_t *) "P8", 2, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf16_string_size_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf16_string_size_by_utf8_name( item, 0, (uint8_t *) "P8", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_utf16_string_size_by_utf16_name( item, 0, u16_p9, 2, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf16_string_size_by_utf16_name( item, 0, u16_missing, 4, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf16_string_size_by_utf16_name( item, 0, u16_p9, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_entry_value_utf16_string( item, 0, 0x8008, utf16_buf, 32, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf16_string( item, 0, 0x9999, utf16_buf, 32, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf16_string( item, 0, 0x8008, utf16_buf, 1, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_utf16_string_by_utf8_name( item, 0, (uint8_t *) "P8", 2, utf16_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf16_string_by_utf8_name( item, 0, (uint8_t *) "None", 4, utf16_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf16_string_by_utf8_name( item, 0, (uint8_t *) "P8", 2, utf16_buf, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_utf16_string_by_utf16_name( item, 0, u16_p9, 2, utf16_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_utf16_string_by_utf16_name( item, 0, u16_missing, 4, utf16_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_utf16_string_by_utf16_name( item, 0, u16_p9, 2, utf16_buf, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test binary data size and value
	 */
	result = libpff_item_get_entry_value_binary_data_size( item, 0, 0x800a, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_binary_data_size( item, 0, 0x9999, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_binary_data_size( item, 0, 0x800a, NULL, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_binary_data_size_by_utf8_name( item, 0, (uint8_t *) "PA", 2, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_binary_data_size_by_utf8_name( item, 0, (uint8_t *) "None", 4, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_binary_data_size_by_utf8_name( item, 0, (uint8_t *) "PA", 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_binary_data_size_by_utf16_name( item, 0, u16_pa, 2, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_binary_data_size_by_utf16_name( item, 0, u16_missing, 4, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_binary_data_size_by_utf16_name( item, 0, u16_pa, 2, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_entry_value_binary_data( item, 0, 0x800a, bin_buf, 16, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_binary_data( item, 0, 0x9999, bin_buf, 16, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_binary_data( item, 0, 0x800a, bin_buf, 2, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_binary_data_by_utf8_name( item, 0, (uint8_t *) "PA", 2, bin_buf, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_binary_data_by_utf8_name( item, 0, (uint8_t *) "None", 4, bin_buf, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_binary_data_by_utf8_name( item, 0, (uint8_t *) "PA", 2, bin_buf, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_get_entry_value_binary_data_by_utf16_name( item, 0, u16_pa, 2, bin_buf, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_binary_data_by_utf16_name( item, 0, u16_missing, 4, bin_buf, 16, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_binary_data_by_utf16_name( item, 0, u16_pa, 2, bin_buf, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test GUID and multi_value
	 */
	result = libpff_item_get_entry_value_guid( item, 0, 0x800b, guid_buf, 16, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_value_guid( item, 0, 0x9999, guid_buf, 16, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_value_guid( item, 0, 0x800b, guid_buf, 4, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_item_get_entry_multi_value( item, 0, 0x800c, &multi_value, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "multi_value", multi_value );
	result = libpff_multi_value_free( &multi_value, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_get_entry_multi_value( item, 0, 0x9999, &multi_value, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_item_get_entry_multi_value( item, 0, 0x8001, &multi_value, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Exercise set_index = -1 (get_record_entry == -1) and invalid flags across all legacy item getters
	 */
	libpff_item_get_entry_value( item, -1, 0x8003, &value_type, &val_data, &val_size, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_by_utf8_name( item, -1, (uint8_t *) "P3", 2, &value_type, &val_data, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_by_utf16_name( item, -1, u16_p3, 2, &value_type, &val_data, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_boolean( item, -1, 0x8001, &val_bool, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_boolean_by_utf8_name( item, -1, (uint8_t *) "P1", 2, &val_bool, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_boolean_by_utf16_name( item, -1, u16_p1, 2, &val_bool, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_16bit( item, -1, 0x8002, &val_16bit, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_16bit_by_utf8_name( item, -1, (uint8_t *) "P2", 2, &val_16bit, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_16bit_by_utf16_name( item, -1, u16_p2, 2, &val_16bit, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_32bit( item, -1, 0x8003, &val_32bit, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_32bit_by_utf8_name( item, -1, (uint8_t *) "P3", 2, &val_32bit, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_32bit_by_utf16_name( item, -1, u16_p3, 2, &val_32bit, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_64bit( item, -1, 0x8004, &val_64bit, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_64bit_by_utf8_name( item, -1, (uint8_t *) "P4", 2, &val_64bit, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_64bit_by_utf16_name( item, -1, u16_p4, 2, &val_64bit, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_filetime( item, -1, 0x8005, &val_64bit, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_filetime_by_utf8_name( item, -1, (uint8_t *) "P5", 2, &val_64bit, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_filetime_by_utf16_name( item, -1, u16_p5, 2, &val_64bit, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_size( item, -1, 0x8003, &val_size, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_size( item, 0, 0x8003, &val_size, 0xff, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_size( item, 0, 0x8001, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_size_by_utf8_name( item, -1, (uint8_t *) "P3", 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_size_by_utf8_name( item, 0, (uint8_t *) "P1", 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_size_by_utf16_name( item, -1, u16_p4, 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_size_by_utf16_name( item, 0, u16_p1, 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_floating_point( item, -1, 0x8007, &val_double, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_floating_point( item, 0, 0x8007, &val_double, 0xff, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_floating_point( item, 0, 0x8001, &val_double, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_floating_point_by_utf8_name( item, -1, (uint8_t *) "P6", 2, &val_double, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_floating_point_by_utf8_name( item, 0, (uint8_t *) "P1", 2, &val_double, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_floating_point_by_utf16_name( item, -1, u16_p7, 2, &val_double, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_floating_point_by_utf16_name( item, 0, u16_p1, 2, &val_double, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_size( item, -1, 0x8008, &val_size, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_size( item, 0, 0x8008, &val_size, 0xff, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_size( item, 0, 0x8001, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_size_by_utf8_name( item, -1, (uint8_t *) "P8", 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_size_by_utf8_name( item, 0, (uint8_t *) "P1", 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_size_by_utf16_name( item, -1, u16_p9, 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_size_by_utf16_name( item, 0, u16_p1, 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string( item, -1, 0x8008, utf8_buf, 32, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string( item, 0, 0x8008, utf8_buf, 32, 0xff, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string( item, 0, 0x8001, utf8_buf, 32, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_by_utf8_name( item, -1, (uint8_t *) "P8", 2, utf8_buf, 32, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_by_utf8_name( item, 0, (uint8_t *) "P1", 2, utf8_buf, 32, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_by_utf16_name( item, -1, u16_p9, 2, utf8_buf, 32, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf8_string_by_utf16_name( item, 0, u16_p1, 2, utf8_buf, 32, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_size( item, -1, 0x8008, &val_size, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_size( item, 0, 0x8008, &val_size, 0xff, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_size( item, 0, 0x8001, &val_size, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_size_by_utf8_name( item, -1, (uint8_t *) "P8", 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_size_by_utf8_name( item, 0, (uint8_t *) "P1", 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_size_by_utf16_name( item, -1, u16_p9, 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_size_by_utf16_name( item, 0, u16_p1, 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string( item, -1, 0x8008, utf16_buf, 32, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string( item, 0, 0x8008, utf16_buf, 32, 0xff, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string( item, 0, 0x8001, utf16_buf, 32, LIBPFF_ENTRY_VALUE_FLAG_IGNORE_NAME_TO_ID_MAP, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_by_utf8_name( item, -1, (uint8_t *) "P8", 2, utf16_buf, 32, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_by_utf8_name( item, 0, (uint8_t *) "P1", 2, utf16_buf, 32, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_by_utf16_name( item, -1, u16_p9, 2, utf16_buf, 32, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_utf16_string_by_utf16_name( item, 0, u16_p1, 2, utf16_buf, 32, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_binary_data_size( item, -1, 0x800a, &val_size, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_binary_data_size_by_utf8_name( item, -1, (uint8_t *) "PA", 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_binary_data_size_by_utf16_name( item, -1, u16_pa, 2, &val_size, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_binary_data( item, -1, 0x800a, bin_buf, 16, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_binary_data_by_utf8_name( item, -1, (uint8_t *) "PA", 2, bin_buf, 16, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_binary_data_by_utf16_name( item, -1, u16_pa, 2, bin_buf, 16, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_value_guid( item, -1, 0x800b, guid_buf, 16, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_multi_value( item, -1, 0x800c, &multi_value, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_entry_multi_value( item, 0, 0x800c, &multi_value, 0xff, &error );
	libcerror_error_free( &error );
	libpff_item_get_value_type( item, -1, 0x8001, &value_type, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_value_type( item, 0, 0x8001, NULL, 0, &error );
	libcerror_error_free( &error );
	libpff_item_get_number_of_sets( item, NULL, &error );
	libcerror_error_free( &error );

	/* Test all legacy libpff_record_entry_* functions on populated record entries
	 */
	result = libpff_record_entry_initialize( &record_entry, LIBPFF_CODEPAGE_WINDOWS_1252, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Missing value_data error cases
	 */
	PFF_TEST_ASSERT_EQUAL_INT( "re_sz", libpff_record_entry_get_value_size( record_entry, &val_size, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "re_fp", libpff_record_entry_get_value_floating_point( record_entry, &val_double, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "re_cp", libpff_record_entry_copy_value_data( record_entry, bin_buf, 16, &error ), -1 );
	libcerror_error_free( &error );

	/* Populated value tests
	 */
	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8001, LIBPFF_VALUE_TYPE_BOOLEAN, bool_data, 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_dsz", libpff_record_entry_get_value_data_size( record_entry, &val_size, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_cp", libpff_record_entry_copy_value_data( record_entry, bin_buf, 16, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_cp_e", libpff_record_entry_copy_value_data( record_entry, bin_buf, 0, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "re_cp_n", libpff_record_entry_copy_value_data( record_entry, NULL, 16, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "re_bool", libpff_record_entry_get_value_boolean( record_entry, &val_bool, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_sz_e", libpff_record_entry_get_value_size( record_entry, &val_size, &error ), -1 );
	libcerror_error_free( &error );
	PFF_TEST_ASSERT_EQUAL_INT( "re_fp_e", libpff_record_entry_get_value_floating_point( record_entry, &val_double, &error ), -1 );
	libcerror_error_free( &error );

	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8002, LIBPFF_VALUE_TYPE_INTEGER_16BIT_SIGNED, int16_data, 2 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_16", libpff_record_entry_get_value_16bit( record_entry, &val_16bit, &error ), 1 );

	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8003, LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED, int32_data, 4 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_32", libpff_record_entry_get_value_32bit( record_entry, &val_32bit, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_sz4", libpff_record_entry_get_value_size( record_entry, &val_size, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_sz_n", libpff_record_entry_get_value_size( record_entry, NULL, &error ), -1 );
	libcerror_error_free( &error );

	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8004, LIBPFF_VALUE_TYPE_INTEGER_64BIT_SIGNED, int64_data, 8 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_64", libpff_record_entry_get_value_64bit( record_entry, &val_64bit, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_sz8", libpff_record_entry_get_value_size( record_entry, &val_size, &error ), 1 );

	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8005, LIBPFF_VALUE_TYPE_FILETIME, int64_data, 8 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_ft", libpff_record_entry_get_value_filetime( record_entry, &val_64bit, &error ), 1 );

	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8006, LIBPFF_VALUE_TYPE_FLOAT_32BIT, float32_data, 4 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_f32", libpff_record_entry_get_value_floating_point( record_entry, &val_double, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_fp_n", libpff_record_entry_get_value_floating_point( record_entry, NULL, &error ), -1 );
	libcerror_error_free( &error );

	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8007, LIBPFF_VALUE_TYPE_DOUBLE_64BIT, float64_data, 8 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_f64", libpff_record_entry_get_value_floating_point( record_entry, &val_double, &error ), 1 );

	pff_test_legacy_set_record_entry( (libpff_internal_record_entry_t *) record_entry, 0x8008, LIBPFF_VALUE_TYPE_STRING_ASCII, str_ascii, 6 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_u8sz", libpff_record_entry_get_value_utf8_string_size( record_entry, &val_size, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_u8", libpff_record_entry_get_value_utf8_string( record_entry, utf8_buf, 32, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_u16sz", libpff_record_entry_get_value_utf16_string_size( record_entry, &val_size, &error ), 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "re_u16", libpff_record_entry_get_value_utf16_string( record_entry, utf16_buf, 32, &error ), 1 );

	result = libpff_internal_record_entry_free( (libpff_internal_record_entry_t **) &record_entry, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Clean up
	 */
	result = libpff_item_free( &item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_io_handle_free( &io_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_free( &tree_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_list_free( &map_list, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_name_to_id_map_entry_free, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( multi_value != NULL )
	{
		libpff_multi_value_free( &multi_value, NULL );
	}
	if( record_entry != NULL )
	{
		libpff_internal_record_entry_free( (libpff_internal_record_entry_t **) &record_entry, NULL );
	}
	if( record_set != NULL )
	{
		libpff_internal_record_set_free( (libpff_internal_record_set_t **) &record_set, NULL );
	}
	if( cloned_item != NULL )
	{
		libpff_item_free( &cloned_item, NULL );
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
	if( item_desc != NULL )
	{
		libpff_item_descriptor_free( &item_desc, NULL );
	}
	if( map_list != NULL )
	{
		libcdata_list_free( &map_list, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_name_to_id_map_entry_free, NULL );
	}
	return( 0 );
}

/* Tests libpff_file_get_orphan_item and libpff_file_get_recovered_item
 * Returns 1 if successful or 0 if not
 */
int pff_test_legacy_file_orphan_and_recovered(
     void )
{
	libcdata_tree_node_t *tree_node        = NULL;
	libcerror_error_t *error               = NULL;
	libpff_file_t *file                    = NULL;
	libpff_internal_file_t *internal_file  = NULL;
	libpff_item_descriptor_t *item_desc    = NULL;
	libpff_item_t *out_item                = NULL;
	int result                             = 0;

	result = libpff_file_initialize( &file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_item_descriptor_initialize( &item_desc, 0x200024, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &tree_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_set_value( tree_node, (intptr_t *) item_desc, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	item_desc = NULL;

	internal_file = (libpff_internal_file_t *) file;

	if( internal_file->orphan_item_list == NULL )
	{
		result = libcdata_list_initialize( &( internal_file->orphan_item_list ), &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	if( internal_file->recovered_item_list == NULL )
	{
		result = libcdata_list_initialize( &( internal_file->recovered_item_list ), &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	result = libcdata_list_append_value( internal_file->orphan_item_list, (intptr_t *) tree_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_list_append_value( internal_file->recovered_item_list, (intptr_t *) tree_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test missing file_io_handle error cases first
	 */
	result = libpff_file_get_orphan_item( file, 0, &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_file_get_recovered_item( file, 0, &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	internal_file->file_io_handle = (libbfio_handle_t *) 0x12345678UL;

	result = libpff_file_get_orphan_item( file, 0, &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "out_item", out_item );
	result = libpff_file_get_orphan_item( file, 0, &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_free( &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_file_get_orphan_item( file, 0, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_file_get_orphan_item( file, 99, &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_file_get_recovered_item( file, 0, &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "out_item", out_item );
	result = libpff_file_get_recovered_item( file, 0, &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_item_free( &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_file_get_recovered_item( file, 0, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_file_get_recovered_item( file, 99, &out_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	internal_file->file_io_handle = NULL;

	/* Free orphan and recovered lists without freeing shared tree_node before freeing file
	 */
	result = libcdata_list_free( &( internal_file->orphan_item_list ), NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_list_free( &( internal_file->recovered_item_list ), NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_file_free( &file, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_free( &tree_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( out_item != NULL )
	{
		libpff_item_free( &out_item, NULL );
	}
	if( file != NULL )
	{
		internal_file = (libpff_internal_file_t *) file;
		internal_file->file_io_handle = NULL;
		if( internal_file->orphan_item_list != NULL )
		{
			libcdata_list_free( &( internal_file->orphan_item_list ), NULL, NULL );
		}
		if( internal_file->recovered_item_list != NULL )
		{
			libcdata_list_free( &( internal_file->recovered_item_list ), NULL, NULL );
		}
		libpff_file_free( &file, NULL );
	}
	if( tree_node != NULL )
	{
		libcdata_tree_node_free( &tree_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( item_desc != NULL )
	{
		libpff_item_descriptor_free( &item_desc, NULL );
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
	 "libpff_file_get_orphan_item",
	 pff_test_legacy_file_get_orphan_item );

	PFF_TEST_RUN(
	 "libpff_file_get_recovered_item",
	 pff_test_legacy_file_get_recovered_item );

	PFF_TEST_RUN(
	 "libpff_item_clone",
	 pff_test_legacy_item_clone );

	PFF_TEST_RUN(
	 "libpff_item_get_number_of_sets",
	 pff_test_legacy_item_get_number_of_sets );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_type",
	 pff_test_legacy_item_get_entry_type );

	PFF_TEST_RUN(
	 "libpff_item_get_value_type",
	 pff_test_legacy_item_get_value_type );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value",
	 pff_test_legacy_item_get_entry_value );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_boolean",
	 pff_test_legacy_item_get_entry_value_boolean );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_16bit",
	 pff_test_legacy_item_get_entry_value_16bit );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_32bit",
	 pff_test_legacy_item_get_entry_value_32bit );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_64bit",
	 pff_test_legacy_item_get_entry_value_64bit );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_filetime",
	 pff_test_legacy_item_get_entry_value_filetime );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_size",
	 pff_test_legacy_item_get_entry_value_size );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_floating_point",
	 pff_test_legacy_item_get_entry_value_floating_point );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_utf8_string_size",
	 pff_test_legacy_item_get_entry_value_utf8_string_size );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_utf16_string_size",
	 pff_test_legacy_item_get_entry_value_utf16_string_size );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_utf16_string",
	 pff_test_legacy_item_get_entry_value_utf16_string );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_binary_data_size",
	 pff_test_legacy_item_get_entry_value_binary_data_size );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_binary_data",
	 pff_test_legacy_item_get_entry_value_binary_data );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_value_guid",
	 pff_test_legacy_item_get_entry_value_guid );

	PFF_TEST_RUN(
	 "libpff_item_get_entry_multi_value",
	 pff_test_legacy_item_get_entry_multi_value );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_data_size",
	 pff_test_legacy_record_entry_get_value_data_size );

	PFF_TEST_RUN(
	 "libpff_record_entry_copy_value_data",
	 pff_test_legacy_record_entry_copy_value_data );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_boolean",
	 pff_test_legacy_record_entry_get_value_boolean );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_16bit",
	 pff_test_legacy_record_entry_get_value_16bit );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_32bit",
	 pff_test_legacy_record_entry_get_value_32bit );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_64bit",
	 pff_test_legacy_record_entry_get_value_64bit );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_filetime",
	 pff_test_legacy_record_entry_get_value_filetime );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_size",
	 pff_test_legacy_record_entry_get_value_size );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_floating_point",
	 pff_test_legacy_record_entry_get_value_floating_point );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_utf8_string_size",
	 pff_test_legacy_record_entry_get_value_utf8_string_size );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_utf8_string",
	 pff_test_legacy_record_entry_get_value_utf8_string );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_utf16_string_size",
	 pff_test_legacy_record_entry_get_value_utf16_string_size );

	PFF_TEST_RUN(
	 "libpff_record_entry_get_value_utf16_string",
	 pff_test_legacy_record_entry_get_value_utf16_string );

	PFF_TEST_RUN(
	 "libpff_legacy_with_synthetic_item",
	 pff_test_legacy_with_synthetic_item );

	PFF_TEST_RUN(
	 "libpff_legacy_file_orphan_and_recovered",
	 pff_test_legacy_file_orphan_and_recovered );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

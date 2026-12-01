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

#include "../libpff/libpff_legacy.h"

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
	libcerror_error_t *error            = NULL;
	libpff_name_to_id_map_entry_t *name_to_id_map_entry = NULL;
	uint32_t entry_type                 = 0;
	uint32_t value_type                 = 0;
	int result                          = 0;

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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
	          7,
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &utf8_entry_name[ 0 ],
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
	          &binary_data[ 0 ],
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
	          &utf8_entry_name[ 0 ],
	          10,
	          &binary_data[ 0 ],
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
	          &binary_data[ 0 ],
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
	          &guid[ 0 ],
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
	          &value_data[ 0 ],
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
	          &utf8_string[ 0 ],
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
	          &utf16_string[ 0 ],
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

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */
}

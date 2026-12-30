/*
 * Library folder type test program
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
#include "../libpff/libpff_folder.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_item.h"
#include "../libpff/libpff_item_descriptor.h"
#include "../libpff/libpff_item_tree.h"
#include "../libpff/libpff_item_values.h"
#include "../libpff/libpff_mapi.h"
#include "../libpff/libpff_record_entry.h"
#include "../libpff/libpff_record_set.h"
#include "../libpff/libpff_table.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Helper to initialize a synthetic item for folder tests
 * Returns 1 if successful or 0 if not
 */
int pff_test_folder_create_item(
     uint8_t item_type,
     libpff_io_handle_t **io_handle,
     libcdata_tree_node_t **item_tree_node,
     libpff_item_t **item )
{
	libcerror_error_t *error                  = NULL;
	libpff_item_descriptor_t *item_descriptor = NULL;
	int result                                = 0;

	result = libpff_io_handle_initialize(
	          io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_initialize(
	          item_tree_node,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_set_value(
	          *item_tree_node,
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
	          item,
	          *io_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          *item_tree_node,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (libpff_internal_item_t *) *item )->type = item_type;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( *item != NULL )
	{
		libpff_item_free(
		 item,
		 NULL );
	}
	if( *item_tree_node != NULL )
	{
		libcdata_tree_node_free(
		 item_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
		 NULL );
	}
	if( item_descriptor != NULL )
	{
		libpff_item_descriptor_free(
		 &item_descriptor,
		 NULL );
	}
	if( *io_handle != NULL )
	{
		libpff_io_handle_free(
		 io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libpff_folder_get_type function
 * Returns 1 if successful or 0 if not
 */
int pff_test_folder_get_type(
     void )
{
	libcdata_tree_node_t *item_tree_node = NULL;
	libcerror_error_t *error             = NULL;
	libpff_io_handle_t *io_handle        = NULL;
	libpff_item_t *folder                = NULL;
	uint8_t type                         = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = pff_test_folder_create_item(
	          LIBPFF_ITEM_TYPE_FOLDER,
	          &io_handle,
	          &item_tree_node,
	          &folder );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libpff_folder_get_type(
	          NULL,
	          &type,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_type(
	          folder,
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

	/* Non-folder item type
	 */
	( (libpff_internal_item_t *) folder )->type = LIBPFF_ITEM_TYPE_EMAIL;

	result = libpff_folder_get_type(
	          folder,
	          &type,
	          &error );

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
	libpff_item_free(
	 &folder,
	 NULL );
	libcdata_tree_node_free(
	 &item_tree_node,
	 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
	 NULL );
	libpff_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( folder != NULL )
	{
		libpff_item_free(
		 &folder,
		 NULL );
	}
	if( item_tree_node != NULL )
	{
		libcdata_tree_node_free(
		 &item_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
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

/* Tests the libpff_folder_get_utf8_name and utf16_name functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_folder_get_name(
     void )
{
	uint16_t utf16_string[ 32 ];
	uint8_t utf8_string[ 32 ];

	libcdata_tree_node_t *item_tree_node = NULL;
	libcerror_error_t *error             = NULL;
	libpff_io_handle_t *io_handle        = NULL;
	libpff_item_t *folder                = NULL;
	size_t string_size                   = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = pff_test_folder_create_item(
	          LIBPFF_ITEM_TYPE_EMAIL,
	          &io_handle,
	          &item_tree_node,
	          &folder );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libpff_folder_get_utf8_name_size(
	          NULL,
	          &string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_utf8_name_size(
	          folder,
	          &string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_utf8_name(
	          NULL,
	          utf8_string,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_utf8_name(
	          folder,
	          utf8_string,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_utf16_name_size(
	          NULL,
	          &string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_utf16_name_size(
	          folder,
	          &string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_utf16_name(
	          NULL,
	          utf16_string,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_utf16_name(
	          folder,
	          utf16_string,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libpff_item_free(
	 &folder,
	 NULL );
	libcdata_tree_node_free(
	 &item_tree_node,
	 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
	 NULL );
	libpff_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( folder != NULL )
	{
		libpff_item_free(
		 &folder,
		 NULL );
	}
	if( item_tree_node != NULL )
	{
		libcdata_tree_node_free(
		 &item_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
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

/* Tests the libpff_folder_determine_* functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_folder_determine_sub_items(
     void )
{
	libcdata_tree_node_t *item_tree_node = NULL;
	libcerror_error_t *error             = NULL;
	libpff_io_handle_t *io_handle        = NULL;
	libpff_item_t *folder                = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = pff_test_folder_create_item(
	          LIBPFF_ITEM_TYPE_FOLDER,
	          &io_handle,
	          &item_tree_node,
	          &folder );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libpff_folder_determine_sub_folders(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_determine_sub_messages(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_determine_sub_associated_contents(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_determine_unknowns(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	libpff_item_free(
	 &folder,
	 NULL );
	libcdata_tree_node_free(
	 &item_tree_node,
	 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
	 NULL );
	libpff_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( folder != NULL )
	{
		libpff_item_free(
		 &folder,
		 NULL );
	}
	if( item_tree_node != NULL )
	{
		libcdata_tree_node_free(
		 &item_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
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

/* Tests the libpff_folder_get_sub_* and get_unknowns functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_folder_get_sub_items(
     void )
{
	uint16_t utf16_name[ 5 ]             = { 'T', 'e', 's', 't', 0 };
	uint8_t utf8_name[ 5 ]               = { 'T', 'e', 's', 't', 0 };

	libcdata_tree_node_t *item_tree_node = NULL;
	libcerror_error_t *error             = NULL;
	libpff_io_handle_t *io_handle        = NULL;
	libpff_item_t *folder                = NULL;
	libpff_item_t *sub_item              = NULL;
	int count                            = 0;
	int result                           = 0;

	/* Initialize test with non-folder type to verify type rejection
	 */
	result = pff_test_folder_create_item(
	          LIBPFF_ITEM_TYPE_EMAIL,
	          &io_handle,
	          &item_tree_node,
	          &folder );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Sub folders error cases
	 */
	result = libpff_folder_get_number_of_sub_folders(
	          NULL,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_number_of_sub_folders(
	          folder,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_number_of_sub_folders(
	          folder,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder(
	          NULL,
	          0,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder(
	          folder,
	          0,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder(
	          folder,
	          0,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder_by_utf8_name(
	          NULL,
	          utf8_name,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder_by_utf8_name(
	          folder,
	          NULL,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder_by_utf8_name(
	          folder,
	          utf8_name,
	          4,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder_by_utf8_name(
	          folder,
	          utf8_name,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder_by_utf16_name(
	          NULL,
	          utf16_name,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder_by_utf16_name(
	          folder,
	          NULL,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder_by_utf16_name(
	          folder,
	          utf16_name,
	          4,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folder_by_utf16_name(
	          folder,
	          utf16_name,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folders(
	          NULL,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folders(
	          folder,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folders(
	          folder,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Sub messages error cases
	 */
	result = libpff_folder_get_number_of_sub_messages(
	          NULL,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_number_of_sub_messages(
	          folder,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_number_of_sub_messages(
	          folder,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message(
	          NULL,
	          0,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message(
	          folder,
	          0,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message(
	          folder,
	          0,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message_by_utf8_name(
	          NULL,
	          utf8_name,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message_by_utf8_name(
	          folder,
	          NULL,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message_by_utf8_name(
	          folder,
	          utf8_name,
	          4,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message_by_utf8_name(
	          folder,
	          utf8_name,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message_by_utf16_name(
	          NULL,
	          utf16_name,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message_by_utf16_name(
	          folder,
	          NULL,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message_by_utf16_name(
	          folder,
	          utf16_name,
	          4,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_message_by_utf16_name(
	          folder,
	          utf16_name,
	          4,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_messages(
	          NULL,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_messages(
	          folder,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_messages(
	          folder,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Sub associated contents and unknowns error cases
	 */
	result = libpff_folder_get_number_of_sub_associated_contents(
	          NULL,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_number_of_sub_associated_contents(
	          folder,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_number_of_sub_associated_contents(
	          folder,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_associated_content(
	          NULL,
	          0,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_associated_content(
	          folder,
	          0,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_associated_content(
	          folder,
	          0,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_associated_contents(
	          NULL,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_associated_contents(
	          folder,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_associated_contents(
	          folder,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_unknowns(
	          NULL,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_unknowns(
	          folder,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_unknowns(
	          folder,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test folder type with missing descriptors index error paths
	 */
	( (libpff_internal_item_t *) folder )->type = LIBPFF_ITEM_TYPE_FOLDER;

	result = libpff_folder_get_number_of_sub_folders(
	          folder,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_folders(
	          folder,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_number_of_sub_messages(
	          folder,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_messages(
	          folder,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_number_of_sub_associated_contents(
	          folder,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_sub_associated_contents(
	          folder,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_folder_get_unknowns(
	          folder,
	          &sub_item,
	          &error );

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
	libpff_item_free(
	 &folder,
	 NULL );
	libcdata_tree_node_free(
	 &item_tree_node,
	 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
	 NULL );
	libpff_io_handle_free(
	 &io_handle,
	 NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_item != NULL )
	{
		libpff_item_free(
		 &sub_item,
		 NULL );
	}
	if( folder != NULL )
	{
		libpff_item_free(
		 &folder,
		 NULL );
	}
	if( item_tree_node != NULL )
	{
		libcdata_tree_node_free(
		 &item_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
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

/* Tests folder types, sub-folders, sub-messages, sub-associated-contents, unknowns,
 * and by_utf8_name / by_utf16_name lookups with synthetic folder tree
 * Returns 1 if successful or 0 if not
 */
int pff_test_folder_with_synthetic_tree(
     void )
{
	const char *container_classes[ 8 ] = {
		"IPF.Note",
		"IPF.Contact",
		"IPF.Appointment",
		"IPF.Journal",
		"IPF.StickyNote",
		"IPF.Task",
		"IPF.Imap",
		"IPF.Unknown"
	};
	uint8_t sub_id_data[ 4 ]       = { 0x42, 0x00, 0x20, 0x00 };
	uint8_t folder_name[ 6 ]       = { 'I', 'n', 'b', 'o', 'x', 0 };
	uint8_t msg_subj[ 6 ]          = { 'H', 'e', 'l', 'l', 'o', 0 };
	uint16_t u16_inbox[ 6 ]        = { 'I', 'n', 'b', 'o', 'x', 0 };
	uint16_t u16_none[ 5 ]         = { 'N', 'o', 'n', 'e', 0 };
	uint8_t utf8_buf[ 32 ];
	uint16_t utf16_buf[ 32 ];

	libcdata_tree_node_t *assoc_node     = NULL;
	libcdata_tree_node_t *folder_node    = NULL;
	libcdata_tree_node_t *sub_f_child    = NULL;
	libcdata_tree_node_t *sub_f_node     = NULL;
	libcdata_tree_node_t *sub_m_child    = NULL;
	libcdata_tree_node_t *sub_m_node     = NULL;
	libcdata_tree_node_t *unk_node       = NULL;
	libcerror_error_t *error             = NULL;
	libpff_internal_item_t *ifolder      = NULL;
	libpff_internal_record_entry_t *ire  = NULL;
	libpff_io_handle_t *io_handle        = NULL;
	libpff_item_descriptor_t *desc       = NULL;
	libpff_item_tree_t *item_tree        = NULL;
	libpff_item_t *folder                = NULL;
	libpff_item_t *sub_item              = NULL;
	libpff_record_entry_t *record_entry  = NULL;
	libpff_record_set_t *record_set      = NULL;
	size_t str_len                       = 0;
	uint8_t ftype                        = 0;
	int count                            = 0;
	int entry_index                      = 0;
	int idx                              = 0;
	int result                           = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int test_number                      = 0;
#endif

	if( pff_test_folder_create_item( LIBPFF_ITEM_TYPE_FOLDER, &io_handle, &folder_node, &folder ) != 1 )
	{
		return( 0 );
	}
	ifolder                 = (libpff_internal_item_t *) folder;
	ifolder->ascii_codepage = LIBPFF_CODEPAGE_WINDOWS_1252;
	ifolder->item_descriptor->descriptor_identifier = 0x200022;

	result = libpff_item_tree_initialize( &item_tree, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_descriptor_initialize( &desc, 0, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &( item_tree->root_node ), &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( item_tree->root_node, (intptr_t *) desc, &error );
	desc = NULL;
	ifolder->item_tree = item_tree;

	if( ifolder->item_values == NULL )
	{
		result = libpff_item_values_initialize( &( ifolder->item_values ), 0x200022, 0, 0, 0, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	result = libpff_table_initialize( &( ifolder->item_values->table ), 0x200022, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_record_set_initialize( &record_set, 4, LIBPFF_CODEPAGE_WINDOWS_1252, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Entry 0: DISPLAY_NAME ("Inbox")
	 */
	libpff_record_set_get_entry_by_index( record_set, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_DISPLAY_NAME;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	ire->value_data            = (uint8_t *) memory_allocate( 6 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, folder_name, 6 ) );
	ire->value_data_size       = 6;
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 1: MESSAGE_SUBJECT ("Hello")
	 */
	libpff_record_set_get_entry_by_index( record_set, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	ire->value_data            = (uint8_t *) memory_allocate( 6 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, msg_subj, 6 ) );
	ire->value_data_size       = 6;
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 2: CONTAINER_CLASS
	 */
	libpff_record_set_get_entry_by_index( record_set, 2, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_CONTAINER_CLASS;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 3: SUB_ITEM_IDENTIFIER (0x200042)
	 */
	libpff_record_set_get_entry_by_index( record_set, 3, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_SUB_ITEM_IDENTIFIER;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED;
	ire->value_data            = (uint8_t *) memory_allocate( 4 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, sub_id_data, 4 ) );
	ire->value_data_size       = 4;
	libpff_record_entry_free( &record_entry, &error );

	result = libcdata_array_append_entry( ifolder->item_values->table->record_sets_array, &entry_index, (intptr_t *) record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	record_set = NULL;

	/* Test libpff_folder_get_type across all container classes
	 */
	for( idx = 0;
	     idx < 8;
	     idx++ )
	{
		str_len = narrow_string_length( container_classes[ idx ] ) + 1;
		libpff_table_get_record_entry_by_index( ifolder->item_values->table, 0, 2, &record_entry, &error );
		ire = (libpff_internal_record_entry_t *) record_entry;
		if( ire->value_data != NULL )
		{
			memory_free( ire->value_data );
		}
		ire->value_data = (uint8_t *) memory_allocate( str_len );
		PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
		PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, container_classes[ idx ], str_len ) );
		ire->value_data_size = str_len;
		libpff_record_entry_free( &record_entry, &error );

		result = libpff_folder_get_type( folder, &ftype, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	/* Test folder display name getters
	 */
	result = libpff_folder_get_utf8_name_size( folder, &str_len, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_utf8_name( folder, utf8_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_utf16_name_size( folder, &str_len, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_utf16_name( folder, utf16_buf, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Build synthetic sub-folder, sub-message, sub-associated-contents, and unknowns tree nodes
	 */
	result = libpff_item_descriptor_initialize( &desc, 0x20002d, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &sub_f_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( sub_f_node, (intptr_t *) desc, &error );
	desc = NULL;
	result = libpff_item_descriptor_initialize( &desc, 0x200042, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &sub_f_child, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( sub_f_child, (intptr_t *) desc, &error );
	desc = NULL;
	libcdata_tree_node_append_node( folder_node, sub_f_child, &error );
	sub_f_child = NULL;

	result = libpff_item_descriptor_initialize( &desc, 0x200042, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &sub_f_child, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( sub_f_child, (intptr_t *) desc, &error );
	desc = NULL;
	libcdata_tree_node_append_node( sub_f_node, sub_f_child, &error );
	sub_f_child = NULL;

	result = libpff_item_descriptor_initialize( &desc, 0x20002e, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &sub_m_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( sub_m_node, (intptr_t *) desc, &error );
	desc = NULL;
	result = libpff_item_descriptor_initialize( &desc, 0x200044, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &sub_m_child, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( sub_m_child, (intptr_t *) desc, &error );
	desc = NULL;
	libcdata_tree_node_append_node( sub_m_node, sub_m_child, &error );
	sub_m_child = NULL;

	result = libpff_item_descriptor_initialize( &desc, 0x20002f, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &assoc_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( assoc_node, (intptr_t *) desc, &error );
	desc = NULL;
	result = libpff_item_descriptor_initialize( &desc, 0x200048, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &sub_f_child, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( sub_f_child, (intptr_t *) desc, &error );
	desc = NULL;
	libcdata_tree_node_append_node( assoc_node, sub_f_child, &error );
	sub_f_child = NULL;

	result = libpff_item_descriptor_initialize( &desc, 0x200030, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &unk_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( unk_node, (intptr_t *) desc, &error );
	desc = NULL;

	libcdata_tree_node_append_node( item_tree->root_node, sub_f_node, &error );
	libcdata_tree_node_append_node( item_tree->root_node, sub_m_node, &error );
	libcdata_tree_node_append_node( item_tree->root_node, assoc_node, &error );

	ifolder->sub_item_tree_node[ 0 ] = sub_f_node;
	ifolder->sub_item_tree_node[ 1 ] = sub_m_node;
	ifolder->sub_item_tree_node[ 2 ] = assoc_node;
	ifolder->sub_item_tree_node[ 3 ] = unk_node;
	ifolder->sub_item_values[ 0 ]    = ifolder->item_values;
	ifolder->sub_item_values[ 1 ]    = ifolder->item_values;
	ifolder->sub_item_values[ 2 ]    = ifolder->item_values;
	ifolder->sub_item_values[ 3 ]    = ifolder->item_values;

	/* Exercise sub_folders, sub_messages, sub_associated_contents, and unknowns getters
	 */
	result = libpff_folder_get_number_of_sub_folders( folder, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "count", count, 1 );

	result = libpff_folder_get_sub_folder( folder, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_sub_folder( folder, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );
	result = libpff_folder_get_sub_folder( folder, 99, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_folder_get_sub_folder_by_utf8_name( folder, folder_name, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_item_free( &sub_item, &error );
	result = libpff_folder_get_sub_folder_by_utf8_name( folder, (uint8_t *) "None", 4, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_folder_get_sub_folder_by_utf8_name( folder, NULL, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_folder_by_utf8_name( folder, folder_name, (size_t) SSIZE_MAX + 1, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_folder_get_sub_folder_by_utf16_name( folder, u16_inbox, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_item_free( &sub_item, &error );
	result = libpff_folder_get_sub_folder_by_utf16_name( folder, u16_none, 4, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_folder_get_sub_folder_by_utf16_name( folder, NULL, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_folder_by_utf16_name( folder, u16_inbox, (size_t) SSIZE_MAX + 1, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_folder_get_sub_folders( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_sub_folders( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );

	result = libpff_folder_get_number_of_sub_messages( folder, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "count", count, 1 );

	result = libpff_folder_get_sub_message( folder, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_sub_message( folder, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );
	result = libpff_folder_get_sub_message( folder, 99, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_folder_get_sub_message_by_utf8_name( folder, folder_name, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_item_free( &sub_item, &error );
	result = libpff_folder_get_sub_message_by_utf8_name( folder, (uint8_t *) "None", 4, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_folder_get_sub_message_by_utf8_name( folder, NULL, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf8_name( folder, folder_name, (size_t) SSIZE_MAX + 1, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_folder_get_sub_message_by_utf16_name( folder, u16_inbox, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_item_free( &sub_item, &error );
	result = libpff_folder_get_sub_message_by_utf16_name( folder, u16_none, 4, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_folder_get_sub_message_by_utf16_name( folder, NULL, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf16_name( folder, u16_inbox, (size_t) SSIZE_MAX + 1, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_folder_get_sub_messages( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_sub_messages( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );

	result = libpff_folder_get_number_of_sub_associated_contents( folder, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "count", count, 1 );

	result = libpff_folder_get_sub_associated_content( folder, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_sub_associated_content( folder, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );
	result = libpff_folder_get_sub_associated_content( folder, 99, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_folder_get_sub_associated_contents( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_sub_associated_contents( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );

	result = libpff_folder_get_unknowns( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_folder_get_unknowns( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );

#if defined( HAVE_PFF_TEST_MEMORY )
	/* OOM paths on folder sub-item getters
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_folder( folder, 0, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_folder_by_utf8_name( folder, folder_name, 5, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_folder_by_utf16_name( folder, u16_inbox, 5, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_folders( folder, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_message( folder, 0, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_message_by_utf8_name( folder, folder_name, 5, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_message_by_utf16_name( folder, u16_inbox, 5, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_messages( folder, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_associated_content( folder, 0, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_sub_associated_contents( folder, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_folder_get_unknowns( folder, &sub_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &sub_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &sub_item, NULL );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	/* Detach shared pointers before freeing
	 */
	for( idx = 0;
	     idx < 4;
	     idx++ )
	{
		ifolder->sub_item_tree_node[ idx ] = NULL;
		ifolder->sub_item_values[ idx ]    = NULL;
	}
	ifolder->item_tree = NULL;
	libpff_item_free( &folder, NULL );
	libpff_item_tree_free( &item_tree, NULL );
	libcdata_tree_node_free( &unk_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	libcdata_tree_node_free( &folder_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	libpff_io_handle_free( &io_handle, NULL );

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
	if( folder != NULL )
	{
		ifolder = (libpff_internal_item_t *) folder;
		for( idx = 0;
		     idx < 4;
		     idx++ )
		{
			ifolder->sub_item_tree_node[ idx ] = NULL;
			ifolder->sub_item_values[ idx ]    = NULL;
		}
		libpff_item_free( &folder, NULL );
	}
	if( sub_f_child != NULL )
	{
		libcdata_tree_node_free( &sub_f_child, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( sub_m_child != NULL )
	{
		libcdata_tree_node_free( &sub_m_child, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( sub_f_node != NULL )
	{
		libcdata_tree_node_free( &sub_f_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( sub_m_node != NULL )
	{
		libcdata_tree_node_free( &sub_m_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( assoc_node != NULL )
	{
		libcdata_tree_node_free( &assoc_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( unk_node != NULL )
	{
		libcdata_tree_node_free( &unk_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( folder_node != NULL )
	{
		libcdata_tree_node_free( &folder_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( desc != NULL )
	{
		libpff_item_descriptor_free( &desc, NULL );
	}
	if( io_handle != NULL )
	{
		libpff_io_handle_free( &io_handle, NULL );
	}
	return( 0 );
}

/* Tests unsupported-type, missing-value, and NULL argument error paths across all libpff_folder_* functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_folder_error_paths(
     void )
{
	uint8_t name_utf8[ 6 ]   = { 'I', 'n', 'b', 'o', 'x', 0 };
	uint16_t name_utf16[ 6 ] = { 'I', 'n', 'b', 'o', 'x', 0 };

	libcdata_tree_node_t *folder_node  = NULL;
	libcerror_error_t *error           = NULL;
	libpff_internal_item_t *ifolder    = NULL;
	libpff_io_handle_t *io_handle      = NULL;
	libpff_item_t *folder              = NULL;
	libpff_item_t *sub_item            = NULL;
	uint8_t ftype                      = 0;
	int count                          = 0;
	int result                         = 0;

	if( pff_test_folder_create_item( LIBPFF_ITEM_TYPE_EMAIL, &io_handle, &folder_node, &folder ) != 1 )
	{
		return( 0 );
	}
	ifolder = (libpff_internal_item_t *) folder;

	/* Test unsupported item type (EMAIL instead of FOLDER) on every folder API
	 */
	result = libpff_folder_get_type( folder, &ftype, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_number_of_sub_folders( folder, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_folder( folder, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_folder_by_utf8_name( folder, name_utf8, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_folder_by_utf16_name( folder, name_utf16, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_folders( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_number_of_sub_messages( folder, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message( folder, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf8_name( folder, name_utf8, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf16_name( folder, name_utf16, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_messages( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_number_of_sub_associated_contents( folder, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_associated_content( folder, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_associated_contents( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_unknowns( folder, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test NULL folder & NULL output pointers
	 */
	result = libpff_folder_get_sub_folder_by_utf8_name( NULL, name_utf8, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_folder_by_utf16_name( NULL, name_utf16, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf8_name( NULL, name_utf8, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf16_name( NULL, name_utf16, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	ifolder->type = LIBPFF_ITEM_TYPE_FOLDER;
	result = libpff_folder_get_sub_folder_by_utf8_name( folder, name_utf8, 5, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_folder_by_utf16_name( folder, name_utf16, 5, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf8_name( folder, name_utf8, 5, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf16_name( folder, name_utf16, 5, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test already-set *sub_item on by_name lookups
	 */
	sub_item = (libpff_item_t *) 0x12345678UL;
	result = libpff_folder_get_sub_folder_by_utf8_name( folder, name_utf8, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_folder_by_utf16_name( folder, name_utf16, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf8_name( folder, name_utf8, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_get_sub_message_by_utf16_name( folder, name_utf16, 5, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	sub_item = NULL;

	/* Test determine_unknowns error paths (NULL, missing descriptor, missing item_values)
	 */
	result = libpff_folder_determine_unknowns( NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_folder_determine_unknowns( ifolder, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libpff_item_free( &folder, NULL );
	libcdata_tree_node_free( &folder_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	libpff_io_handle_free( &io_handle, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( folder != NULL )
	{
		libpff_item_free( &folder, NULL );
	}
	if( folder_node != NULL )
	{
		libcdata_tree_node_free( &folder_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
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
	PFF_TEST_UNREFERENCED_PARAMETER( argc )
	PFF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

	PFF_TEST_RUN(
	 "libpff_folder_get_type",
	 pff_test_folder_get_type );

	PFF_TEST_RUN(
	 "libpff_folder_get_name",
	 pff_test_folder_get_name );

	PFF_TEST_RUN(
	 "libpff_folder_determine_sub_items",
	 pff_test_folder_determine_sub_items );

	PFF_TEST_RUN(
	 "libpff_folder_get_sub_items",
	 pff_test_folder_get_sub_items );

	PFF_TEST_RUN(
	 "libpff_folder_with_synthetic_tree",
	 pff_test_folder_with_synthetic_tree );

	PFF_TEST_RUN(
	 "libpff_folder_error_paths",
	 pff_test_folder_error_paths );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

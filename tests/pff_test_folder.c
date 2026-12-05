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
#include "../libpff/libpff_folder.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_item.h"
#include "../libpff/libpff_item_descriptor.h"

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

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

/*
 * Library attachment type test program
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

#include "pff_test_libbfio.h"
#include "pff_test_libcdata.h"
#include "pff_test_libcerror.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_attachment.h"
#include "../libpff/libpff_codepage.h"
#include "../libpff/libpff_definitions.h"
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

/* Tests the libpff_attachment_get_type function
 * Returns 1 if successful or 0 if not
 */
int pff_test_attachment_get_type(
     libpff_item_t *attachment )
{
	libcerror_error_t *error = NULL;
	int attachment_type      = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
	result = libpff_attachment_get_type(
	          attachment,
	          &attachment_type,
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
	result = libpff_attachment_get_type(
	          NULL,
	          &attachment_type,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_attachment_get_type(
	          attachment,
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

/* Tests the libpff_attachment_get_data_size function
 * Returns 1 if successful or 0 if not
 */
int pff_test_attachment_get_data_size(
     libpff_item_t *attachment )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
/* TODO implement
	result = libpff_attachment_get_data_size(
	          attachment,
	          &size,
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
	result = libpff_attachment_get_data_size(
	          NULL,
	          &size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_attachment_get_data_size(
	          attachment,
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

/* Tests the libpff_attachment_data_read_buffer, seek_offset, get_data_file_io_handle and get_item functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_attachment_data_and_item(
     libpff_item_t *attachment )
{
	uint8_t buffer[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libpff_item_t *attached_item     = NULL;
	off64_t offset                   = 0;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test data_read_buffer error cases
	 */
	read_count = libpff_attachment_data_read_buffer(
	              NULL,
	              buffer,
	              16,
	              &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libpff_attachment_data_read_buffer(
	              attachment,
	              NULL,
	              16,
	              &error );

	PFF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test data_seek_offset error cases
	 */
	offset = libpff_attachment_data_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libpff_attachment_data_seek_offset(
	          attachment,
	          0,
	          SEEK_SET,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test get_data_file_io_handle error cases
	 */
	result = libpff_attachment_get_data_file_io_handle(
	          NULL,
	          &file_io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_attachment_get_data_file_io_handle(
	          attachment,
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

	/* Test get_item error cases
	 */
	result = libpff_attachment_get_item(
	          NULL,
	          &attached_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libpff_attachment_get_item(
	          attachment,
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

	/* Test non-attachment item type
	 */
	( (libpff_internal_item_t *) attachment )->type = LIBPFF_ITEM_TYPE_FOLDER;

	result = libpff_attachment_get_item(
	          attachment,
	          &attached_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (libpff_internal_item_t *) attachment )->type = LIBPFF_ITEM_TYPE_ATTACHMENT;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests attachment types, data size/read/seek, file_io_handle, and embedded item
 * Returns 1 if successful or 0 if not
 */
int pff_test_attachment_synthetic_full(
     void )
{
	uint8_t method_bytes[ 4 ] = { 0, 0, 0, 0 };
	uint8_t att_data[ 8 ]     = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };
	uint8_t obj_id[ 8 ]       = { 0x44, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t read_buf[ 16 ];

	libbfio_handle_t *att_bfio            = NULL;
	libcdata_tree_node_t *att_node        = NULL;
	libcdata_tree_node_t *emb_node        = NULL;
	libcerror_error_t *error              = NULL;
	libpff_internal_item_t *iatt          = NULL;
	libpff_internal_record_entry_t *ire   = NULL;
	libpff_io_handle_t *io_handle         = NULL;
	libpff_item_descriptor_t *desc        = NULL;
	libpff_item_tree_t *item_tree         = NULL;
	libpff_item_t *attached_item          = NULL;
	libpff_item_t *attachment             = NULL;
	libpff_record_entry_t *record_entry   = NULL;
	libpff_record_set_t *record_set       = NULL;
	off64_t seek_res                      = 0;
	size64_t data_size                    = 0;
	ssize_t read_count                    = 0;
	int att_type                          = 0;
	int entry_index                       = 0;
	int method                            = 0;
	int result                            = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int test_number                       = 0;
#endif

	result = libpff_io_handle_initialize( &io_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_item_tree_initialize( &item_tree, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_descriptor_initialize( &desc, 0, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &( item_tree->root_node ), &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( item_tree->root_node, (intptr_t *) desc, &error );
	desc = NULL;

	/* Add embedded item node 0x200044 to item_tree
	 */
	result = libpff_item_descriptor_initialize( &desc, 0x200044, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &emb_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( emb_node, (intptr_t *) desc, &error );
	desc = NULL;
	libcdata_tree_node_append_node( item_tree->root_node, emb_node, &error );
	emb_node = NULL;

	result = libpff_item_descriptor_initialize( &desc, 0x200025, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &att_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( att_node, (intptr_t *) desc, &error );
	desc = NULL;

	result = libpff_item_initialize( &attachment, io_handle, NULL, NULL, NULL, NULL, item_tree, att_node, LIBPFF_ITEM_FLAGS_DEFAULT, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	iatt = (libpff_internal_item_t *) attachment;
	iatt->type = LIBPFF_ITEM_TYPE_ATTACHMENT;

	if( iatt->item_values == NULL )
	{
		result = libpff_item_values_initialize( &( iatt->item_values ), 0x200025, 0, 0, 0, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	result = libpff_table_initialize( &( iatt->item_values->table ), 0x200025, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_record_set_initialize( &record_set, 2, LIBPFF_CODEPAGE_WINDOWS_1252, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Entry 0: ATTACHMENT_METHOD
	 */
	libpff_record_set_get_entry_by_index( record_set, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_ATTACHMENT_METHOD;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED;
	ire->value_data            = (uint8_t *) memory_allocate( 4 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, method_bytes, 4 ) );
	ire->value_data_size       = 4;
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 1: ATTACHMENT_DATA_OBJECT (binary data first)
	 */
	libpff_record_set_get_entry_by_index( record_set, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_ATTACHMENT_DATA_OBJECT;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_BINARY_DATA;
	ire->value_data            = (uint8_t *) memory_allocate( 8 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, att_data, 8 ) );
	ire->value_data_size       = 8;
	libpff_record_entry_free( &record_entry, &error );

	result = libcdata_array_append_entry( iatt->item_values->table->record_sets_array, &entry_index, (intptr_t *) record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	record_set = NULL;

	/* Test all attachment methods 0..7 in libpff_attachment_get_type
	 */
	for( method = 0;
	     method <= 7;
	     method++ )
	{
		libpff_table_get_record_entry_by_index( iatt->item_values->table, 0, 0, &record_entry, &error );
		ire = (libpff_internal_record_entry_t *) record_entry;
		ire->value_data[ 0 ] = (uint8_t) method;
		libpff_record_entry_free( &record_entry, &error );

		result = libpff_attachment_get_type( attachment, &att_type, &error );
		if( result == -1 )
		{
			libcerror_error_free( &error );
		}
	}
	/* Set method = 1 (BY_VALUE) and test get_data_size, data_read_buffer, data_seek_offset, get_data_file_io_handle
	 */
	libpff_table_get_record_entry_by_index( iatt->item_values->table, 0, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->value_data[ 0 ] = 1;
	libpff_record_entry_free( &record_entry, &error );

	result = libpff_attachment_get_data_size( attachment, &data_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_UINT64( "data_size", data_size, (uint64_t) 8 );

	read_count = libpff_attachment_data_read_buffer( attachment, read_buf, 4, &error );
	PFF_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 4 );

	seek_res = libpff_attachment_data_seek_offset( attachment, 2, SEEK_SET, &error );
	PFF_TEST_ASSERT_EQUAL_INT64( "seek_res", seek_res, (int64_t) 2 );

	read_count = libpff_attachment_data_read_buffer( attachment, read_buf, 6, &error );
	PFF_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 6 );

	result = libpff_attachment_get_data_file_io_handle( attachment, &att_bfio, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libbfio_handle_free( &att_bfio, &error );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		libpff_attachment_get_type( attachment, &att_type, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = test_number;
		libpff_attachment_get_data_size( attachment, &data_size, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = test_number;
		libpff_attachment_data_read_buffer( attachment, read_buf, 4, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = test_number;
		libpff_attachment_data_seek_offset( attachment, 0, SEEK_SET, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	/* Test embedded item (method = 5, VALUE_TYPE_OBJECT with id 0x200044)
	 */
	libpff_table_get_record_entry_by_index( iatt->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_OBJECT;
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, obj_id, 8 ) );
	libpff_record_entry_free( &record_entry, &error );

	/* Test VALUE_TYPE_OBJECT with method 5 (EMBEDDED), 6 (OLE), and 1 (error)
	 */
	for( method = 5;
	     method <= 6;
	     method++ )
	{
		libpff_table_get_record_entry_by_index( iatt->item_values->table, 0, 0, &record_entry, &error );
		ire = (libpff_internal_record_entry_t *) record_entry;
		ire->value_data[ 0 ] = (uint8_t) method;
		libpff_record_entry_free( &record_entry, &error );

		result = libpff_attachment_get_type( attachment, &att_type, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	libpff_table_get_record_entry_by_index( iatt->item_values->table, 0, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->value_data[ 0 ] = 1;
	libpff_record_entry_free( &record_entry, &error );

	result = libpff_attachment_get_type( attachment, &att_type, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test unsupported value_type in get_type
	 */
	libpff_table_get_record_entry_by_index( iatt->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED;
	libpff_record_entry_free( &record_entry, &error );

	result = libpff_attachment_get_type( attachment, &att_type, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Restore method = 5 and VALUE_TYPE_OBJECT for get_item
	 */
	libpff_table_get_record_entry_by_index( iatt->item_values->table, 0, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->value_data[ 0 ] = 5;
	libpff_record_entry_free( &record_entry, &error );

	libpff_table_get_record_entry_by_index( iatt->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_OBJECT;
	libpff_record_entry_free( &record_entry, &error );

	result = libpff_attachment_get_item( attachment, &attached_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "attached_item", attached_item );
	result = libpff_attachment_get_item( attachment, &attached_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &attached_item, &error );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_attachment_get_item( attachment, &attached_item, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			libpff_item_free( &attached_item, NULL );
			break;
		}
		else
		{
			libcerror_error_free( &error );
			libpff_item_free( &attached_item, NULL );
		}
	}
#endif

	/* Missing embedded item id error case
	 */
	libpff_table_get_record_entry_by_index( iatt->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->value_data[ 0 ] = 0x99;
	libpff_record_entry_free( &record_entry, &error );

	result = libpff_attachment_get_item( attachment, &attached_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Clean up
	 */
	libpff_item_free( &attachment, NULL );
	libcdata_tree_node_free( &att_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	libpff_item_tree_free( &item_tree, NULL );
	libpff_io_handle_free( &io_handle, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( att_bfio != NULL )
	{
		libbfio_handle_free( &att_bfio, NULL );
	}
	if( attached_item != NULL )
	{
		libpff_item_free( &attached_item, NULL );
	}
	if( record_entry != NULL )
	{
		libpff_record_entry_free( &record_entry, NULL );
	}
	if( record_set != NULL )
	{
		libpff_record_set_free( &record_set, NULL );
	}
	if( attachment != NULL )
	{
		libpff_item_free( &attachment, NULL );
	}
	if( att_node != NULL )
	{
		libcdata_tree_node_free( &att_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( item_tree != NULL )
	{
		libpff_item_tree_free( &item_tree, NULL );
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
#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	libcdata_tree_node_t *item_tree_node      = NULL;
	libcerror_error_t *error                  = NULL;
	libpff_io_handle_t *io_handle             = NULL;
	libpff_item_t *item                       = NULL;
	libpff_item_descriptor_t *item_descriptor = NULL;
	int result                                = 0;

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	PFF_TEST_UNREFERENCED_PARAMETER( argc )
	PFF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize test
	 */
	result = libpff_io_handle_initialize(
	          &io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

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

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_descriptor",
	 item_descriptor );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_initialize(
	          &item_tree_node,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item_tree_node",
	 item_tree_node );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_set_value(
	          item_tree_node,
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
	          &item,
	          io_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          item_tree_node,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "item",
	 item );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_attachment_get_type",
	 pff_test_attachment_get_type,
	 item );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_attachment_get_data_size",
	 pff_test_attachment_get_data_size,
	 item );

	PFF_TEST_RUN_WITH_ARGS(
	 "libpff_attachment_data_and_item",
	 pff_test_attachment_data_and_item,
	 item );

	PFF_TEST_RUN(
	 "libpff_attachment_synthetic_full",
	 pff_test_attachment_synthetic_full );

	/* Clean up
	 */
	result = libpff_item_free(
	          &item,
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

	result = libcdata_tree_node_free(
	          &item_tree_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "item_tree_node",
	 item_tree_node );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_io_handle_free(
	          &io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item != NULL )
	{
		libpff_item_free(
		 &item,
		 NULL );
	}
	if( item_tree_node != NULL )
	{
		libcdata_tree_node_free(
		 &item_tree_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free,
		 NULL );
	}
	if( item_descriptor != NULL )
	{
		libpff_item_descriptor_free(
		 &item_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libpff_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */
}


/*
 * Library message type test program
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

#include "pff_test_libcdata.h"
#include "pff_test_libcerror.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_codepage.h"
#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_item.h"
#include "../libpff/libpff_item_descriptor.h"
#include "../libpff/libpff_item_values.h"
#include "../libpff/libpff_local_descriptor_value.h"
#include "../libpff/libpff_mapi.h"
#include "../libpff/libpff_message.h"
#include "../libpff/libpff_record_entry.h"
#include "../libpff/libpff_record_set.h"
#include "../libpff/libpff_table.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Helper to initialize a synthetic item for message tests
 * Returns 1 if successful or 0 if not
 */
int pff_test_message_create_item(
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

	result = libcdata_tree_node_initialize(
	          item_tree_node,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          *item_tree_node,
	          (intptr_t *) item_descriptor,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

/* Tests the internal libpff_message_initialize_sub_item_* and determine_* functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_message_internal_functions(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libpff_message_initialize_sub_item_attachments(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_initialize_sub_item_recipients(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_determine_attachment(
	          NULL,
	          NULL,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_determine_attachments(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_determine_recipients(
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the libpff_message_get_entry_value_* and timestamp functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_message_get_properties(
     void )
{
	uint16_t utf16_string[ 32 ];
	uint8_t utf8_string[ 32 ];

	libcdata_tree_node_t *item_tree_node = NULL;
	libcerror_error_t *error             = NULL;
	libpff_io_handle_t *io_handle        = NULL;
	libpff_item_t *message               = NULL;
	size_t string_size                   = 0;
	uint64_t filetime                    = 0;
	int result                           = 0;

	/* Initialize test with unsupported item type
	 */
	result = pff_test_message_create_item(
	          LIBPFF_ITEM_TYPE_FOLDER,
	          &io_handle,
	          &item_tree_node,
	          &message );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libpff_message_get_entry_value_utf8_string_size(
	          NULL,
	          LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	          &string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_entry_value_utf8_string(
	          NULL,
	          LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	          utf8_string,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_entry_value_utf16_string_size(
	          NULL,
	          LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	          &string_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_entry_value_utf16_string(
	          NULL,
	          LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	          utf16_string,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_client_submit_time(
	          NULL,
	          &filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_delivery_time(
	          NULL,
	          &filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_creation_time(
	          NULL,
	          &filetime,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_modification_time(
	          NULL,
	          &filetime,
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
	 &message,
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
	if( message != NULL )
	{
		libpff_item_free(
		 &message,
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

/* Tests the libpff_message_get_attachments, recipients, and body functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_message_get_sub_items_and_bodies(
     void )
{
	uint8_t body[ 32 ];

	libcdata_tree_node_t *item_tree_node = NULL;
	libcerror_error_t *error             = NULL;
	libpff_io_handle_t *io_handle        = NULL;
	libpff_item_t *message               = NULL;
	libpff_item_t *sub_item              = NULL;
	size_t body_size                     = 0;
	int count                            = 0;
	int result                           = 0;

	/* Initialize test with unsupported type (folder)
	 */
	result = pff_test_message_create_item(
	          LIBPFF_ITEM_TYPE_FOLDER,
	          &io_handle,
	          &item_tree_node,
	          &message );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Attachments error cases
	 */
	result = libpff_message_get_number_of_attachments(
	          NULL,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_number_of_attachments(
	          message,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_number_of_attachments(
	          message,
	          &count,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_attachment(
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

	result = libpff_message_get_attachment(
	          message,
	          0,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_attachment(
	          message,
	          0,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_attachments(
	          NULL,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_attachments(
	          message,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_attachments(
	          message,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Recipients error cases
	 */
	result = libpff_message_get_recipients(
	          NULL,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_recipients(
	          message,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_recipients(
	          message,
	          &sub_item,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Body error cases
	 */
	result = libpff_message_get_plain_text_body_size(
	          NULL,
	          &body_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_plain_text_body(
	          NULL,
	          body,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_rtf_body_size(
	          NULL,
	          &body_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_rtf_body(
	          NULL,
	          body,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_html_body_size(
	          NULL,
	          &body_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libpff_message_get_html_body(
	          NULL,
	          body,
	          32,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Email message with unpopulated item values error paths
	 */
	( (libpff_internal_item_t *) message )->type = LIBPFF_ITEM_TYPE_EMAIL;

	result = libpff_message_get_number_of_attachments(
	          message,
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

	result = libpff_message_get_attachments(
	          message,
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

	result = libpff_message_get_recipients(
	          message,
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
	 &message,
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
	if( message != NULL )
	{
		libpff_item_free(
		 &message,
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

/* Tests message bodies (plain text ASCII/UTF-16/binary, HTML ASCII/UTF-16/binary, RTF),
 * attachments, recipients, and sub-item initializers on a populated synthetic message
 * Returns 1 if successful or 0 if not
 */
int pff_test_message_synthetic_bodies_and_sub_items(
     void )
{
	uint8_t ascii_body[ 12 ] = { 'H', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd', 0 };
	uint8_t utf16_body[ 12 ] = { 'H', 0, 'e', 0, 'l', 0, 'l', 0, 'o', 0, 0, 0 };
	uint8_t html_body[ 16 ]  = { '<', 'h', 't', 'm', 'l', '>', 'H', 'i', '<', '/', 'h', 't', 'm', 'l', '>', 0 };
	uint8_t html_u16[ 16 ]   = { '<', 0, 'p', 0, '>', 0, 'H', 0, 'i', 0, '<', 0, '/', 0, 'p', 0 };
	/* Valid LZFu MELA (uncompressed) RTF: raw_size=25, uncompressed_size=13, magic="MELA", crc=0, data="{\rtf1 Hello}"
	 */
	uint8_t rtf_mela[ 29 ]   = {
		0x19, 0x00, 0x00, 0x00,
		0x0d, 0x00, 0x00, 0x00,
		'M', 'E', 'L', 'A',
		0x00, 0x00, 0x00, 0x00,
		'{', '\\', 'r', 't', 'f', '1', ' ', 'H', 'e', 'l', 'l', 'o', '}'
	};
	uint8_t out_buf[ 64 ];
	uint16_t u16_buf[ 64 ];

	libcdata_tree_node_t *att_child        = NULL;
	libcdata_tree_node_t *att_node         = NULL;
	libcdata_tree_node_t *msg_node         = NULL;
	libcdata_tree_node_t *rec_node         = NULL;
	libcerror_error_t *error               = NULL;
	libpff_internal_item_t *imsg           = NULL;
	libpff_internal_record_entry_t *ire    = NULL;
	libpff_io_handle_t *io_handle          = NULL;
	libpff_item_descriptor_t *desc         = NULL;
	libpff_item_t *message                 = NULL;
	libpff_item_t *sub_item                = NULL;
	libpff_local_descriptor_value_t *ldv   = NULL;
	libpff_record_entry_t *record_entry    = NULL;
	libpff_record_set_t *record_set        = NULL;
	size_t body_size                       = 0;
	int count                              = 0;
	int entry_index                        = 0;
	int result                             = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int test_number                        = 0;
#endif

	if( pff_test_message_create_item( LIBPFF_ITEM_TYPE_EMAIL, &io_handle, &msg_node, &message ) != 1 )
	{
		return( 0 );
	}
	imsg                 = (libpff_internal_item_t *) message;
	imsg->ascii_codepage = LIBPFF_CODEPAGE_WINDOWS_1252;

	if( imsg->item_values == NULL )
	{
		result = libpff_item_values_initialize( &( imsg->item_values ), 0x200024, 0, 0, 0, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	result = libpff_table_initialize( &( imsg->item_values->table ), 0x200024, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_record_set_initialize( &record_set, 4, LIBPFF_CODEPAGE_WINDOWS_1252, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Entry 0: PLAIN_TEXT (ASCII first, then UTF-16LE, then BINARY)
	 */
	libpff_record_set_get_entry_by_index( record_set, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_MESSAGE_BODY_PLAIN_TEXT;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	ire->value_data            = (uint8_t *) memory_allocate( 12 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, ascii_body, 12 ) );
	ire->value_data_size       = 12;
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 1: HTML (BINARY first, then ASCII, then UTF-16LE)
	 */
	libpff_record_set_get_entry_by_index( record_set, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_MESSAGE_BODY_HTML;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_BINARY_DATA;
	ire->value_data            = (uint8_t *) memory_allocate( 16 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, html_body, 16 ) );
	ire->value_data_size       = 16;
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 2: COMPRESSED_RTF
	 */
	libpff_record_set_get_entry_by_index( record_set, 2, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_MESSAGE_BODY_COMPRESSED_RTF;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_BINARY_DATA;
	ire->value_data            = (uint8_t *) memory_allocate( 29 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, rtf_mela, 29 ) );
	ire->value_data_size       = 29;
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 3: MESSAGE_SUBJECT
	 */
	libpff_record_set_get_entry_by_index( record_set, 3, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	ire->value_data            = (uint8_t *) memory_allocate( 12 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, ascii_body, 12 ) );
	ire->value_data_size       = 12;
	libpff_record_entry_free( &record_entry, &error );

	result = libcdata_array_append_entry( imsg->item_values->table->record_sets_array, &entry_index, (intptr_t *) record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	record_set = NULL;

	/* Test message string getters (UTF-8 and UTF-16)
	 */
	result = libpff_message_get_entry_value_utf8_string_size( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, &body_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_entry_value_utf8_string( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, out_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_entry_value_utf16_string_size( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, &body_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_entry_value_utf16_string( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, u16_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test plain text body: ASCII, UTF-16LE, BINARY, and buffer-too-small / NULL errors
	 */
	result = libpff_message_get_plain_text_body_size( message, &body_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_plain_text_body( message, out_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_plain_text_body( message, out_buf, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_UNICODE;
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, utf16_body, 12 ) );
	result = libpff_message_get_plain_text_body_size( message, &body_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_plain_text_body( message, out_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_plain_text_body( message, out_buf, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	ire->identifier.value_type = LIBPFF_VALUE_TYPE_BINARY_DATA;
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, ascii_body, 12 ) );
	result = libpff_message_get_plain_text_body_size( message, &body_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_plain_text_body( message, out_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_plain_text_body( message, out_buf, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_record_entry_free( &record_entry, &error );

	/* Test HTML body: BINARY, ASCII, UTF-16LE, and buffer-too-small
	 */
	result = libpff_message_get_html_body_size( message, &body_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_buf, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	result = libpff_message_get_html_body_size( message, &body_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_buf, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_UNICODE;
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, html_u16, 16 ) );
	result = libpff_message_get_html_body_size( message, &body_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_buf, 64, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_buf, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_record_entry_free( &record_entry, &error );

	/* Test RTF body (size, get, buffer too small)
	 */
	result = libpff_message_get_rtf_body_size( message, &body_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_rtf_body( message, out_buf, 64, &error );
	libcerror_error_free( &error );
	result = libpff_message_get_rtf_body( message, out_buf, 2, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test libpff_message_initialize_sub_item_attachments and recipients error paths
	 */
	result = libpff_local_descriptor_value_initialize( &ldv, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	ldv->identifier                   = LIBPFF_LOCAL_DESCRIPTOR_IDENTIFIER_ATTACHMENTS;
	ldv->data_identifier              = 0;
	ldv->local_descriptors_identifier = 0;

	result = libpff_message_initialize_sub_item_attachments( NULL, imsg->item_descriptor, ldv, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_initialize_sub_item_attachments( imsg, NULL, ldv, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_initialize_sub_item_attachments( imsg, imsg->item_descriptor, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_initialize_sub_item_attachments( imsg, imsg->item_descriptor, ldv, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	if( imsg->sub_item_values[ 0 ] != NULL )
	{
		libpff_item_values_free( &( imsg->sub_item_values[ 0 ] ), NULL );
	}
	ldv->identifier = LIBPFF_LOCAL_DESCRIPTOR_IDENTIFIER_RECIPIENTS;
	result = libpff_message_initialize_sub_item_recipients( NULL, imsg->item_descriptor, ldv, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_initialize_sub_item_recipients( imsg, NULL, ldv, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_initialize_sub_item_recipients( imsg, imsg->item_descriptor, NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_initialize_sub_item_recipients( imsg, imsg->item_descriptor, ldv, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	if( imsg->sub_item_values[ 1 ] != NULL )
	{
		libpff_item_values_free( &( imsg->sub_item_values[ 1 ] ), NULL );
	}
	libpff_local_descriptor_value_free( &ldv, &error );

	/* Construct synthetic sub_item_tree_node[ 0..1 ] and sub_item_values[ 0..1 ] directly
	 */
	result = libpff_item_descriptor_initialize( &desc, LIBPFF_LOCAL_DESCRIPTOR_IDENTIFIER_ATTACHMENTS, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &att_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( att_node, (intptr_t *) desc, &error );
	desc = NULL;
	result = libpff_item_descriptor_initialize( &desc, 0x200025, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &att_child, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( att_child, (intptr_t *) desc, &error );
	desc = NULL;
	libcdata_tree_node_append_node( att_node, att_child, &error );
	att_child = NULL;

	result = libpff_item_descriptor_initialize( &desc, LIBPFF_LOCAL_DESCRIPTOR_IDENTIFIER_RECIPIENTS, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &rec_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( rec_node, (intptr_t *) desc, &error );
	desc = NULL;

	result = libpff_item_values_initialize( &( imsg->sub_item_values[ 0 ] ), LIBPFF_LOCAL_DESCRIPTOR_IDENTIFIER_ATTACHMENTS, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_table_initialize( &( imsg->sub_item_values[ 0 ]->table ), LIBPFF_LOCAL_DESCRIPTOR_IDENTIFIER_ATTACHMENTS, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_item_values_initialize( &( imsg->sub_item_values[ 1 ] ), LIBPFF_LOCAL_DESCRIPTOR_IDENTIFIER_RECIPIENTS, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_table_initialize( &( imsg->sub_item_values[ 1 ]->table ), LIBPFF_LOCAL_DESCRIPTOR_IDENTIFIER_RECIPIENTS, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	imsg->sub_item_tree_node[ 0 ] = att_node;
	imsg->sub_item_tree_node[ 1 ] = rec_node;

	result = libpff_message_get_number_of_attachments( message, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	PFF_TEST_ASSERT_EQUAL_INT( "count", count, 1 );

	result = libpff_message_get_attachment( message, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_attachment( message, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );
	result = libpff_message_get_attachment( message, 99, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_message_get_attachments( message, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_attachments( message, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );

	result = libpff_message_get_recipients( message, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_recipients( message, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	libpff_item_free( &sub_item, &error );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_message_get_attachment( message, 0, &sub_item, &error );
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
		result = libpff_message_get_attachments( message, &sub_item, &error );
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
		result = libpff_message_get_recipients( message, &sub_item, &error );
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

	/* Clean up (note: sub_item_tree_node[ 0 ] and [ 1 ] are freed by libpff_item_free)
	 */
	(void) att_node;
	(void) rec_node;
	libpff_item_free( &message, NULL );
	libcdata_tree_node_free( &msg_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	libpff_io_handle_free( &io_handle, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( ldv != NULL )
	{
		libpff_local_descriptor_value_free( &ldv, NULL );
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
	if( att_child != NULL )
	{
		libcdata_tree_node_free( &att_child, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( desc != NULL )
	{
		libpff_item_descriptor_free( &desc, NULL );
	}
	if( message != NULL )
	{
		libpff_item_free( &message, NULL );
	}
	if( msg_node != NULL )
	{
		libcdata_tree_node_free( &msg_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	}
	if( io_handle != NULL )
	{
		libpff_io_handle_free( &io_handle, NULL );
	}
	return( 0 );
}

/* Tests codepage fallback, unsupported types, entry_value string getters, and error paths
 * Returns 1 if successful or 0 if not
 */
int pff_test_message_error_and_codepage_paths(
     void )
{
	uint8_t plain_txt[ 6 ]   = { 'H', 'e', 'l', 'l', 'o', 0 };
	uint8_t out_utf8[ 32 ];
	uint16_t out_utf16[ 32 ];

	libcdata_tree_node_t *msg_node        = NULL;
	libcerror_error_t *error              = NULL;
	libpff_internal_item_t *imsg          = NULL;
	libpff_internal_record_entry_t *ire   = NULL;
	libpff_io_handle_t *io_handle         = NULL;
	libpff_item_descriptor_t *desc        = NULL;
	libpff_item_t *message                = NULL;
	libpff_item_t *sub_item               = NULL;
	libpff_record_entry_t *record_entry   = NULL;
	libpff_record_set_t *record_set       = NULL;
	size_t val_size                       = 0;
	int count                             = 0;
	int entry_index                       = 0;
	int result                            = 0;
#if defined( HAVE_PFF_TEST_MEMORY )
	int test_number                       = 0;
#endif

	result = libpff_io_handle_initialize( &io_handle, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_item_descriptor_initialize( &desc, 0x200024, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_tree_node_initialize( &msg_node, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libcdata_tree_node_set_value( msg_node, (intptr_t *) desc, &error );
	desc = NULL;
	result = libpff_item_initialize( &message, io_handle, NULL, NULL, NULL, NULL, NULL, msg_node, LIBPFF_ITEM_FLAGS_DEFAULT, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	imsg = (libpff_internal_item_t *) message;
	imsg->type           = LIBPFF_ITEM_TYPE_EMAIL;
	imsg->ascii_codepage = LIBPFF_CODEPAGE_WINDOWS_1252;
	if( imsg->item_values == NULL )
	{
		result = libpff_item_values_initialize( &( imsg->item_values ), 0x200024, 0, 0, 0, &error );
		PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	}
	result = libpff_table_initialize( &( imsg->item_values->table ), 0x200024, 0, 0, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_record_set_initialize( &record_set, 3, LIBPFF_CODEPAGE_WINDOWS_1252, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Entry 0: PLAIN_TEXT (ASCII)
	 */
	libpff_record_set_get_entry_by_index( record_set, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_MESSAGE_BODY_PLAIN_TEXT;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	ire->value_data            = (uint8_t *) memory_allocate( 6 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, plain_txt, 6 ) );
	ire->value_data_size       = 6;
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 1: HTML (ASCII)
	 */
	libpff_record_set_get_entry_by_index( record_set, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_MESSAGE_BODY_HTML;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	ire->value_data            = (uint8_t *) memory_allocate( 6 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, plain_txt, 6 ) );
	ire->value_data_size       = 6;
	libpff_record_entry_free( &record_entry, &error );

	/* Entry 2: MESSAGE_SUBJECT
	 */
	libpff_record_set_get_entry_by_index( record_set, 2, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.format     = LIBPFF_RECORD_ENTRY_IDENTIFIER_FORMAT_MAPI_PROPERTY;
	ire->identifier.entry_type = LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	ire->value_data            = (uint8_t *) memory_allocate( 6 );
	PFF_TEST_ASSERT_IS_NOT_NULL( "value_data", ire->value_data );
	PFF_TEST_ASSERT_IS_NOT_NULL( "copy", memory_copy( ire->value_data, plain_txt, 6 ) );
	ire->value_data_size       = 6;
	libpff_record_entry_free( &record_entry, &error );

	result = libcdata_array_append_entry( imsg->item_values->table->record_sets_array, &entry_index, (intptr_t *) record_set, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	record_set = NULL;

	/* Test message_codepage == 0 && message_body_codepage == 0 fallback in plain_text & html getters
	 */
	imsg->message_codepage      = 0;
	imsg->message_body_codepage = 0;
	result = libpff_message_get_plain_text_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	imsg->message_codepage      = 0;
	imsg->message_body_codepage = 0;
	result = libpff_message_get_plain_text_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	imsg->message_codepage      = 0;
	imsg->message_body_codepage = 0;
	result = libpff_message_get_html_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	imsg->message_codepage      = 0;
	imsg->message_body_codepage = 0;
	result = libpff_message_get_html_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test codepage fallback (0x81 is invalid in Windows-1252, valid in ISO-8859-1)
	 */
	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->value_data[ 0 ] = 0x81;
	libpff_record_entry_free( &record_entry, &error );

	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->value_data[ 0 ] = 0x81;
	libpff_record_entry_free( &record_entry, &error );

	imsg->message_body_codepage = 9999;
	imsg->message_codepage      = 9999;
	imsg->ascii_codepage        = LIBPFF_CODEPAGE_WINDOWS_1252;

	result = libpff_message_get_plain_text_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_plain_text_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Fallback failure when all codepages reject conversion
	 */
	imsg->message_body_codepage = 9999;
	imsg->message_codepage      = 9999;
	imsg->ascii_codepage        = 9999;

	result = libpff_message_get_plain_text_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_plain_text_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test HTML body non-NUL-terminated ASCII / UNICODE / BINARY_DATA
	 */
	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->value_data_size = 5;
	libpff_record_entry_free( &record_entry, &error );
	result = libpff_message_get_html_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_UNICODE;
	ire->value_data_size       = 4;
	libpff_record_entry_free( &record_entry, &error );
	result = libpff_message_get_html_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_BINARY_DATA;
	ire->value_data_size       = 5;
	libpff_record_entry_free( &record_entry, &error );
	result = libpff_message_get_html_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_html_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->identifier.value_type = LIBPFF_VALUE_TYPE_STRING_ASCII;
	ire->value_data_size       = 6;
	libpff_record_entry_free( &record_entry, &error );

	/* Restore 'H' and valid codepages and test OOM paths on plain_text and html body getters
	 */
	imsg->message_body_codepage = 0;
	imsg->message_codepage      = 0;
	imsg->ascii_codepage        = LIBPFF_CODEPAGE_WINDOWS_1252;
	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 0, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->value_data[ 0 ] = 'H';
	libpff_record_entry_free( &record_entry, &error );

	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 1, &record_entry, &error );
	ire = (libpff_internal_record_entry_t *) record_entry;
	ire->value_data[ 0 ] = 'H';
	libpff_record_entry_free( &record_entry, &error );

#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		libpff_message_get_plain_text_body_size( message, &val_size, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = test_number;
		libpff_message_get_plain_text_body( message, out_utf8, 32, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = test_number;
		libpff_message_get_html_body_size( message, &val_size, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );

		pff_test_malloc_attempts_before_fail = test_number;
		libpff_message_get_html_body( message, out_utf8, 32, &error );
		pff_test_malloc_attempts_before_fail = -1;
		libcerror_error_free( &error );
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	/* Test get_entry_value_utf8/utf16_string{,_size} regular + error paths
	 */
	result = libpff_message_get_entry_value_utf8_string_size( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_entry_value_utf8_string( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_entry_value_utf8_string( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, out_utf8, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_entry_value_utf8_string( NULL, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_message_get_entry_value_utf16_string_size( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_entry_value_utf16_string_size( NULL, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_entry_value_utf16_string( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, out_utf16, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_message_get_entry_value_utf16_string( message, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, out_utf16, 1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_entry_value_utf16_string( NULL, LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT, out_utf16, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test unsupported body value types (INT32)
	 */
	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 0, &record_entry, &error );
	( (libpff_internal_record_entry_t *) record_entry )->identifier.value_type = LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED;
	libpff_record_entry_free( &record_entry, &error );
	result = libpff_message_get_plain_text_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_plain_text_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libpff_table_get_record_entry_by_index( imsg->item_values->table, 0, 1, &record_entry, &error );
	( (libpff_internal_record_entry_t *) record_entry )->identifier.value_type = LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED;
	libpff_record_entry_free( &record_entry, &error );
	result = libpff_message_get_html_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_html_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test unsupported item type (FOLDER) across all message APIs
	 */
	imsg->type = LIBPFF_ITEM_TYPE_FOLDER;
	result = libpff_message_get_number_of_attachments( message, &count, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_attachment( message, 0, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_attachments( message, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_recipients( message, &sub_item, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_plain_text_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_plain_text_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_rtf_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_message_get_rtf_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	result = libpff_message_get_html_body_size( message, &val_size, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_get_html_body( message, out_utf8, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test determine_attachment / determine_attachments / determine_recipients error cases
	 */
	result = libpff_message_determine_attachment( NULL, NULL, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_determine_attachments( NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );
	result = libpff_message_determine_recipients( NULL, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libpff_item_free( &message, NULL );
	libcdata_tree_node_free( &msg_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
	libpff_io_handle_free( &io_handle, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( record_entry != NULL )
	{
		libpff_record_entry_free( &record_entry, NULL );
	}
	if( record_set != NULL )
	{
		libpff_record_set_free( &record_set, NULL );
	}
	if( message != NULL )
	{
		libpff_item_free( &message, NULL );
	}
	if( msg_node != NULL )
	{
		libcdata_tree_node_free( &msg_node, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_descriptor_free, NULL );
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
	 "libpff_message_internal_functions",
	 pff_test_message_internal_functions );

	PFF_TEST_RUN(
	 "libpff_message_get_properties",
	 pff_test_message_get_properties );

	PFF_TEST_RUN(
	 "libpff_message_get_sub_items_and_bodies",
	 pff_test_message_get_sub_items_and_bodies );

	PFF_TEST_RUN(
	 "libpff_message_synthetic_bodies_and_sub_items",
	 pff_test_message_synthetic_bodies_and_sub_items );

	PFF_TEST_RUN(
	 "libpff_message_error_and_codepage_paths",
	 pff_test_message_error_and_codepage_paths );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

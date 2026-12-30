/*
 * Library read item testing program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include <stdio.h>

#include "pff_test_libbfio.h"
#include "pff_test_libcerror.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"

/* Reads and exercises all typed getters on a record entry
 * Returns 1 if successful or -1 on error
 */
int pff_test_read_record_entry(
     libpff_record_entry_t *record_entry )
{
	uint8_t guid[ 16 ];
	uint8_t read_buffer[ 64 ];

	libpff_error_t *error                        = NULL;
	libpff_multi_value_t *multi_value            = NULL;
	libpff_name_to_id_map_entry_t *map_entry     = NULL;
	uint16_t *utf16_string                       = NULL;
	uint8_t *value_data                          = NULL;
	uint8_t *utf8_string                         = NULL;
	double floating_point                        = 0.0;
	off64_t seek_offset                          = 0;
	size64_t value_size                          = 0;
	size_t data_size                             = 0;
	size_t string_size                           = 0;
	ssize_t read_count                           = 0;
	uint64_t value_64bit                         = 0;
	uint32_t entry_type                          = 0;
	uint32_t value_32bit                         = 0;
	uint32_t value_type                          = 0;
	uint16_t value_16bit                         = 0;
	uint8_t value_boolean                        = 0;
	int multi_value_index                        = 0;
	int number_of_multi_values                   = 0;
	int result                                   = 0;

	result = libpff_record_entry_get_entry_type(
	          record_entry,
	          &entry_type,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_record_entry_get_value_type(
	          record_entry,
	          &value_type,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_record_entry_get_name_to_id_map_entry(
	          record_entry,
	          &map_entry,
	          &error );

	PFF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_record_entry_get_data_size(
	          record_entry,
	          &data_size,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( ( data_size > 0 )
	 && ( data_size <= 65536 ) )
	{
		value_data = (uint8_t *) memory_allocate(
		                          data_size );

		PFF_TEST_ASSERT_IS_NOT_NULL(
		 "value_data",
		 value_data );

		result = libpff_record_entry_get_data(
		          record_entry,
		          value_data,
		          data_size,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		memory_free(
		 value_data );

		value_data = NULL;
	}
	seek_offset = libpff_record_entry_seek_offset(
	               record_entry,
	               0,
	               SEEK_SET,
	               &error );

	if( seek_offset == -1 )
	{
		libpff_error_free(
		 &error );
	}
	else if( data_size > 0 )
	{
		read_count = libpff_record_entry_read_buffer(
		              record_entry,
		              read_buffer,
		              ( data_size < 64 ) ? data_size : 64,
		              &error );

		if( read_count == -1 )
		{
			libpff_error_free(
			 &error );
		}
	}
	switch( value_type )
	{
		case LIBPFF_VALUE_TYPE_BOOLEAN:
			if( libpff_record_entry_get_data_as_boolean(
			     record_entry,
			     &value_boolean,
			     &error ) == -1 )
			{
				libpff_error_free(
				 &error );
			}
			break;

		case LIBPFF_VALUE_TYPE_INTEGER_16BIT_SIGNED:
			if( libpff_record_entry_get_data_as_16bit_integer(
			     record_entry,
			     &value_16bit,
			     &error ) == -1 )
			{
				libpff_error_free(
				 &error );
			}
			break;

		case LIBPFF_VALUE_TYPE_INTEGER_32BIT_SIGNED:
			if( libpff_record_entry_get_data_as_32bit_integer(
			     record_entry,
			     &value_32bit,
			     &error ) == -1 )
			{
				libpff_error_free(
				 &error );
			}
			if( libpff_record_entry_get_data_as_size(
			     record_entry,
			     &value_size,
			     &error ) == -1 )
			{
				libpff_error_free(
				 &error );
			}
			break;

		case LIBPFF_VALUE_TYPE_INTEGER_64BIT_SIGNED:
			if( libpff_record_entry_get_data_as_64bit_integer(
			     record_entry,
			     &value_64bit,
			     &error ) == -1 )
			{
				libpff_error_free(
				 &error );
			}
			break;

		case LIBPFF_VALUE_TYPE_FILETIME:
			if( libpff_record_entry_get_data_as_filetime(
			     record_entry,
			     &value_64bit,
			     &error ) == -1 )
			{
				libpff_error_free(
				 &error );
			}
			break;

		case LIBPFF_VALUE_TYPE_FLOATINGTIME:
			if( libpff_record_entry_get_data_as_floatingtime(
			     record_entry,
			     &value_64bit,
			     &error ) == -1 )
			{
				libpff_error_free(
				 &error );
			}
			break;

		case LIBPFF_VALUE_TYPE_FLOAT_32BIT:
		case LIBPFF_VALUE_TYPE_DOUBLE_64BIT:
			if( libpff_record_entry_get_data_as_floating_point(
			     record_entry,
			     &floating_point,
			     &error ) == -1 )
			{
				libpff_error_free(
				 &error );
			}
			break;

		case LIBPFF_VALUE_TYPE_GUID:
			if( libpff_record_entry_get_data_as_guid(
			     record_entry,
			     guid,
			     16,
			     &error ) == -1 )
			{
				libpff_error_free(
				 &error );
			}
			break;

		case LIBPFF_VALUE_TYPE_STRING_ASCII:
		case LIBPFF_VALUE_TYPE_STRING_UNICODE:
			result = libpff_record_entry_get_data_as_utf8_string_size(
			          record_entry,
			          &string_size,
			          &error );

			if( ( result == 1 )
			 && ( string_size > 0 ) )
			{
				utf8_string = (uint8_t *) memory_allocate(
				                           string_size );

				if( utf8_string != NULL )
				{
					if( libpff_record_entry_get_data_as_utf8_string(
					     record_entry,
					     utf8_string,
					     string_size,
					     &error ) == -1 )
					{
						libpff_error_free(
						 &error );
					}
					memory_free(
					 utf8_string );

					utf8_string = NULL;
				}
			}
			else if( result == -1 )
			{
				libpff_error_free(
				 &error );
			}
			result = libpff_record_entry_get_data_as_utf16_string_size(
			          record_entry,
			          &string_size,
			          &error );

			if( ( result == 1 )
			 && ( string_size > 0 ) )
			{
				utf16_string = (uint16_t *) memory_allocate(
				                             sizeof( uint16_t ) * string_size );

				if( utf16_string != NULL )
				{
					if( libpff_record_entry_get_data_as_utf16_string(
					     record_entry,
					     utf16_string,
					     string_size,
					     &error ) == -1 )
					{
						libpff_error_free(
						 &error );
					}
					memory_free(
					 utf16_string );

					utf16_string = NULL;
				}
			}
			else if( result == -1 )
			{
				libpff_error_free(
				 &error );
			}
			break;

		default:
			if( ( value_type & 0x1000 ) != 0 )
			{
				result = libpff_record_entry_get_multi_value(
				          record_entry,
				          &multi_value,
				          &error );

				if( ( result == 1 )
				 && ( multi_value != NULL ) )
				{
					if( libpff_multi_value_get_number_of_values(
					     multi_value,
					     &number_of_multi_values,
					     &error ) == 1 )
					{
						for( multi_value_index = 0;
						     multi_value_index < number_of_multi_values;
						     multi_value_index++ )
						{
							if( ( value_type == LIBPFF_VALUE_TYPE_MULTI_VALUE_STRING_ASCII )
							 || ( value_type == LIBPFF_VALUE_TYPE_MULTI_VALUE_STRING_UNICODE ) )
							{
								if( libpff_multi_value_get_value_utf8_string_size(
								     multi_value,
								     multi_value_index,
								     &string_size,
								     &error ) == -1 )
								{
									libpff_error_free(
									 &error );
								}
							}
						}
					}
					else
					{
						libpff_error_free(
						 &error );
					}
					libpff_multi_value_free(
					 &multi_value,
					 NULL );
				}
				else if( result == -1 )
				{
					libpff_error_free(
					 &error );
				}
			}
			break;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( multi_value != NULL )
	{
		libpff_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( utf16_string != NULL )
	{
		memory_free(
		 utf16_string );
	}
	if( utf8_string != NULL )
	{
		memory_free(
		 utf8_string );
	}
	if( value_data != NULL )
	{
		memory_free(
		 value_data );
	}
	return( -1 );
}

/* Exercises attachment-specific APIs on an attachment item
 * Returns 1 if successful or -1 on error
 */
int pff_test_read_attachment(
     libpff_item_t *attachment )
{
	uint8_t buffer[ 64 ];

#if defined( LIBPFF_HAVE_BFIO )
	libbfio_handle_t *attachment_io_handle = NULL;
#endif
	libpff_error_t *error                  = NULL;
	libpff_item_t *attached_item           = NULL;
	off64_t seek_offset                    = 0;
	size64_t data_size                     = 0;
	ssize_t read_count                     = 0;
	int attachment_type                    = 0;
	int result                             = 0;

	result = libpff_attachment_get_type(
	          attachment,
	          &attachment_type,
	          &error );

	if( result == -1 )
	{
		libpff_error_free(
		 &error );

		return( 1 );
	}
	if( attachment_type == LIBPFF_ATTACHMENT_TYPE_DATA )
	{
		result = libpff_attachment_get_data_size(
		          attachment,
		          &data_size,
		          &error );

		if( result == -1 )
		{
			libpff_error_free(
			 &error );
		}
		else if( data_size > 0 )
		{
			seek_offset = libpff_attachment_data_seek_offset(
			               attachment,
			               0,
			               SEEK_SET,
			               &error );

			if( seek_offset == -1 )
			{
				libpff_error_free(
				 &error );
			}
			read_count = libpff_attachment_data_read_buffer(
			              attachment,
			              buffer,
			              ( data_size < 64 ) ? (size_t) data_size : 64,
			              &error );

			if( read_count == -1 )
			{
				libpff_error_free(
				 &error );
			}
		}
#if defined( LIBPFF_HAVE_BFIO )
		result = libpff_attachment_get_data_file_io_handle(
		          attachment,
		          &attachment_io_handle,
		          &error );

		if( result == 1 )
		{
			if( libbfio_handle_open(
			     attachment_io_handle,
			     LIBBFIO_OPEN_READ,
			     NULL ) == 1 )
			{
				libbfio_handle_get_size(
				 attachment_io_handle,
				 &data_size,
				 NULL );
				libbfio_handle_seek_offset(
				 attachment_io_handle,
				 0,
				 SEEK_SET,
				 NULL );
				libbfio_handle_read_buffer(
				 attachment_io_handle,
				 buffer,
				 16,
				 NULL );
				libbfio_handle_close(
				 attachment_io_handle,
				 NULL );
			}
			libbfio_handle_free(
			 &attachment_io_handle,
			 NULL );
		}
		else if( result == -1 )
		{
			libpff_error_free(
			 &error );
		}
#endif /* defined( LIBPFF_HAVE_BFIO ) */
	}
	else if( attachment_type == LIBPFF_ATTACHMENT_TYPE_ITEM )
	{
		result = libpff_attachment_get_item(
		          attachment,
		          &attached_item,
		          &error );

		if( result == 1 )
		{
			libpff_item_free(
			 &attached_item,
			 NULL );
		}
		else if( result == -1 )
		{
			libpff_error_free(
			 &error );
		}
	}
	return( 1 );
}

/* Exercises folder-specific APIs on a folder item
 * Returns 1 if successful or -1 on error
 */
int pff_test_read_folder(
     libpff_item_t *folder )
{
	libpff_error_t *error           = NULL;
	libpff_item_t *sub_item         = NULL;
	libpff_item_t *lookup_item      = NULL;
	uint16_t *utf16_name            = NULL;
	uint8_t *utf8_name              = NULL;
	size_t utf16_name_size          = 0;
	size_t utf8_name_size           = 0;
	uint8_t folder_type             = 0;
	int count                       = 0;
	int index                       = 0;
	int result                      = 0;

	result = libpff_folder_get_type(
	          folder,
	          &folder_type,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_folder_get_utf8_name_size(
	          folder,
	          &utf8_name_size,
	          &error );

	if( ( result == 1 )
	 && ( utf8_name_size > 0 ) )
	{
		utf8_name = (uint8_t *) memory_allocate(
		                         utf8_name_size );

		if( utf8_name != NULL )
		{
			libpff_folder_get_utf8_name(
			 folder,
			 utf8_name,
			 utf8_name_size,
			 NULL );
			memory_free(
			 utf8_name );

			utf8_name = NULL;
		}
	}
	else if( result == -1 )
	{
		libpff_error_free(
		 &error );
	}
	result = libpff_folder_get_utf16_name_size(
	          folder,
	          &utf16_name_size,
	          &error );

	if( ( result == 1 )
	 && ( utf16_name_size > 0 ) )
	{
		utf16_name = (uint16_t *) memory_allocate(
		                           sizeof( uint16_t ) * utf16_name_size );

		if( utf16_name != NULL )
		{
			libpff_folder_get_utf16_name(
			 folder,
			 utf16_name,
			 utf16_name_size,
			 NULL );
			memory_free(
			 utf16_name );

			utf16_name = NULL;
		}
	}
	else if( result == -1 )
	{
		libpff_error_free(
		 &error );
	}
	if( libpff_folder_get_sub_folders(
	     folder,
	     &sub_item,
	     &error ) == 1 )
	{
		libpff_item_free(
		 &sub_item,
		 NULL );
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( libpff_folder_get_number_of_sub_folders(
	     folder,
	     &count,
	     &error ) == 1 )
	{
		for( index = 0;
		     index < count;
		     index++ )
		{
			if( libpff_folder_get_sub_folder(
			     folder,
			     index,
			     &sub_item,
			     &error ) == 1 )
			{
				if( ( libpff_folder_get_utf8_name_size(
				       sub_item,
				       &utf8_name_size,
				       NULL ) == 1 )
				 && ( utf8_name_size > 1 ) )
				{
					utf8_name = (uint8_t *) memory_allocate(
					                         utf8_name_size );

					if( utf8_name != NULL )
					{
						if( libpff_folder_get_utf8_name(
						     sub_item,
						     utf8_name,
						     utf8_name_size,
						     NULL ) == 1 )
						{
							if( libpff_folder_get_sub_folder_by_utf8_name(
							     folder,
							     utf8_name,
							     utf8_name_size - 1,
							     &lookup_item,
							     NULL ) == 1 )
							{
								libpff_item_free(
								 &lookup_item,
								 NULL );
							}
						}
						memory_free(
						 utf8_name );

						utf8_name = NULL;
					}
				}
				if( ( libpff_folder_get_utf16_name_size(
				       sub_item,
				       &utf16_name_size,
				       NULL ) == 1 )
				 && ( utf16_name_size > 1 ) )
				{
					utf16_name = (uint16_t *) memory_allocate(
					                           sizeof( uint16_t ) * utf16_name_size );

					if( utf16_name != NULL )
					{
						if( libpff_folder_get_utf16_name(
						     sub_item,
						     utf16_name,
						     utf16_name_size,
						     NULL ) == 1 )
						{
							if( libpff_folder_get_sub_folder_by_utf16_name(
							     folder,
							     utf16_name,
							     utf16_name_size - 1,
							     &lookup_item,
							     NULL ) == 1 )
							{
								libpff_item_free(
								 &lookup_item,
								 NULL );
							}
						}
						memory_free(
						 utf16_name );

						utf16_name = NULL;
					}
				}
				libpff_item_free(
				 &sub_item,
				 NULL );
			}
			else if( error != NULL )
			{
				libpff_error_free(
				 &error );
			}
		}
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( libpff_folder_get_sub_messages(
	     folder,
	     &sub_item,
	     &error ) == 1 )
	{
		libpff_item_free(
		 &sub_item,
		 NULL );
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( libpff_folder_get_number_of_sub_messages(
	     folder,
	     &count,
	     &error ) == 1 )
	{
		for( index = 0;
		     index < count;
		     index++ )
		{
			if( libpff_folder_get_sub_message(
			     folder,
			     index,
			     &sub_item,
			     &error ) == 1 )
			{
				if( ( libpff_message_get_entry_value_utf8_string_size(
				       sub_item,
				       LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
				       &utf8_name_size,
				       NULL ) == 1 )
				 && ( utf8_name_size > 1 ) )
				{
					utf8_name = (uint8_t *) memory_allocate(
					                         utf8_name_size );

					if( utf8_name != NULL )
					{
						if( libpff_message_get_entry_value_utf8_string(
						     sub_item,
						     LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
						     utf8_name,
						     utf8_name_size,
						     NULL ) == 1 )
						{
							if( libpff_folder_get_sub_message_by_utf8_name(
							     folder,
							     utf8_name,
							     utf8_name_size - 1,
							     &lookup_item,
							     NULL ) == 1 )
							{
								libpff_item_free(
								 &lookup_item,
								 NULL );
							}
						}
						memory_free(
						 utf8_name );

						utf8_name = NULL;
					}
				}
				if( ( libpff_message_get_entry_value_utf16_string_size(
				       sub_item,
				       LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
				       &utf16_name_size,
				       NULL ) == 1 )
				 && ( utf16_name_size > 1 ) )
				{
					utf16_name = (uint16_t *) memory_allocate(
					                           sizeof( uint16_t ) * utf16_name_size );

					if( utf16_name != NULL )
					{
						if( libpff_message_get_entry_value_utf16_string(
						     sub_item,
						     LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
						     utf16_name,
						     utf16_name_size,
						     NULL ) == 1 )
						{
							if( libpff_folder_get_sub_message_by_utf16_name(
							     folder,
							     utf16_name,
							     utf16_name_size - 1,
							     &lookup_item,
							     NULL ) == 1 )
							{
								libpff_item_free(
								 &lookup_item,
								 NULL );
							}
						}
						memory_free(
						 utf16_name );

						utf16_name = NULL;
					}
				}
				libpff_item_free(
				 &sub_item,
				 NULL );
			}
			else if( error != NULL )
			{
				libpff_error_free(
				 &error );
			}
		}
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( libpff_folder_get_sub_associated_contents(
	     folder,
	     &sub_item,
	     &error ) == 1 )
	{
		libpff_item_free(
		 &sub_item,
		 NULL );
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( libpff_folder_get_number_of_sub_associated_contents(
	     folder,
	     &count,
	     &error ) == 1 )
	{
		for( index = 0;
		     index < count;
		     index++ )
		{
			if( libpff_folder_get_sub_associated_content(
			     folder,
			     index,
			     &sub_item,
			     &error ) == 1 )
			{
				libpff_item_free(
				 &sub_item,
				 NULL );
			}
			else if( error != NULL )
			{
				libpff_error_free(
				 &error );
			}
		}
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( libpff_folder_get_unknowns(
	     folder,
	     &sub_item,
	     &error ) == 1 )
	{
		libpff_item_free(
		 &sub_item,
		 NULL );
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( lookup_item != NULL )
	{
		libpff_item_free(
		 &lookup_item,
		 NULL );
	}
	if( sub_item != NULL )
	{
		libpff_item_free(
		 &sub_item,
		 NULL );
	}
	if( utf16_name != NULL )
	{
		memory_free(
		 utf16_name );
	}
	if( utf8_name != NULL )
	{
		memory_free(
		 utf8_name );
	}
	return( -1 );
}

/* Exercises message-specific APIs on a message item
 * Returns 1 if successful or -1 on error
 */
int pff_test_read_message(
     libpff_item_t *message )
{
	libpff_error_t *error     = NULL;
	libpff_item_t *attachment = NULL;
	libpff_item_t *sub_item   = NULL;
	uint16_t *utf16_string    = NULL;
	uint8_t *body             = NULL;
	uint8_t *utf8_string      = NULL;
	size_t body_size          = 0;
	size_t string_size        = 0;
	uint64_t filetime         = 0;
	int attachment_index      = 0;
	int number_of_attachments = 0;
	int result                = 0;

	if( ( libpff_message_get_entry_value_utf8_string_size(
	       message,
	       LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	       &string_size,
	       NULL ) == 1 )
	 && ( string_size > 0 ) )
	{
		utf8_string = (uint8_t *) memory_allocate(
		                           string_size );

		if( utf8_string != NULL )
		{
			libpff_message_get_entry_value_utf8_string(
			 message,
			 LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
			 utf8_string,
			 string_size,
			 NULL );
			memory_free(
			 utf8_string );

			utf8_string = NULL;
		}
	}
	if( ( libpff_message_get_entry_value_utf16_string_size(
	       message,
	       LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
	       &string_size,
	       NULL ) == 1 )
	 && ( string_size > 0 ) )
	{
		utf16_string = (uint16_t *) memory_allocate(
		                             sizeof( uint16_t ) * string_size );

		if( utf16_string != NULL )
		{
			libpff_message_get_entry_value_utf16_string(
			 message,
			 LIBPFF_ENTRY_TYPE_MESSAGE_SUBJECT,
			 utf16_string,
			 string_size,
			 NULL );
			memory_free(
			 utf16_string );

			utf16_string = NULL;
		}
	}
	libpff_message_get_client_submit_time(
	 message,
	 &filetime,
	 NULL );
	libpff_message_get_delivery_time(
	 message,
	 &filetime,
	 NULL );
	libpff_message_get_creation_time(
	 message,
	 &filetime,
	 NULL );
	libpff_message_get_modification_time(
	 message,
	 &filetime,
	 NULL );

	if( ( libpff_message_get_plain_text_body_size(
	       message,
	       &body_size,
	       NULL ) == 1 )
	 && ( body_size > 0 ) )
	{
		body = (uint8_t *) memory_allocate(
		                    body_size );

		if( body != NULL )
		{
			libpff_message_get_plain_text_body(
			 message,
			 body,
			 body_size,
			 NULL );
			memory_free(
			 body );

			body = NULL;
		}
	}
	if( ( libpff_message_get_rtf_body_size(
	       message,
	       &body_size,
	       NULL ) == 1 )
	 && ( body_size > 0 ) )
	{
		body = (uint8_t *) memory_allocate(
		                    body_size );

		if( body != NULL )
		{
			libpff_message_get_rtf_body(
			 message,
			 body,
			 body_size,
			 NULL );
			memory_free(
			 body );

			body = NULL;
		}
	}
	if( ( libpff_message_get_html_body_size(
	       message,
	       &body_size,
	       NULL ) == 1 )
	 && ( body_size > 0 ) )
	{
		body = (uint8_t *) memory_allocate(
		                    body_size );

		if( body != NULL )
		{
			libpff_message_get_html_body(
			 message,
			 body,
			 body_size,
			 NULL );
			memory_free(
			 body );

			body = NULL;
		}
	}
	if( libpff_message_get_recipients(
	     message,
	     &sub_item,
	     &error ) == 1 )
	{
		libpff_item_free(
		 &sub_item,
		 NULL );
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( libpff_message_get_attachments(
	     message,
	     &sub_item,
	     &error ) == 1 )
	{
		libpff_item_free(
		 &sub_item,
		 NULL );
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	result = libpff_message_get_number_of_attachments(
	          message,
	          &number_of_attachments,
	          &error );

	if( result == 1 )
	{
		for( attachment_index = 0;
		     attachment_index < number_of_attachments;
		     attachment_index++ )
		{
			if( libpff_message_get_attachment(
			     message,
			     attachment_index,
			     &attachment,
			     &error ) == 1 )
			{
				pff_test_read_attachment(
				 attachment );

				libpff_item_free(
				 &attachment,
				 NULL );
			}
			else if( error != NULL )
			{
				libpff_error_free(
				 &error );
			}
		}
	}
	else if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	return( 1 );
}

int pff_test_read_items(
     libpff_item_t *item )
{
	libpff_error_t *error               = NULL;
	libpff_item_t *lookup_sub_item      = NULL;
	libpff_item_t *sub_item             = NULL;
	libpff_record_entry_t *record_entry = NULL;
	libpff_record_set_t *record_set     = NULL;
	uint32_t item_identifier            = 0;
	uint32_t number_of_entries          = 0;
	uint32_t sub_item_identifier        = 0;
	uint8_t item_type                   = 0;
	int entry_index                     = 0;
	int number_of_record_entries        = 0;
	int number_of_record_sets           = 0;
	int number_of_sub_items             = 0;
	int record_set_index                = 0;
	int result                          = 0;
	int sub_item_index                  = 0;

	result = libpff_item_get_identifier(
	          item,
	          &item_identifier,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_item_get_type(
	          item,
	          &item_type,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_item_get_number_of_entries(
	          item,
	          &number_of_entries,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_item_get_number_of_record_sets(
	          item,
	          &number_of_record_sets,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( record_set_index = 0;
	     record_set_index < number_of_record_sets;
	     record_set_index++ )
	{
		result = libpff_item_get_record_set_by_index(
		          item,
		          record_set_index,
		          &record_set,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NOT_NULL(
		 "record_set",
		 record_set );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libpff_record_set_get_number_of_entries(
		          record_set,
		          &number_of_record_entries,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		for( entry_index = 0;
		     entry_index < number_of_record_entries;
		     entry_index++ )
		{
			result = libpff_record_set_get_entry_by_index(
			          record_set,
			          entry_index,
			          &record_entry,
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

			result = pff_test_read_record_entry(
			          record_entry );

			PFF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libpff_record_entry_free(
			          &record_entry,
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
		}
		result = libpff_record_set_get_entry_by_type(
		          record_set,
		          LIBPFF_ENTRY_TYPE_DISPLAY_NAME,
		          0,
		          &record_entry,
		          LIBPFF_ENTRY_VALUE_FLAG_MATCH_ANY_VALUE_TYPE,
		          &error );

		PFF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		if( result != 0 )
		{
			libpff_record_entry_free(
			 &record_entry,
			 NULL );
		}
		result = libpff_record_set_free(
		          &record_set,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "record_set",
		 record_set );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( item_type == LIBPFF_ITEM_TYPE_FOLDER )
	{
		result = pff_test_read_folder(
		          item );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	else if( item_type == LIBPFF_ITEM_TYPE_ATTACHMENT )
	{
		result = pff_test_read_attachment(
		          item );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	else if( ( item_type != LIBPFF_ITEM_TYPE_ATTACHMENTS )
	      && ( item_type != LIBPFF_ITEM_TYPE_RECIPIENTS )
	      && ( item_type != LIBPFF_ITEM_TYPE_SUB_ASSOCIATED_CONTENTS )
	      && ( item_type != LIBPFF_ITEM_TYPE_SUB_FOLDERS )
	      && ( item_type != LIBPFF_ITEM_TYPE_SUB_MESSAGES )
	      && ( item_type != LIBPFF_ITEM_TYPE_UNDEFINED ) )
	{
		result = pff_test_read_message(
		          item );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = libpff_item_get_number_of_sub_items(
	          item,
	          &number_of_sub_items,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( sub_item_index = 0;
	     sub_item_index < number_of_sub_items;
	     sub_item_index++ )
	{
		result = libpff_item_get_sub_item(
		          item,
		          sub_item_index,
		          &sub_item,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NOT_NULL(
		 "sub_item",
		 sub_item );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( libpff_item_get_identifier(
		     sub_item,
		     &sub_item_identifier,
		     NULL ) == 1 )
		{
			if( libpff_item_get_sub_item_by_identifier(
			     item,
			     sub_item_identifier,
			     &lookup_sub_item,
			     NULL ) == 1 )
			{
				libpff_item_free(
				 &lookup_sub_item,
				 NULL );
			}
		}
		result = pff_test_read_items(
		          sub_item );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libpff_item_free(
		          &sub_item,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "sub_item",
		 sub_item );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libpff_error_free(
		 &error );
	}
	if( lookup_sub_item != NULL )
	{
		libpff_item_free(
		 &lookup_sub_item,
		 NULL );
	}
	if( sub_item != NULL )
	{
		libpff_item_free(
		 &sub_item,
		 NULL );
	}
	if( record_entry != NULL )
	{
		libpff_record_entry_free(
		 &record_entry,
		 NULL );
	}
	if( record_set != NULL )
	{
		libpff_record_set_free(
		 &record_set,
		 NULL );
	}
	return( -1 );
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
	libpff_error_t *error             = NULL;
	libpff_file_t *file               = NULL;
	libpff_item_t *item               = NULL;
	libpff_item_t *lookup_item        = NULL;
	system_character_t *source        = NULL;
	off64_t block_offset              = 0;
	size64_t block_size               = 0;
	uint32_t item_identifier          = 0;
	int block_index                   = 0;
	int block_type_index              = 0;
	int item_index                    = 0;
	int number_of_orphan_items        = 0;
	int number_of_recovered_items     = 0;
	int number_of_unallocated_blocks  = 0;
	int result                        = 0;
	int unallocated_block_types[ 2 ]  = {
		LIBPFF_UNALLOCATED_BLOCK_TYPE_PAGE,
		LIBPFF_UNALLOCATED_BLOCK_TYPE_DATA };

	if( argc < 2 )
	{
		fprintf(
		 stderr,
		 "Missing filename.\n" );

		return( EXIT_FAILURE );
	}
	source = argv[ 1 ];

	result = libpff_file_initialize(
	          &file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Exercise message store, name-to-id map, and root item getters
	 */
	result = libpff_file_get_message_store(
	          file,
	          &item,
	          &error );

	PFF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( result != 0 )
	{
		libpff_item_free(
		 &item,
		 NULL );
	}
	result = libpff_file_get_name_to_id_map(
	          file,
	          &item,
	          &error );

	PFF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( result != 0 )
	{
		libpff_item_free(
		 &item,
		 NULL );
	}
	result = libpff_file_get_root_item(
	          file,
	          &item,
	          &error );

	PFF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( result != 0 )
	{
		libpff_item_free(
		 &item,
		 NULL );
	}
	result = libpff_file_get_root_folder(
	          file,
	          &item,
	          &error );

	PFF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result != 0 )
	{
		PFF_TEST_ASSERT_IS_NOT_NULL(
		 "item",
		 item );

		if( libpff_item_get_identifier(
		     item,
		     &item_identifier,
		     NULL ) == 1 )
		{
			if( libpff_file_get_item_by_identifier(
			     file,
			     item_identifier,
			     &lookup_item,
			     NULL ) == 1 )
			{
				libpff_item_free(
				 &lookup_item,
				 NULL );
			}
		}
		result = pff_test_read_items(
		          item );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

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
	}
	/* Exercise unallocated blocks getters
	 */
	for( block_type_index = 0;
	     block_type_index < 2;
	     block_type_index++ )
	{
		result = libpff_file_get_number_of_unallocated_blocks(
		          file,
		          unallocated_block_types[ block_type_index ],
		          &number_of_unallocated_blocks,
		          &error );

		PFF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		PFF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		for( block_index = 0;
		     block_index < number_of_unallocated_blocks;
		     block_index++ )
		{
			result = libpff_file_get_unallocated_block(
			          file,
			          unallocated_block_types[ block_type_index ],
			          block_index,
			          &block_offset,
			          &block_size,
			          &error );

			PFF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			PFF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}
	result = libpff_file_recover_items(
	          file,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Re-open file to test recovery ignoring allocation data and scanning fragments
	 */
	result = libpff_file_close(
	          file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_file_recover_items(
	          file,
	          LIBPFF_RECOVERY_FLAG_IGNORE_ALLOCATION_DATA | LIBPFF_RECOVERY_FLAG_SCAN_FOR_FRAGMENTS,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_file_get_number_of_recovered_items(
	          file,
	          &number_of_recovered_items,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( item_index = 0;
	     item_index < number_of_recovered_items;
	     item_index++ )
	{
		if( libpff_file_get_recovered_item_by_index(
		     file,
		     item_index,
		     &item,
		     NULL ) == 1 )
		{
			libpff_item_free(
			 &item,
			 NULL );
		}
	}
	result = libpff_file_get_number_of_orphan_items(
	          file,
	          &number_of_orphan_items,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( item_index = 0;
	     item_index < number_of_orphan_items;
	     item_index++ )
	{
		if( libpff_file_get_orphan_item_by_index(
		     file,
		     item_index,
		     &item,
		     NULL ) == 1 )
		{
			libpff_item_free(
			 &item,
			 NULL );
		}
	}
	result = libpff_file_close(
	          file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libpff_file_free(
	          &file,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libpff_error_backtrace_fprint(
		 error,
		 stderr );
		libpff_error_free(
		 &error );
	}
	if( lookup_item != NULL )
	{
		libpff_item_free(
		 &lookup_item,
		 NULL );
	}
	if( item != NULL )
	{
		libpff_item_free(
		 &item,
		 NULL );
	}
	if( file != NULL )
	{
		libpff_file_free(
		 &file,
		 NULL );
	}
	return( EXIT_FAILURE );
}

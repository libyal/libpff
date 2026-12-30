/*
 * Library recover functions test program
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

#include "pff_test_libbfio.h"
#include "pff_test_libcdata.h"
#include "pff_test_libcerror.h"
#include "pff_test_libcnotify.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

#include "../libpff/libpff_checksum.h"
#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_descriptors_index.h"
#include "../libpff/libpff_index_value.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_item_descriptor.h"
#include "../libpff/libpff_item_tree.h"
#include "../libpff/libpff_offsets_index.h"
#include "../libpff/libpff_recover.h"
#include "../libpff/pff_block.h"
#include "../libpff/pff_index_node.h"

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

/* Tests the libpff_recover_items function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_items(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_items(
	          NULL,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_recover_analyze_descriptor_data_identifier function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_analyze_descriptor_data_identifier(
     void )
{
	libcerror_error_t *error            = NULL;
	int data_identifier_value_index     = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_analyze_descriptor_data_identifier(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &data_identifier_value_index,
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

/* Tests the libpff_recover_analyze_descriptor_local_descriptors_identifier function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_analyze_descriptor_local_descriptors_identifier(
     void )
{
	libcerror_error_t *error                     = NULL;
	int local_descriptors_identifier_value_index = 0;
	int result                                   = 0;

	/* Test error cases
	 */
	result = libpff_recover_analyze_descriptor_local_descriptors_identifier(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &local_descriptors_identifier_value_index,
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

/* Tests the libpff_recover_analyze_data_block_back_pointer function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_analyze_data_block_back_pointer(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_analyze_data_block_back_pointer(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_recover_analyze_descriptors_index_value function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_analyze_descriptors_index_value(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_analyze_descriptors_index_value(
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

/* Tests the libpff_recover_check_descriptors_index_for_recovered_value function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_check_descriptors_index_for_recovered_value(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_check_descriptors_index_for_recovered_value(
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

/* Tests the libpff_recover_descriptors_index_values function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_descriptors_index_values(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_descriptors_index_values(
	          NULL,
	          NULL,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_recover_analyze_offsets_index_value function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_analyze_offsets_index_value(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_analyze_offsets_index_value(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_recover_check_offsets_index_for_recovered_value function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_check_offsets_index_for_recovered_value(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_check_offsets_index_for_recovered_value(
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

/* Tests the libpff_recover_analyze_offsets_index_node function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_analyze_offsets_index_node(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_analyze_offsets_index_node(
	          NULL,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_recover_data_blocks function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_data_blocks(
     void )
{
	uint8_t test_data[ 1024 ];

	libbfio_handle_t *file_io_handle                   = NULL;
	libcdata_range_list_t *unallocated_data_block_list = NULL;
	libcdata_range_list_t *unallocated_page_block_list = NULL;
	libcerror_error_t *error                           = NULL;
	libpff_descriptors_index_t *descriptors_index      = NULL;
	libpff_io_handle_t *io_handle                      = NULL;
	libpff_offsets_index_t *offsets_index              = NULL;
	int result                                         = 0;

	/* Test error cases
	 */
	result = libpff_recover_data_blocks(
	          NULL,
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

	/* Initialize test objects
	 */
	if( memory_set(
	     test_data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	result = libpff_io_handle_initialize(
	          &io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          test_data,
	          1024,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_descriptors_index_initialize(
	          &descriptors_index,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_offsets_index_initialize(
	          &offsets_index,
	          0,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_range_list_initialize(
	          &unallocated_data_block_list,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_range_list_initialize(
	          &unallocated_page_block_list,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Unsupported file type
	 */
	io_handle->file_type = 0xff;

	result = libpff_recover_data_blocks(
	          io_handle,
	          file_io_handle,
	          descriptors_index,
	          offsets_index,
	          unallocated_data_block_list,
	          unallocated_page_block_list,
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

	/* Unsupported recovery flags
	 */
	io_handle->file_type = LIBPFF_FILE_TYPE_64BIT;

	result = libpff_recover_data_blocks(
	          io_handle,
	          file_io_handle,
	          descriptors_index,
	          offsets_index,
	          unallocated_data_block_list,
	          unallocated_page_block_list,
	          0xff,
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

	/* Regression test: header file_size vastly exceeds actual BFIO size
	 * with LIBPFF_RECOVERY_FLAG_IGNORE_ALLOCATION_DATA (must clamp and finish immediately)
	 */
	io_handle->file_type = LIBPFF_FILE_TYPE_64BIT;
	io_handle->file_size = (size64_t) 0x7fffffff0000ULL;

	result = libpff_recover_data_blocks(
	          io_handle,
	          file_io_handle,
	          descriptors_index,
	          offsets_index,
	          unallocated_data_block_list,
	          unallocated_page_block_list,
	          LIBPFF_RECOVERY_FLAG_IGNORE_ALLOCATION_DATA,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with SCAN_FOR_FRAGMENTS as well
	 */
	result = libpff_recover_data_blocks(
	          io_handle,
	          file_io_handle,
	          descriptors_index,
	          offsets_index,
	          unallocated_data_block_list,
	          unallocated_page_block_list,
	          LIBPFF_RECOVERY_FLAG_IGNORE_ALLOCATION_DATA | LIBPFF_RECOVERY_FLAG_SCAN_FOR_FRAGMENTS,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test 64-bit 4k page file type with unallocated ranges exceeding actual file size
	 */
	io_handle->file_type = LIBPFF_FILE_TYPE_64BIT_4K_PAGE;

	result = libcdata_range_list_insert_range(
	          unallocated_data_block_list,
	          0,
	          1024 * 1024,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_recover_data_blocks(
	          io_handle,
	          file_io_handle,
	          descriptors_index,
	          offsets_index,
	          unallocated_data_block_list,
	          unallocated_page_block_list,
	          0,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	libcdata_range_list_free(
	 &unallocated_page_block_list,
	 NULL,
	 NULL );
	libcdata_range_list_free(
	 &unallocated_data_block_list,
	 NULL,
	 NULL );
	libpff_offsets_index_free(
	 &offsets_index,
	 NULL );
	libpff_descriptors_index_free(
	 &descriptors_index,
	 NULL );
	libbfio_handle_close(
	 file_io_handle,
	 NULL );
	libbfio_handle_free(
	 &file_io_handle,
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
	if( unallocated_page_block_list != NULL )
	{
		libcdata_range_list_free(
		 &unallocated_page_block_list,
		 NULL,
		 NULL );
	}
	if( unallocated_data_block_list != NULL )
	{
		libcdata_range_list_free(
		 &unallocated_data_block_list,
		 NULL,
		 NULL );
	}
	if( offsets_index != NULL )
	{
		libpff_offsets_index_free(
		 &offsets_index,
		 NULL );
	}
	if( descriptors_index != NULL )
	{
		libpff_descriptors_index_free(
		 &descriptors_index,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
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

/* Tests the libpff_recover_index_values function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_index_values(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_index_values(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libpff_recover_index_value_read_data function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_index_value_read_data(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *data                       = (uint8_t *) "data";
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_index_value_read_data(
	          NULL,
	          NULL,
	          0,
	          &( data[ 0 ] ),
	          4,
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

/* Tests the libpff_recover_analyze_data_block function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_analyze_data_block(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_analyze_data_block(
	          NULL,
	          NULL,
	          0,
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

/* Tests the libpff_recover_analyze_local_descriptors function
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_analyze_local_descriptors(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libpff_recover_analyze_local_descriptors(
	          NULL,
	          NULL,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Helper to write a valid 32-bit or 64-bit data block with footer and CRC-32
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_write_data_block(
     uint8_t *buffer,
     size_t offset,
     const uint8_t *payload,
     uint16_t payload_size,
     uint64_t back_pointer,
     uint8_t file_type )
{
	libcerror_error_t *error = NULL;
	size_t aligned_size      = 0;
	size_t footer_offset     = 0;
	size_t footer_size       = 0;
	uint32_t checksum        = 0;
	uint32_t sig_val         = 0;
	uint16_t signature       = 0;
	int result               = 0;

	footer_size  = ( file_type == LIBPFF_FILE_TYPE_32BIT ) ? 12 : 16;
	aligned_size = ( ( (size_t) payload_size + footer_size + 63 ) / 64 ) * 64;

	if( memory_set(
	     &( buffer[ offset ] ),
	     0,
	     aligned_size ) == NULL )
	{
		return( 0 );
	}
	if( ( payload != NULL )
	 && ( payload_size > 0 ) )
	{
		if( memory_copy(
		     &( buffer[ offset ] ),
		     payload,
		     payload_size ) == NULL )
		{
			return( 0 );
		}
	}
	result = libpff_checksum_calculate_weak_crc32(
	          &checksum,
	          &( buffer[ offset ] ),
	          payload_size,
	          0,
	          &error );

	if( result != 1 )
	{
		libcerror_error_free(
		 &error );

		return( 0 );
	}
	sig_val   = (uint32_t) ( ( (uint32_t) offset ) ^ ( (uint32_t) back_pointer ) );
	signature = (uint16_t) ( ( sig_val >> 16 ) ^ ( sig_val & 0xffffUL ) );

	footer_offset = offset + aligned_size - footer_size;

	if( file_type == LIBPFF_FILE_TYPE_32BIT )
	{
		byte_stream_copy_from_uint16_little_endian(
		 &( buffer[ footer_offset ] ),
		 payload_size );

		byte_stream_copy_from_uint16_little_endian(
		 &( buffer[ footer_offset + 2 ] ),
		 signature );

		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ footer_offset + 4 ] ),
		 (uint32_t) back_pointer );

		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ footer_offset + 8 ] ),
		 checksum );
	}
	else
	{
		byte_stream_copy_from_uint16_little_endian(
		 &( buffer[ footer_offset ] ),
		 payload_size );

		byte_stream_copy_from_uint16_little_endian(
		 &( buffer[ footer_offset + 2 ] ),
		 signature );

		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ footer_offset + 4 ] ),
		 checksum );

		byte_stream_copy_from_uint64_little_endian(
		 &( buffer[ footer_offset + 8 ] ),
		 back_pointer );
	}
	return( 1 );
}

/* Helper to finalize a 512-byte 32-bit or 64-bit index node footer and CRC-32
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_write_index_node_footer(
     uint8_t *buffer,
     size_t offset,
     uint8_t number_of_entries,
     uint8_t maximum_number_of_entries,
     uint8_t entry_size,
     uint8_t level,
     uint8_t type,
     uint64_t back_pointer,
     uint8_t file_type )
{
	libcerror_error_t *error = NULL;
	uint32_t checksum        = 0;
	int result               = 0;

	if( file_type == LIBPFF_FILE_TYPE_32BIT )
	{
		buffer[ offset + 496 ] = number_of_entries;
		buffer[ offset + 497 ] = maximum_number_of_entries;
		buffer[ offset + 498 ] = entry_size;
		buffer[ offset + 499 ] = level;
		buffer[ offset + 500 ] = type;
		buffer[ offset + 501 ] = type;
		buffer[ offset + 502 ] = 0;
		buffer[ offset + 503 ] = 0;

		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ offset + 504 ] ),
		 (uint32_t) back_pointer );

		result = libpff_checksum_calculate_weak_crc32(
		          &checksum,
		          &( buffer[ offset ] ),
		          500,
		          0,
		          &error );

		if( result != 1 )
		{
			libcerror_error_free(
			 &error );

			return( 0 );
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ offset + 508 ] ),
		 checksum );
	}
	else
	{
		buffer[ offset + 488 ] = number_of_entries;
		buffer[ offset + 489 ] = maximum_number_of_entries;
		buffer[ offset + 490 ] = entry_size;
		buffer[ offset + 491 ] = level;
		buffer[ offset + 496 ] = type;
		buffer[ offset + 497 ] = type;
		buffer[ offset + 498 ] = 0;
		buffer[ offset + 499 ] = 0;

		result = libpff_checksum_calculate_weak_crc32(
		          &checksum,
		          &( buffer[ offset ] ),
		          496,
		          0,
		          &error );

		if( result != 1 )
		{
			libcerror_error_free(
			 &error );

			return( 0 );
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ offset + 500 ] ),
		 checksum );

		byte_stream_copy_from_uint64_little_endian(
		 &( buffer[ offset + 504 ] ),
		 back_pointer );
	}
	return( 1 );
}

/* Comprehensive synthetic test exercising all libpff_recover_* functions
 * Returns 1 if successful or 0 if not
 */
int pff_test_recover_comprehensive(
     void )
{
	uint8_t img64[ 8192 ];
	uint8_t img32[ 4096 ];
	uint8_t ld_leaf64[ 32 ];
	uint8_t ld_leaf64_empty_id[ 32 ];
	uint8_t ld_leaf64_empty_data[ 32 ];
	uint8_t ld_branch64[ 24 ];
	uint8_t ld_branch64_empty[ 24 ];
	uint8_t ld_leaf32[ 16 ];
	uint8_t ld_branch32[ 12 ];
	uint8_t payload[ 32 ];
	uint8_t entry_buf[ 32 ];

	FILE *notify_stream                            = NULL;
	libbfio_handle_t *bfio64                       = NULL;
	libbfio_handle_t *bfio32                       = NULL;
	libcdata_list_t *recovered_list                = NULL;
	libcdata_range_list_t *unalloc_data            = NULL;
	libcdata_range_list_t *unalloc_page            = NULL;
	libcerror_error_t *error                       = NULL;
	libpff_descriptors_index_t *desc_index64       = NULL;
	libpff_descriptors_index_t *desc_index32       = NULL;
	libpff_index_value_t *idx_val                  = NULL;
	libpff_index_value_t *desc_val                 = NULL;
	libpff_io_handle_t *io64                       = NULL;
	libpff_io_handle_t *io32                       = NULL;
	libpff_offsets_index_t *off_index64            = NULL;
	libpff_offsets_index_t *off_index32            = NULL;
	int idx_result                                 = 0;
	int result                                     = 0;

#if defined( HAVE_PFF_TEST_MEMORY )
	int test_number                                = 0;
#endif

	/* Redirect verbose debug output to a temporary stream
	 */
	notify_stream = tmpfile();

	if( notify_stream != NULL )
	{
		libcnotify_stream_set(
		 notify_stream,
		 NULL );
		libcnotify_verbose_set(
		 1 );
	}
	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  img64,
	  0,
	  sizeof( img64 ) ) );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  img32,
	  0,
	  sizeof( img32 ) ) );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  payload,
	  0x41,
	  sizeof( payload ) ) );

	/* Build synthetic 64-bit PST image:
	 * 0x0200: data block (id=0x104, size=32)
	 * 0x0240: local descriptors leaf (id=0x106, 1 valid entry: id=0x10, data=0x104, ld=0)
	 * 0x0280: local descriptors branch (id=0x10a, 1 entry -> sub_node=0x106)
	 * 0x02c0: local descriptors leaf with empty id (id=0x10e)
	 * 0x0300: local descriptors leaf with empty data id (id=0x112)
	 * 0x0340: local descriptors branch with empty sub_node id (id=0x116)
	 * 0x0400: offsets index leaf node (bp=0x2000, 0 active entries, 2 deleted entries)
	 * 0x0600: offsets index branch node (bp=0x2001, 1 active entry -> 0x0400)
	 * 0x0800: descriptors index leaf node (bp=0x3000, 0 active entries, 2 deleted entries)
	 * 0x0a00: descriptors index branch node (bp=0x3001, 1 active entry -> 0x0800)
	 * 0x0c00: unallocated page containing recoverable offsets index leaf
	 * 0x0e00: unallocated page containing recoverable descriptors index leaf
	 */
	result = pff_test_recover_write_data_block(
	          img64,
	          0x0200,
	          payload,
	          32,
	          0x104,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  ld_leaf64,
	  0,
	  sizeof( ld_leaf64 ) ) );

	ld_leaf64[ 0 ] = 0x02;
	ld_leaf64[ 1 ] = 0x00;
	byte_stream_copy_from_uint16_little_endian( &( ld_leaf64[ 2 ] ), 1 );
	byte_stream_copy_from_uint64_little_endian( &( ld_leaf64[ 8 ] ), (uint64_t) 0x10 );
	byte_stream_copy_from_uint64_little_endian( &( ld_leaf64[ 16 ] ), (uint64_t) 0x104 );
	byte_stream_copy_from_uint64_little_endian( &( ld_leaf64[ 24 ] ), (uint64_t) 0 );

	result = pff_test_recover_write_data_block(
	          img64,
	          0x0240,
	          ld_leaf64,
	          32,
	          0x106,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  ld_branch64,
	  0,
	  sizeof( ld_branch64 ) ) );

	ld_branch64[ 0 ] = 0x02;
	ld_branch64[ 1 ] = 0x01;
	byte_stream_copy_from_uint16_little_endian( &( ld_branch64[ 2 ] ), 1 );
	byte_stream_copy_from_uint64_little_endian( &( ld_branch64[ 8 ] ), (uint64_t) 0x10 );
	byte_stream_copy_from_uint64_little_endian( &( ld_branch64[ 16 ] ), (uint64_t) 0x106 );

	result = pff_test_recover_write_data_block(
	          img64,
	          0x0280,
	          ld_branch64,
	          24,
	          0x10a,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  ld_leaf64_empty_id,
	  0,
	  sizeof( ld_leaf64_empty_id ) ) );

	ld_leaf64_empty_id[ 0 ] = 0x02;
	ld_leaf64_empty_id[ 1 ] = 0x00;
	byte_stream_copy_from_uint16_little_endian( &( ld_leaf64_empty_id[ 2 ] ), 1 );

	result = pff_test_recover_write_data_block(
	          img64,
	          0x02c0,
	          ld_leaf64_empty_id,
	          32,
	          0x10e,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  ld_leaf64_empty_data,
	  0,
	  sizeof( ld_leaf64_empty_data ) ) );

	ld_leaf64_empty_data[ 0 ] = 0x02;
	ld_leaf64_empty_data[ 1 ] = 0x00;
	byte_stream_copy_from_uint16_little_endian( &( ld_leaf64_empty_data[ 2 ] ), 1 );
	byte_stream_copy_from_uint64_little_endian( &( ld_leaf64_empty_data[ 8 ] ), (uint64_t) 0x10 );

	result = pff_test_recover_write_data_block(
	          img64,
	          0x0300,
	          ld_leaf64_empty_data,
	          32,
	          0x112,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  ld_branch64_empty,
	  0,
	  sizeof( ld_branch64_empty ) ) );

	ld_branch64_empty[ 0 ] = 0x02;
	ld_branch64_empty[ 1 ] = 0x01;
	byte_stream_copy_from_uint16_little_endian( &( ld_branch64_empty[ 2 ] ), 1 );
	byte_stream_copy_from_uint64_little_endian( &( ld_branch64_empty[ 8 ] ), (uint64_t) 0x10 );

	result = pff_test_recover_write_data_block(
	          img64,
	          0x0340,
	          ld_branch64_empty,
	          24,
	          0x116,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Offsets index leaf at 0x0400 (0 active, deleted entry 0 = valid block 0x104 at 0x0200, deleted entry 1 = invalid 0)
	 */
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0400 ] ), (uint64_t) 0x104 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0408 ] ), (uint64_t) 0x0200 );
	byte_stream_copy_from_uint16_little_endian( &( img64[ 0x0410 ] ), 32 );
	byte_stream_copy_from_uint16_little_endian( &( img64[ 0x0412 ] ), 2 );

	result = pff_test_recover_write_index_node_footer(
	          img64,
	          0x0400,
	          0,
	          2,
	          24,
	          0,
	          LIBPFF_INDEX_TYPE_OFFSET,
	          0x2000,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Offsets index branch at 0x0600 -> leaf 0x0400
	 */
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0600 ] ), (uint64_t) 0x104 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0608 ] ), (uint64_t) 0x2000 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0610 ] ), (uint64_t) 0x0400 );

	result = pff_test_recover_write_index_node_footer(
	          img64,
	          0x0600,
	          1,
	          20,
	          24,
	          1,
	          LIBPFF_INDEX_TYPE_OFFSET,
	          0x2001,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Descriptors index leaf at 0x0800 (0 active, deleted entry 0 = valid item 0x200024 with data=0x104, ld=0x10a)
	 */
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0800 ] ), (uint64_t) 0x200024 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0808 ] ), (uint64_t) 0x104 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0810 ] ), (uint64_t) 0x10a );
	byte_stream_copy_from_uint32_little_endian( &( img64[ 0x0818 ] ), 0x200022 );

	result = pff_test_recover_write_index_node_footer(
	          img64,
	          0x0800,
	          0,
	          2,
	          32,
	          0,
	          LIBPFF_INDEX_TYPE_DESCRIPTOR,
	          0x3000,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Descriptors index branch at 0x0a00 -> leaf 0x0800
	 */
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0a00 ] ), (uint64_t) 0x200024 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0a08 ] ), (uint64_t) 0x3000 );
	byte_stream_copy_from_uint64_little_endian( &( img64[ 0x0a10 ] ), (uint64_t) 0x0800 );

	result = pff_test_recover_write_index_node_footer(
	          img64,
	          0x0a00,
	          1,
	          20,
	          24,
	          1,
	          LIBPFF_INDEX_TYPE_DESCRIPTOR,
	          0x3001,
	          LIBPFF_FILE_TYPE_64BIT );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Copy leaf nodes to 0x0c00 and 0x0e00 for unallocated page scanning
	 */
	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_copy",
	 memory_copy(
	  &( img64[ 0x0c00 ] ),
	  &( img64[ 0x0400 ] ),
	  512 ) );

	PFF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_copy",
	 memory_copy(
	  &( img64[ 0x0e00 ] ),
	  &( img64[ 0x0800 ] ),
	  512 ) );

	/* Initialize 64-bit IO handle, memory range bfio, indices
	 */
	result = libpff_io_handle_initialize(
	          &io64,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io64->file_type       = LIBPFF_FILE_TYPE_64BIT;
	io64->file_size       = sizeof( img64 );
	io64->encryption_type = LIBPFF_ENCRYPTION_TYPE_NONE;

	result = libbfio_memory_range_initialize(
	          &bfio64,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          bfio64,
	          img64,
	          sizeof( img64 ),
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          bfio64,
	          LIBBFIO_OPEN_READ,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_offsets_index_initialize(
	          &off_index64,
	          0x0600,
	          0x2001,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libpff_descriptors_index_initialize(
	          &desc_index64,
	          0x0a00,
	          0x3001,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Insert recovered offsets index values for our synthetic blocks (0x104, 0x106, 0x10a, 0x10e, 0x112, 0x116)
	 */
	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier  = 0x104;
	idx_val->file_offset = 0x0200;
	idx_val->data_size   = 32;
	result = libpff_offsets_index_insert_recovered_index_value( off_index64, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier  = 0x106;
	idx_val->file_offset = 0x0240;
	idx_val->data_size   = 32;
	result = libpff_offsets_index_insert_recovered_index_value( off_index64, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier  = 0x10a;
	idx_val->file_offset = 0x0280;
	idx_val->data_size   = 24;
	result = libpff_offsets_index_insert_recovered_index_value( off_index64, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier  = 0x10e;
	idx_val->file_offset = 0x02c0;
	idx_val->data_size   = 32;
	result = libpff_offsets_index_insert_recovered_index_value( off_index64, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier  = 0x112;
	idx_val->file_offset = 0x0300;
	idx_val->data_size   = 32;
	result = libpff_offsets_index_insert_recovered_index_value( off_index64, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier  = 0x116;
	idx_val->file_offset = 0x0340;
	idx_val->data_size   = 24;
	result = libpff_offsets_index_insert_recovered_index_value( off_index64, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	/* 1. Test libpff_recover_analyze_data_block (valid and unreadable)
	 */
	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier  = 0x104;
	idx_val->file_offset = 0x0200;
	idx_val->data_size   = 32;
	result = libpff_recover_analyze_data_block( io64, bfio64, 0x200024, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	idx_val->file_offset = 0x1ff0;
	idx_val->data_size   = 4096;
	result = libpff_recover_analyze_data_block( io64, bfio64, 0x200024, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	libpff_index_value_free( &idx_val, &error );

	/* 2. Test libpff_recover_analyze_local_descriptors (64-bit branch->leaf, leaf, empty id, empty data, empty sub, missing, depth error)
	 */
	result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x10a, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x106, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x10e, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x112, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x116, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x9999, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x104, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x10a, -1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x10a, 999, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* 3. Test libpff_recover_analyze_descriptor_data_identifier & local_descriptors_identifier
	 */
	result = libpff_index_value_initialize( &desc_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	desc_val->identifier                   = 0x200024;
	desc_val->data_identifier              = 0x104;
	desc_val->local_descriptors_identifier = 0x10a;

	result = libpff_recover_analyze_descriptor_data_identifier( io64, bfio64, off_index64, desc_val, &idx_result, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	desc_val->data_identifier = 0x9998;
	result = libpff_recover_analyze_descriptor_data_identifier( io64, bfio64, off_index64, desc_val, &idx_result, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	desc_val->data_identifier = 0x104;

	result = libpff_recover_analyze_descriptor_local_descriptors_identifier( io64, bfio64, off_index64, desc_val, &idx_result, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	desc_val->local_descriptors_identifier = 0;
	result = libpff_recover_analyze_descriptor_local_descriptors_identifier( io64, bfio64, off_index64, desc_val, &idx_result, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	desc_val->local_descriptors_identifier = 0x10e;
	result = libpff_recover_analyze_descriptor_local_descriptors_identifier( io64, bfio64, off_index64, desc_val, &idx_result, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	desc_val->local_descriptors_identifier = 0x9998;
	result = libpff_recover_analyze_descriptor_local_descriptors_identifier( io64, bfio64, off_index64, desc_val, &idx_result, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	/* 4. Test libpff_recover_analyze_data_block_back_pointer
	 */
	result = libpff_recover_analyze_data_block_back_pointer( off_index64, 0x104, 0x0200, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_analyze_data_block_back_pointer( off_index64, 0x104, 0x0999, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libpff_recover_analyze_data_block_back_pointer( off_index64, 0x9998, 0x0200, 32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	/* 5. Test libpff_recover_analyze_offsets_index_node & descriptors_index_values (branch->leaf, errors)
	 */
	result = libpff_recover_analyze_offsets_index_node( off_index64, io64, bfio64, 0x0600, 0x2001, 8192 - 16, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_analyze_offsets_index_node( off_index64, io64, bfio64, 0x0600, 0x9999, 8192 - 16, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_recover_analyze_offsets_index_node( off_index64, io64, bfio64, 0x0600, 0x2001, 8192 - 16, -1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_recover_descriptors_index_values( desc_index64, io64, bfio64, 0x0a00, 0x3001, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_descriptors_index_values( desc_index64, io64, bfio64, 0x0a00, 0x9999, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libpff_recover_descriptors_index_values( desc_index64, io64, bfio64, 0x0a00, 0x3001, -1, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* 6. Test libpff_recover_index_values & libpff_recover_data_blocks & libpff_recover_items
	 */
	result = libcdata_range_list_initialize( &unalloc_data, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_range_list_initialize( &unalloc_page, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libcdata_list_initialize( &recovered_list, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	libcdata_range_list_insert_range( unalloc_data, 0x0200, 0x0200, NULL, NULL, NULL, &error );
	libcdata_range_list_insert_range( unalloc_page, 0x0c00, 0x0400, NULL, NULL, NULL, &error );

	result = libpff_recover_index_values( io64, bfio64, desc_index64, off_index64, unalloc_data, 0x0c00, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_index_values( io64, bfio64, desc_index64, off_index64, unalloc_data, 0x0e00, LIBPFF_RECOVERY_FLAG_IGNORE_ALLOCATION_DATA, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_items( io64, bfio64, desc_index64, off_index64, unalloc_data, unalloc_page, recovered_list, LIBPFF_RECOVERY_FLAG_SCAN_FOR_FRAGMENTS, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	io64->abort = 1;
	result = libpff_recover_items( io64, bfio64, desc_index64, off_index64, unalloc_data, unalloc_page, recovered_list, 0, &error );
	libcerror_error_free( &error );
	io64->abort = 0;

	/* 7. Test libpff_recover_index_value_read_data across 32-bit, 64-bit, 64-bit-4k-page
	 */
	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( entry_buf, 0, sizeof( entry_buf ) ) );
	byte_stream_copy_from_uint64_little_endian( &( entry_buf[ 0 ] ), (uint64_t) 0x200024 );
	byte_stream_copy_from_uint64_little_endian( &( entry_buf[ 8 ] ), (uint64_t) 0x104 );
	byte_stream_copy_from_uint64_little_endian( &( entry_buf[ 16 ] ), (uint64_t) 0 );
	byte_stream_copy_from_uint32_little_endian( &( entry_buf[ 24 ] ), 0x200022 );

	result = libpff_recover_index_value_read_data( desc_val, io64, LIBPFF_INDEX_TYPE_DESCRIPTOR, entry_buf, 32, 8192, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	io64->file_type = LIBPFF_FILE_TYPE_64BIT_4K_PAGE;
	result = libpff_recover_index_value_read_data( desc_val, io64, LIBPFF_INDEX_TYPE_DESCRIPTOR, entry_buf, 32, 65536, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	byte_stream_copy_from_uint64_little_endian( &( entry_buf[ 0 ] ), (uint64_t) 0x104 );
	byte_stream_copy_from_uint64_little_endian( &( entry_buf[ 8 ] ), (uint64_t) 0x0200 );
	byte_stream_copy_from_uint16_little_endian( &( entry_buf[ 16 ] ), 32 );
	byte_stream_copy_from_uint16_little_endian( &( entry_buf[ 18 ] ), 2 );
	result = libpff_recover_index_value_read_data( desc_val, io64, LIBPFF_INDEX_TYPE_OFFSET, entry_buf, 24, 65536, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	io64->file_type = LIBPFF_FILE_TYPE_64BIT;

	/* 8. Test 32-bit paths (local descriptors branch->leaf, offsets index node, descriptors index values, data blocks)
	 */
	result = pff_test_recover_write_data_block( img32, 0x0200, payload, 32, 0x104, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( ld_leaf32, 0, sizeof( ld_leaf32 ) ) );
	ld_leaf32[ 0 ] = 0x02;
	ld_leaf32[ 1 ] = 0x00;
	byte_stream_copy_from_uint16_little_endian( &( ld_leaf32[ 2 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( ld_leaf32[ 4 ] ), 0x10 );
	byte_stream_copy_from_uint32_little_endian( &( ld_leaf32[ 8 ] ), 0x104 );
	byte_stream_copy_from_uint32_little_endian( &( ld_leaf32[ 12 ] ), 0 );
	result = pff_test_recover_write_data_block( img32, 0x0240, ld_leaf32, 16, 0x106, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	PFF_TEST_ASSERT_IS_NOT_NULL( "memory_set", memory_set( ld_branch32, 0, sizeof( ld_branch32 ) ) );
	ld_branch32[ 0 ] = 0x02;
	ld_branch32[ 1 ] = 0x01;
	byte_stream_copy_from_uint16_little_endian( &( ld_branch32[ 2 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( ld_branch32[ 4 ] ), 0x10 );
	byte_stream_copy_from_uint32_little_endian( &( ld_branch32[ 8 ] ), 0x106 );
	result = pff_test_recover_write_data_block( img32, 0x0280, ld_branch32, 12, 0x10a, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* 32-bit offsets leaf at 0x0400, branch at 0x0600
	 */
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0400 ] ), 0x104 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0404 ] ), 0x0200 );
	byte_stream_copy_from_uint16_little_endian( &( img32[ 0x0408 ] ), 32 );
	byte_stream_copy_from_uint16_little_endian( &( img32[ 0x040a ] ), 2 );
	result = pff_test_recover_write_index_node_footer( img32, 0x0400, 0, 2, 12, 0, LIBPFF_INDEX_TYPE_OFFSET, 0x2000, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0600 ] ), 0x104 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0604 ] ), 0x2000 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0608 ] ), 0x0400 );
	result = pff_test_recover_write_index_node_footer( img32, 0x0600, 1, 41, 12, 1, LIBPFF_INDEX_TYPE_OFFSET, 0x2001, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* 32-bit descriptors leaf at 0x0800, branch at 0x0a00
	 */
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0800 ] ), 0x200024 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0804 ] ), 0x104 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0808 ] ), 0x10a );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x080c ] ), 0x200022 );
	result = pff_test_recover_write_index_node_footer( img32, 0x0800, 0, 2, 16, 0, LIBPFF_INDEX_TYPE_DESCRIPTOR, 0x3000, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0a00 ] ), 0x200024 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0a04 ] ), 0x3000 );
	byte_stream_copy_from_uint32_little_endian( &( img32[ 0x0a08 ] ), 0x0800 );
	result = pff_test_recover_write_index_node_footer( img32, 0x0a00, 1, 41, 12, 1, LIBPFF_INDEX_TYPE_DESCRIPTOR, 0x3001, LIBPFF_FILE_TYPE_32BIT );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_io_handle_initialize( &io32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	io32->file_type       = LIBPFF_FILE_TYPE_32BIT;
	io32->file_size       = sizeof( img32 );
	io32->encryption_type = LIBPFF_ENCRYPTION_TYPE_NONE;

	result = libbfio_memory_range_initialize( &bfio32, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libbfio_memory_range_set( bfio32, img32, sizeof( img32 ), &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libbfio_handle_open( bfio32, LIBBFIO_OPEN_READ, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_offsets_index_initialize( &off_index32, 0x0600, 0x2001, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	result = libpff_descriptors_index_initialize( &desc_index32, 0x0a00, 0x3001, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier  = 0x106;
	idx_val->file_offset = 0x0240;
	idx_val->data_size   = 16;
	result = libpff_offsets_index_insert_recovered_index_value( off_index32, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_index_value_initialize( &idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val->identifier  = 0x10a;
	idx_val->file_offset = 0x0280;
	idx_val->data_size   = 12;
	result = libpff_offsets_index_insert_recovered_index_value( off_index32, idx_val, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	idx_val = NULL;

	result = libpff_recover_analyze_local_descriptors( io32, bfio32, off_index32, 0x10a, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_analyze_offsets_index_node( off_index32, io32, bfio32, 0x0600, 0x2001, 8192 - 12, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_descriptors_index_values( desc_index32, io32, bfio32, 0x0a00, 0x3001, 0, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_data_blocks( io32, bfio32, desc_index32, off_index32, unalloc_data, unalloc_page, LIBPFF_RECOVERY_FLAG_SCAN_FOR_FRAGMENTS, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_index_value_read_data( desc_val, io32, LIBPFF_INDEX_TYPE_DESCRIPTOR, &( img32[ 0x0800 ] ), 16, 8192, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libpff_recover_index_value_read_data( desc_val, io32, LIBPFF_INDEX_TYPE_OFFSET, &( img32[ 0x0400 ] ), 12, 8192, &error );
	PFF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Clean up verbose stream before OOM tests
	 */
	if( notify_stream != NULL )
	{
		libcnotify_verbose_set( 0 );
		libcnotify_stream_set( stderr, NULL );
		fclose( notify_stream );
		notify_stream = NULL;
	}
#if defined( HAVE_PFF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_recover_analyze_local_descriptors( io64, bfio64, off_index64, 0x10a, 0, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
		else
		{
			libcerror_error_free( &error );
		}
	}
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_recover_analyze_offsets_index_node( off_index64, io64, bfio64, 0x0600, 0x2001, 8192 - 16, 0, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
		else
		{
			libcerror_error_free( &error );
		}
	}
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_recover_descriptors_index_values( desc_index64, io64, bfio64, 0x0a00, 0x3001, 0, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
		else
		{
			libcerror_error_free( &error );
		}
	}
	for( test_number = 0;
	     test_number < 25;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_recover_items( io64, bfio64, desc_index64, off_index64, unalloc_data, unalloc_page, recovered_list, LIBPFF_RECOVERY_FLAG_SCAN_FOR_FRAGMENTS, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
		else
		{
			libcerror_error_free( &error );
		}
	}
	for( test_number = 0;
	     test_number < 5;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_recover_analyze_data_block_back_pointer( off_index64, 0x104, 0x0200, 32, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
		else
		{
			libcerror_error_free( &error );
		}
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		desc_val->identifier                   = 0x200024;
		desc_val->data_identifier              = 0x104;
		desc_val->local_descriptors_identifier = 0x10a;
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_recover_analyze_descriptor_data_identifier( io64, bfio64, off_index64, desc_val, &idx_result, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
		else
		{
			libcerror_error_free( &error );
		}
	}
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		pff_test_malloc_attempts_before_fail = test_number;
		result = libpff_recover_analyze_descriptor_local_descriptors_identifier( io64, bfio64, off_index64, desc_val, &idx_result, &error );
		if( pff_test_malloc_attempts_before_fail != -1 )
		{
			pff_test_malloc_attempts_before_fail = -1;
			break;
		}
		else
		{
			libcerror_error_free( &error );
		}
	}
#endif /* defined( HAVE_PFF_TEST_MEMORY ) */

	libpff_index_value_free( &desc_val, NULL );
	libcdata_list_free( &recovered_list, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_tree_node_free_recovered, NULL );
	libcdata_range_list_free( &unalloc_data, NULL, NULL );
	libcdata_range_list_free( &unalloc_page, NULL, NULL );
	libpff_descriptors_index_free( &desc_index64, NULL );
	libpff_offsets_index_free( &off_index64, NULL );
	libpff_descriptors_index_free( &desc_index32, NULL );
	libpff_offsets_index_free( &off_index32, NULL );
	libbfio_handle_close( bfio64, NULL );
	libbfio_handle_free( &bfio64, NULL );
	libbfio_handle_close( bfio32, NULL );
	libbfio_handle_free( &bfio32, NULL );
	libpff_io_handle_free( &io64, NULL );
	libpff_io_handle_free( &io32, NULL );

	return( 1 );

on_error:
#if defined( HAVE_PFF_TEST_MEMORY )
	pff_test_malloc_attempts_before_fail = -1;
#endif
	if( notify_stream != NULL )
	{
		libcnotify_verbose_set( 0 );
		libcnotify_stream_set( stderr, NULL );
		fclose( notify_stream );
	}
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( idx_val != NULL )
	{
		libpff_index_value_free( &idx_val, NULL );
	}
	if( desc_val != NULL )
	{
		libpff_index_value_free( &desc_val, NULL );
	}
	if( recovered_list != NULL )
	{
		libcdata_list_free( &recovered_list, (int (*)(intptr_t **, libcerror_error_t **)) &libpff_item_tree_node_free_recovered, NULL );
	}
	if( unalloc_data != NULL )
	{
		libcdata_range_list_free( &unalloc_data, NULL, NULL );
	}
	if( unalloc_page != NULL )
	{
		libcdata_range_list_free( &unalloc_page, NULL, NULL );
	}
	if( desc_index64 != NULL )
	{
		libpff_descriptors_index_free( &desc_index64, NULL );
	}
	if( off_index64 != NULL )
	{
		libpff_offsets_index_free( &off_index64, NULL );
	}
	if( desc_index32 != NULL )
	{
		libpff_descriptors_index_free( &desc_index32, NULL );
	}
	if( off_index32 != NULL )
	{
		libpff_offsets_index_free( &off_index32, NULL );
	}
	if( bfio64 != NULL )
	{
		libbfio_handle_close( bfio64, NULL );
		libbfio_handle_free( &bfio64, NULL );
	}
	if( bfio32 != NULL )
	{
		libbfio_handle_close( bfio32, NULL );
		libbfio_handle_free( &bfio32, NULL );
	}
	if( io64 != NULL )
	{
		libpff_io_handle_free( &io64, NULL );
	}
	if( io32 != NULL )
	{
		libpff_io_handle_free( &io32, NULL );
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
	 "libpff_recover_items",
	 pff_test_recover_items );

	PFF_TEST_RUN(
	 "libpff_recover_analyze_descriptor_data_identifier",
	 pff_test_recover_analyze_descriptor_data_identifier );

	PFF_TEST_RUN(
	 "libpff_recover_analyze_descriptor_local_descriptors_identifier",
	 pff_test_recover_analyze_descriptor_local_descriptors_identifier );

	PFF_TEST_RUN(
	 "libpff_recover_analyze_data_block_back_pointer",
	 pff_test_recover_analyze_data_block_back_pointer );

	PFF_TEST_RUN(
	 "libpff_recover_analyze_descriptors_index_value",
	 pff_test_recover_analyze_descriptors_index_value );

	PFF_TEST_RUN(
	 "libpff_recover_check_descriptors_index_for_recovered_value",
	 pff_test_recover_check_descriptors_index_for_recovered_value );

	PFF_TEST_RUN(
	 "libpff_recover_descriptors_index_values",
	 pff_test_recover_descriptors_index_values );

	PFF_TEST_RUN(
	 "libpff_recover_analyze_offsets_index_value",
	 pff_test_recover_analyze_offsets_index_value );

	PFF_TEST_RUN(
	 "libpff_recover_check_offsets_index_for_recovered_value",
	 pff_test_recover_check_offsets_index_for_recovered_value );

	PFF_TEST_RUN(
	 "libpff_recover_analyze_offsets_index_node",
	 pff_test_recover_analyze_offsets_index_node );

	PFF_TEST_RUN(
	 "libpff_recover_data_blocks",
	 pff_test_recover_data_blocks );

	PFF_TEST_RUN(
	 "libpff_recover_index_values",
	 pff_test_recover_index_values );

	PFF_TEST_RUN(
	 "libpff_recover_index_value_read_data",
	pff_test_recover_index_value_read_data );

	PFF_TEST_RUN(
	 "libpff_recover_analyze_data_block",
	 pff_test_recover_analyze_data_block );

	PFF_TEST_RUN(
	 "libpff_recover_analyze_local_descriptors",
	 pff_test_recover_analyze_local_descriptors );

	PFF_TEST_RUN(
	 "libpff_recover_comprehensive",
	 pff_test_recover_comprehensive );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

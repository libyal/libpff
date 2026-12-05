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

#include "../libpff/libpff_definitions.h"
#include "../libpff/libpff_descriptors_index.h"
#include "../libpff/libpff_io_handle.h"
#include "../libpff/libpff_offsets_index.h"
#include "../libpff/libpff_recover.h"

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
	          &data[ 0 ],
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

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBPFF_DLL_IMPORT ) */
}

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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "pff_test_libcerror.h"
#include "pff_test_libpff.h"
#include "pff_test_macros.h"
#include "pff_test_memory.h"
#include "pff_test_unused.h"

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
	libcerror_error_t *error            = NULL;
	int result                          = 0;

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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

/*
 * Tools pffinput functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "pff_test_libcerror.h"
#include "pff_test_macros.h"
#include "pff_test_unused.h"

#include "../pfftools/export_handle.h"
#include "../pfftools/pffinput.h"

/* Tests the pffinput_determine_export_format function
 * Returns 1 if successful or 0 if not
 */
int pff_test_tools_pffinput_determine_export_format(
     void )
{
	libcerror_error_t *error = NULL;
	int export_format        = 0;
	int result               = 0;

	/* Test error cases
	 */
	result = pffinput_determine_export_format(
	          NULL,
	          &export_format,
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

	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "all" ),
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

	/* Test regular cases
	 */
	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "all" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "export_format",
	 export_format,
	 EXPORT_FORMAT_ALL );

	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "ftk" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "export_format",
	 export_format,
	 EXPORT_FORMAT_FTK );

	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "htm" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "export_format",
	 export_format,
	 EXPORT_FORMAT_HTML );

	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "rtf" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "export_format",
	 export_format,
	 EXPORT_FORMAT_RTF );

	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "txt" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "export_format",
	 export_format,
	 EXPORT_FORMAT_TEXT );

	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "html" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "export_format",
	 export_format,
	 EXPORT_FORMAT_HTML );

	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "text" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "export_format",
	 export_format,
	 EXPORT_FORMAT_TEXT );

	/* Test unsupported values
	 */
	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "foo" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "abcd" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = pffinput_determine_export_format(
	          _SYSTEM_STRING( "" ),
	          &export_format,
	          &error );

	PFF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	PFF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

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

	PFF_TEST_RUN(
	 "pffinput_determine_export_format",
	 pff_test_tools_pffinput_determine_export_format );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

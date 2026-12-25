/*
 * Library metadata_values type test program
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <byte_stream.h>
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vhdi_test_libcerror.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_memory.h"
#include "vhdi_test_unused.h"

#include "../libvhdi/libvhdi_metadata_values.h"

/* Parent locator with a parent_linkage and a relative_path entry
 */
uint8_t vhdi_test_metadata_values_parent_locator_data1[ 202 ] = {
	0xb7, 0xef, 0x4a, 0xb0, 0x9e, 0xd1, 0x81, 0x4a, 0xb7, 0x89, 0x25, 0xb8, 0xe9, 0x44, 0x59, 0x13,
	0x00, 0x00, 0x02, 0x00, 0x2c, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x4c, 0x00,
	0x94, 0x00, 0x00, 0x00, 0xae, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x1c, 0x00, 0x70, 0x00, 0x61, 0x00,
	0x72, 0x00, 0x65, 0x00, 0x6e, 0x00, 0x74, 0x00, 0x5f, 0x00, 0x6c, 0x00, 0x69, 0x00, 0x6e, 0x00,
	0x6b, 0x00, 0x61, 0x00, 0x67, 0x00, 0x65, 0x00, 0x7b, 0x00, 0x38, 0x00, 0x33, 0x00, 0x65, 0x00,
	0x64, 0x00, 0x30, 0x00, 0x65, 0x00, 0x63, 0x00, 0x33, 0x00, 0x2d, 0x00, 0x32, 0x00, 0x34, 0x00,
	0x63, 0x00, 0x38, 0x00, 0x2d, 0x00, 0x34, 0x00, 0x39, 0x00, 0x61, 0x00, 0x36, 0x00, 0x2d, 0x00,
	0x61, 0x00, 0x39, 0x00, 0x35, 0x00, 0x39, 0x00, 0x2d, 0x00, 0x35, 0x00, 0x65, 0x00, 0x34, 0x00,
	0x62, 0x00, 0x64, 0x00, 0x31, 0x00, 0x32, 0x00, 0x38, 0x00, 0x38, 0x00, 0x30, 0x00, 0x31, 0x00,
	0x35, 0x00, 0x7d, 0x00, 0x72, 0x00, 0x65, 0x00, 0x6c, 0x00, 0x61, 0x00, 0x74, 0x00, 0x69, 0x00,
	0x76, 0x00, 0x65, 0x00, 0x5f, 0x00, 0x70, 0x00, 0x61, 0x00, 0x74, 0x00, 0x68, 0x00, 0x2e, 0x00,
	0x2e, 0x00, 0x5c, 0x00, 0x70, 0x00, 0x61, 0x00, 0x72, 0x00, 0x65, 0x00, 0x6e, 0x00, 0x74, 0x00,
	0x2e, 0x00, 0x76, 0x00, 0x68, 0x00, 0x64, 0x00, 0x78, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

/* Tests the libvhdi_metadata_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_metadata_values_initialize(
     void )
{
	libcerror_error_t *error                   = NULL;
	libvhdi_metadata_values_t *metadata_values = NULL;
	int result                                 = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 1;
	int number_of_memset_fail_tests            = 1;
	int test_number                            = 0;
#endif

	/* Test regular cases
	 */
	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_values",
	 metadata_values );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_metadata_values_free(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "metadata_values",
	 metadata_values );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_metadata_values_initialize(
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	metadata_values = (libvhdi_metadata_values_t *) 0x12345678UL;

	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	metadata_values = NULL;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VHDI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvhdi_metadata_values_initialize with malloc failing
		 */
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_metadata_values_initialize(
		          &metadata_values,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( metadata_values != NULL )
			{
				libvhdi_metadata_values_free(
				 &metadata_values,
				 NULL );
			}
		}
		else
		{
			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VHDI_TEST_ASSERT_IS_NULL(
			 "metadata_values",
			 metadata_values );

			VHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libvhdi_metadata_values_initialize with memset failing
		 */
		vhdi_test_memset_attempts_before_fail = test_number;

		result = libvhdi_metadata_values_initialize(
		          &metadata_values,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( metadata_values != NULL )
			{
				libvhdi_metadata_values_free(
				 &metadata_values,
				 NULL );
			}
		}
		else
		{
			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VHDI_TEST_ASSERT_IS_NULL(
			 "metadata_values",
			 metadata_values );

			VHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( metadata_values != NULL )
	{
		libvhdi_metadata_values_free(
		 &metadata_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_metadata_values_free function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_metadata_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvhdi_metadata_values_free(
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libvhdi_metadata_values_read_parent_locator_item_data function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_metadata_values_read_parent_locator_item_data(
     void )
{
	uint8_t expected_parent_identifier[ 16 ] = {
		0x83, 0xed, 0x0e, 0xc3, 0x24, 0xc8, 0x49, 0xa6,
		0xa9, 0x59, 0x5e, 0x4b, 0xd1, 0x28, 0x80, 0x15 };

	libcerror_error_t *error                   = NULL;
	libvhdi_metadata_values_t *metadata_values = NULL;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libvhdi_metadata_values_initialize(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          NULL,
	          vhdi_test_metadata_values_parent_locator_data1,
	          202,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          metadata_values,
	          NULL,
	          202,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          metadata_values,
	          vhdi_test_metadata_values_parent_locator_data1,
	          19,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          metadata_values,
	          vhdi_test_metadata_values_parent_locator_data1,
	          201,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          metadata_values,
	          vhdi_test_metadata_values_parent_locator_data1,
	          202,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          metadata_values->parent_identifier,
	          expected_parent_identifier,
	          16 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_values->parent_filename",
	 metadata_values->parent_filename );

	VHDI_TEST_ASSERT_EQUAL_SIZE(
	 "metadata_values->parent_filename_size",
	 metadata_values->parent_filename_size,
	 (size_t) 28 );

	result = memory_compare(
	          metadata_values->parent_filename,
	          &( vhdi_test_metadata_values_parent_locator_data1[ 174 ] ),
	          28 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error case where the parent filename was already set
	 */
	result = libvhdi_metadata_values_read_parent_locator_item_data(
	          metadata_values,
	          vhdi_test_metadata_values_parent_locator_data1,
	          202,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvhdi_metadata_values_free(
	          &metadata_values,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( metadata_values != NULL )
	{
		libvhdi_metadata_values_free(
		 &metadata_values,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VHDI_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VHDI_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VHDI_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VHDI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VHDI_TEST_UNREFERENCED_PARAMETER( argc )
	VHDI_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	VHDI_TEST_RUN(
	 "libvhdi_metadata_values_initialize",
	 vhdi_test_metadata_values_initialize );

	VHDI_TEST_RUN(
	 "libvhdi_metadata_values_free",
	 vhdi_test_metadata_values_free );

	VHDI_TEST_RUN(
	 "libvhdi_metadata_values_read_parent_locator_item_data",
	 vhdi_test_metadata_values_read_parent_locator_item_data );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */
}


/*
 * Tools vhdiinfo main function test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

/* The main function of the tool is compiled with a different name
 */
#undef main
#undef wmain

#include "vhdi_test_function_hooks.h"
#include "vhdi_test_libcerror.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_memory.h"
#include "vhdi_test_unused.h"

#include "../vhditools/info_handle.h"
#include "../vhditools/vhditools_getopt.h"
#include "../vhditools/vhditools_signal.h"

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )
#include "../libvhdi/libvhdi_file.h"
#endif

extern info_handle_t *vhdiinfo_info_handle;
extern int vhdiinfo_abort;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define VHDI_TEST_TOOLS_VHDIINFO_MAIN	vhdiinfo_wmain

int vhdiinfo_wmain(
     int argc,
     wchar_t * const argv[] );

#else
#define VHDI_TEST_TOOLS_VHDIINFO_MAIN	vhdiinfo_main

int vhdiinfo_main(
     int argc,
     char * const argv[] );

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

void vhdiinfo_signal_handler(
      vhditools_signal_t signal );

#define VHDI_TEST_TOOLS_VHDIINFO_FILENAME	"vhdi_test_tools_vhdiinfo.vhd"
#define VHDI_TEST_TOOLS_VHDIINFO_SOURCE		_SYSTEM_STRING( VHDI_TEST_TOOLS_VHDIINFO_FILENAME )

/* The output of the last run of the main function
 */
static char vhdi_test_tools_vhdiinfo_output[ 8192 ];

/* The function that fails during the next run, set after the output is captured
 */
static int *vhdi_test_tools_vhdiinfo_failing_function = NULL;
static int vhdi_test_tools_vhdiinfo_fail_at           = 0;
static int vhdi_test_tools_vhdiinfo_has_failed        = 0;

/* Makes the function fail, if one was set
 */
static void vhdi_test_tools_vhdiinfo_arm(
             void )
{
	vhdi_test_tools_vhdiinfo_has_failed = 0;

	if( vhdi_test_tools_vhdiinfo_failing_function != NULL )
	{
		*vhdi_test_tools_vhdiinfo_failing_function = vhdi_test_tools_vhdiinfo_fail_at;
	}
}

/* Determines if the function has failed and disables failing it
 */
static void vhdi_test_tools_vhdiinfo_disarm(
             void )
{
	if( vhdi_test_tools_vhdiinfo_failing_function != NULL )
	{
		vhdi_test_tools_vhdiinfo_has_failed = ( *vhdi_test_tools_vhdiinfo_failing_function == -1 );

		*vhdi_test_tools_vhdiinfo_failing_function = -1;
		vhdi_test_tools_vhdiinfo_failing_function  = NULL;
	}
}

/* Writes a fixed VHD image of 4096 bytes
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_tools_vhdiinfo_write_image(
            void )
{
	uint8_t data[ 4608 ];

	FILE *file_stream = NULL;
	uint8_t *footer   = NULL;
	size_t data_index = 0;
	size_t write_size = 0;
	uint32_t checksum = 0;

	if( memory_set(
	     data,
	     0,
	     4608 ) == NULL )
	{
		return( -1 );
	}
	footer = &( data[ 4096 ] );

	for( data_index = 0;
	     data_index < 8;
	     data_index++ )
	{
		footer[ data_index ] = (uint8_t) "conectix"[ data_index ];
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 12 ] ),
	 0x00010000UL );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 16 ] ),
	 (uint64_t) 0xffffffffffffffffULL );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 40 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 48 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 60 ] ),
	 LIBVHDI_DISK_TYPE_FIXED );

	for( data_index = 0;
	     data_index < 512;
	     data_index++ )
	{
		checksum += footer[ data_index ];
	}
	checksum = ~checksum;

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 checksum );

	file_stream = file_stream_open(
	               VHDI_TEST_TOOLS_VHDIINFO_FILENAME,
	               "wb" );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_size = fwrite(
	              data,
	              1,
	              4608,
	              file_stream );

	if( ( file_stream_close(
	       file_stream ) != 0 )
	 || ( write_size != 4608 ) )
	{
		return( -1 );
	}
	return( 1 );
}

#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )

static FILE *vhdi_test_tools_vhdiinfo_capture_stream = NULL;
static int vhdi_test_tools_vhdiinfo_stdout_copy      = -1;
static int vhdi_test_tools_vhdiinfo_stderr_copy      = -1;

#endif /* defined( HAVE_UNISTD_H ) && !defined( WINAPI ) */

/* Redirects stdout and stderr to a file
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_tools_vhdiinfo_capture_start(
            void )
{
	vhdi_test_tools_vhdiinfo_output[ 0 ] = 0;

#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )
	fflush(
	 stdout );
	fflush(
	 stderr );

	vhdi_test_tools_vhdiinfo_capture_stream = file_stream_open(
	                                          "vhdi_test_tools_vhdiinfo.log",
	                                          "w+" );

	if( vhdi_test_tools_vhdiinfo_capture_stream == NULL )
	{
		return( -1 );
	}
	vhdi_test_tools_vhdiinfo_stdout_copy = dup( 1 );
	vhdi_test_tools_vhdiinfo_stderr_copy = dup( 2 );

	if( ( vhdi_test_tools_vhdiinfo_stdout_copy == -1 )
	 || ( vhdi_test_tools_vhdiinfo_stderr_copy == -1 )
	 || ( dup2( fileno( vhdi_test_tools_vhdiinfo_capture_stream ), 1 ) == -1 )
	 || ( dup2( fileno( vhdi_test_tools_vhdiinfo_capture_stream ), 2 ) == -1 ) )
	{
		goto on_error;
	}
#endif
	return( 1 );

#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )

on_error:
	if( vhdi_test_tools_vhdiinfo_stdout_copy != -1 )
	{
		dup2(
		 vhdi_test_tools_vhdiinfo_stdout_copy,
		 1 );
		close(
		 vhdi_test_tools_vhdiinfo_stdout_copy );
	}
	if( vhdi_test_tools_vhdiinfo_stderr_copy != -1 )
	{
		dup2(
		 vhdi_test_tools_vhdiinfo_stderr_copy,
		 2 );
		close(
		 vhdi_test_tools_vhdiinfo_stderr_copy );
	}
	file_stream_close(
	 vhdi_test_tools_vhdiinfo_capture_stream );

	return( -1 );

#endif /* defined( HAVE_UNISTD_H ) && !defined( WINAPI ) */
}

/* Restores stdout and stderr and reads the captured output
 */
static void vhdi_test_tools_vhdiinfo_capture_stop(
             void )
{
#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )
	size_t read_count = 0;

	fflush(
	 stdout );
	fflush(
	 stderr );

	dup2(
	 vhdi_test_tools_vhdiinfo_stdout_copy,
	 1 );
	dup2(
	 vhdi_test_tools_vhdiinfo_stderr_copy,
	 2 );
	close(
	 vhdi_test_tools_vhdiinfo_stdout_copy );
	close(
	 vhdi_test_tools_vhdiinfo_stderr_copy );

	if( fseek(
	     vhdi_test_tools_vhdiinfo_capture_stream,
	     0,
	     SEEK_SET ) == 0 )
	{
		read_count = fread(
		              vhdi_test_tools_vhdiinfo_output,
		              1,
		              8191,
		              vhdi_test_tools_vhdiinfo_capture_stream );
	}
	vhdi_test_tools_vhdiinfo_output[ read_count ] = 0;

	file_stream_close(
	 vhdi_test_tools_vhdiinfo_capture_stream );
#endif
}

/* Determines if the captured output contains a string
 * Returns 1 if it does or if the output cannot be captured, or 0 if not
 */
static int vhdi_test_tools_vhdiinfo_output_contains(
            const char *string )
{
#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )
	if( strstr(
	     vhdi_test_tools_vhdiinfo_output,
	     string ) == NULL )
	{
		return( 0 );
	}
#else
	VHDI_TEST_UNREFERENCED_PARAMETER( string )
#endif
	return( 1 );
}

/* Runs the main function of vhdiinfo and captures its output
 * Returns the exit status of the main function
 */
static int vhdi_test_tools_vhdiinfo_run(
            int argc,
            const system_character_t *argument1,
            const system_character_t *argument2 )
{
	system_character_t *argv[ 4 ];

	int result = 0;

	argv[ 0 ] = (system_character_t *) _SYSTEM_STRING( "vhdiinfo" );
	argv[ 1 ] = (system_character_t *) argument1;
	argv[ 2 ] = (system_character_t *) argument2;
	argv[ 3 ] = NULL;

	optind = 1;

	if( vhdi_test_tools_vhdiinfo_capture_start() != 1 )
	{
		return( -1 );
	}
	vhdi_test_tools_vhdiinfo_arm();

	result = VHDI_TEST_TOOLS_VHDIINFO_MAIN(
	          argc,
	          argv );

	vhdi_test_tools_vhdiinfo_disarm();

	vhdi_test_tools_vhdiinfo_capture_stop();

	return( result );
}

/* Tests the main function of vhdiinfo with options and arguments
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_vhdiinfo_options(
     void )
{
	int result = 0;

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          _SYSTEM_STRING( "-h" ),
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "Usage: vhdiinfo" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          _SYSTEM_STRING( "-V" ),
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "Copyright" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          _SYSTEM_STRING( "-Z" ),
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "Invalid argument: -Z" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdiinfo_run(
	          1,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "Missing source file." );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          _SYSTEM_STRING( "-v" ),
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "Missing source file." );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          VHDI_TEST_TOOLS_VHDIINFO_SOURCE,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "Disk type\t\t: Fixed" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "Media size\t\t: 4.0 KiB (4096 bytes)" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdiinfo_run(
	          3,
	          _SYSTEM_STRING( "-v" ),
	          VHDI_TEST_TOOLS_VHDIINFO_SOURCE );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "Disk type\t\t: Fixed" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          _SYSTEM_STRING( "vhdi_test_tools_vhdiinfo_missing.vhd" ),
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "Unable to open source file." );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( HAVE_VHDI_TEST_MEMORY )

/* Tests the main function of vhdiinfo with every call of a memory function failing
 * Returns 1 if successful or 0 if not
 */
static int vhdi_test_tools_vhdiinfo_run_with_failing_function(
            int *attempts_before_fail )
{
	int result      = 0;
	int test_number = 0;

	for( test_number = 0;
	     test_number < 1024;
	     test_number++ )
	{
		vhdi_test_tools_vhdiinfo_failing_function = attempts_before_fail;
		vhdi_test_tools_vhdiinfo_fail_at          = test_number;

		result = vhdi_test_tools_vhdiinfo_run(
		          2,
		          VHDI_TEST_TOOLS_VHDIINFO_SOURCE,
		          NULL );

		if( vhdi_test_tools_vhdiinfo_has_failed == 0 )
		{
			break;
		}
		/* The result of some calls, like those of the C library, is not relevant for the tool
		 */
		if( result == EXIT_SUCCESS )
		{
			result = vhdi_test_tools_vhdiinfo_output_contains(
			          "Disk type\t\t: Fixed" );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_FAILURE );

			result = vhdi_test_tools_vhdiinfo_output_contains(
			          "Unable " );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	VHDI_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 1024 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

/* Tests the main function of vhdiinfo with functions that fail
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_vhdiinfo_failures(
     void )
{
	int result          = 0;

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT )
	int number_of_calls = 0;
#endif

#if defined( HAVE_VHDI_TEST_MEMORY )

	result = vhdi_test_tools_vhdiinfo_run_with_failing_function(
	          &vhdi_test_malloc_attempts_before_fail );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( OPTIMIZATION_DISABLED )

	result = vhdi_test_tools_vhdiinfo_run_with_failing_function(
	          &vhdi_test_memset_attempts_before_fail );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

#if defined( VHDI_TEST_FUNCTION_HOOKS )

	vhdi_test_tools_vhdiinfo_failing_function = &vhdi_test_setvbuf_attempts_before_fail;
	vhdi_test_tools_vhdiinfo_fail_at          = 0;

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          VHDI_TEST_TOOLS_VHDIINFO_SOURCE,
	          NULL );

	if( vhdi_test_tools_vhdiinfo_has_failed != 0 )
	{
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = vhdi_test_tools_vhdiinfo_output_contains(
		          "Unable to initialize output settings." );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) */

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT )

	vhdi_test_tools_vhdiinfo_failing_function = &vhdi_test_pthread_rwlock_rdlock_attempts_before_fail;
	vhdi_test_tools_vhdiinfo_fail_at          = 0;

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          VHDI_TEST_TOOLS_VHDIINFO_SOURCE,
	          NULL );

	if( vhdi_test_tools_vhdiinfo_has_failed != 0 )
	{
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = vhdi_test_tools_vhdiinfo_output_contains(
		          "Unable to print image information." );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	vhdi_test_tools_vhdiinfo_failing_function = &vhdi_test_pthread_rwlock_destroy_attempts_before_fail;
	vhdi_test_tools_vhdiinfo_fail_at          = 0;

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          VHDI_TEST_TOOLS_VHDIINFO_SOURCE,
	          NULL );

	if( vhdi_test_tools_vhdiinfo_has_failed != 0 )
	{
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = vhdi_test_tools_vhdiinfo_output_contains(
		          "Unable to free info handle." );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	/* The last lock for writing is the one of close
	 */
	vhdi_test_pthread_rwlock_wrlock_attempts_before_fail = 1000;

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          VHDI_TEST_TOOLS_VHDIINFO_SOURCE,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	number_of_calls                                      = 1000 - vhdi_test_pthread_rwlock_wrlock_attempts_before_fail;
	vhdi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

	VHDI_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_calls",
	 number_of_calls,
	 0 );

	vhdi_test_tools_vhdiinfo_failing_function = &vhdi_test_pthread_rwlock_wrlock_attempts_before_fail;
	vhdi_test_tools_vhdiinfo_fail_at          = number_of_calls - 1;

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          VHDI_TEST_TOOLS_VHDIINFO_SOURCE,
	          NULL );

	if( vhdi_test_tools_vhdiinfo_has_failed != 0 )
	{
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = vhdi_test_tools_vhdiinfo_output_contains(
		          "Unable to close info handle." );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_MULTI_THREAD_SUPPORT ) */

	result = vhdi_test_tools_vhdiinfo_run(
	          2,
	          VHDI_TEST_TOOLS_VHDIINFO_SOURCE,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vhdiinfo_signal_handler function
 * This test closes stdin
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_vhdiinfo_signal_handler(
     void )
{
	info_handle_t *info_handle             = NULL;
	libcerror_error_t *error               = NULL;
	int result                             = 0;

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) && !defined( WINAPI ) && !defined( __MINGW32__ )
	libvhdi_internal_file_t *internal_file = NULL;
	libvhdi_io_handle_t *io_handle         = NULL;
#endif

	result = info_handle_initialize(
	          &vhdiinfo_info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          vhdiinfo_info_handle,
	          VHDI_TEST_TOOLS_VHDIINFO_SOURCE,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The output is captured once, since a file that is opened after stdin
	 * was closed can use its file descriptor
	 */
	if( vhdi_test_tools_vhdiinfo_capture_start() != 1 )
	{
		goto on_error;
	}
	/* Without an info handle, which closes stdin
	 */
	info_handle          = vhdiinfo_info_handle;
	vhdiinfo_info_handle = NULL;

	vhdiinfo_signal_handler(
	 (vhditools_signal_t) 0 );

	vhdiinfo_info_handle = info_handle;

#if !defined( WINAPI ) && !defined( __MINGW32__ )

	/* With an info handle, where stdin cannot be closed again, which
	 * the Microsoft C runtime considers an invalid parameter
	 */
	vhdiinfo_signal_handler(
	 (vhditools_signal_t) 0 );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	/* With an info handle that cannot be signalled to abort
	 */
	internal_file            = (libvhdi_internal_file_t *) vhdiinfo_info_handle->input;
	io_handle                = internal_file->io_handle;
	internal_file->io_handle = NULL;

	vhdiinfo_signal_handler(
	 (vhditools_signal_t) 0 );

	internal_file->io_handle = io_handle;

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) */

	vhdi_test_tools_vhdiinfo_capture_stop();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "vhdiinfo_abort",
	 vhdiinfo_abort,
	 1 );

#if !defined( WINAPI ) && !defined( __MINGW32__ )

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "unable to close stdin" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	result = vhdi_test_tools_vhdiinfo_output_contains(
	          "unable to signal info handle to abort" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) */

	result = info_handle_close(
	          vhdiinfo_info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &vhdiinfo_info_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( vhdiinfo_info_handle != NULL )
	{
		info_handle_free(
		 &vhdiinfo_info_handle,
		 NULL );
	}
	return( 0 );
}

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

	if( vhdi_test_tools_vhdiinfo_write_image() != 1 )
	{
		goto on_error;
	}

	VHDI_TEST_RUN(
	 "vhdiinfo_main",
	 vhdi_test_tools_vhdiinfo_options );

	VHDI_TEST_RUN(
	 "vhdiinfo_main",
	 vhdi_test_tools_vhdiinfo_failures );

	VHDI_TEST_RUN(
	 "vhdiinfo_signal_handler",
	 vhdi_test_tools_vhdiinfo_signal_handler );

	remove(
	 VHDI_TEST_TOOLS_VHDIINFO_FILENAME );

	return( EXIT_SUCCESS );

on_error:
	remove(
	 VHDI_TEST_TOOLS_VHDIINFO_FILENAME );

	return( EXIT_FAILURE );
}

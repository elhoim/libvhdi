/*
 * Tools vhdimount main function test program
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

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define VHDI_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( VHDI_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VHDI_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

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

#include "../vhditools/mount_file_system.h"
#include "../vhditools/mount_fuse.h"
#include "../vhditools/mount_handle.h"
#include "../vhditools/vhditools_getopt.h"
#include "../vhditools/vhditools_signal.h"

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )
#include "../libvhdi/libvhdi_file.h"
#endif

extern mount_handle_t *vhdimount_mount_handle;
extern int vhdimount_abort;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define VHDI_TEST_TOOLS_VHDIMOUNT_MAIN	vhdimount_wmain

int vhdimount_wmain(
     int argc,
     wchar_t * const argv[] );

#else
#define VHDI_TEST_TOOLS_VHDIMOUNT_MAIN	vhdimount_main

int vhdimount_main(
     int argc,
     char * const argv[] );

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

void vhdimount_signal_handler(
      vhditools_signal_t signal );

#define VHDI_TEST_TOOLS_VHDIMOUNT_FILENAME	"vhdi_test_tools_vhdimount.vhd"
#define VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE	_SYSTEM_STRING( VHDI_TEST_TOOLS_VHDIMOUNT_FILENAME )

/* A mount point that does not exist, so that nothing can be mounted
 */
#define VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT	_SYSTEM_STRING( "vhdi_test_tools_vhdimount_missing/mount" )

/* The output of the last run of the main function
 */
static char vhdi_test_tools_vhdimount_output[ 8192 ];

/* The function that fails during the next run, set after the output is captured
 */
static int *vhdi_test_tools_vhdimount_failing_function = NULL;
static int vhdi_test_tools_vhdimount_fail_at           = 0;
static int vhdi_test_tools_vhdimount_has_failed        = 0;

/* Makes the function fail, if one was set
 */
static void vhdi_test_tools_vhdimount_arm(
             void )
{
	vhdi_test_tools_vhdimount_has_failed = 0;

	if( vhdi_test_tools_vhdimount_failing_function != NULL )
	{
		*vhdi_test_tools_vhdimount_failing_function = vhdi_test_tools_vhdimount_fail_at;
	}
}

/* Determines if the function has failed and disables failing it
 */
static void vhdi_test_tools_vhdimount_disarm(
             void )
{
	if( vhdi_test_tools_vhdimount_failing_function != NULL )
	{
		vhdi_test_tools_vhdimount_has_failed = ( *vhdi_test_tools_vhdimount_failing_function == -1 );

		*vhdi_test_tools_vhdimount_failing_function = -1;
		vhdi_test_tools_vhdimount_failing_function  = NULL;
	}
}

/* Writes a fixed VHD image of 4096 bytes
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_tools_vhdimount_write_image(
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
	               VHDI_TEST_TOOLS_VHDIMOUNT_FILENAME,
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

static FILE *vhdi_test_tools_vhdimount_capture_stream = NULL;
static int vhdi_test_tools_vhdimount_stdout_copy      = -1;
static int vhdi_test_tools_vhdimount_stderr_copy      = -1;

#endif /* defined( HAVE_UNISTD_H ) && !defined( WINAPI ) */

/* Redirects stdout and stderr to a file
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_tools_vhdimount_capture_start(
            void )
{
	vhdi_test_tools_vhdimount_output[ 0 ] = 0;

#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )
	fflush(
	 stdout );
	fflush(
	 stderr );

	vhdi_test_tools_vhdimount_capture_stream = file_stream_open(
	                                           "vhdi_test_tools_vhdimount.log",
	                                           "w+" );

	if( vhdi_test_tools_vhdimount_capture_stream == NULL )
	{
		return( -1 );
	}
	vhdi_test_tools_vhdimount_stdout_copy = dup( 1 );
	vhdi_test_tools_vhdimount_stderr_copy = dup( 2 );

	if( ( vhdi_test_tools_vhdimount_stdout_copy == -1 )
	 || ( vhdi_test_tools_vhdimount_stderr_copy == -1 )
	 || ( dup2( fileno( vhdi_test_tools_vhdimount_capture_stream ), 1 ) == -1 )
	 || ( dup2( fileno( vhdi_test_tools_vhdimount_capture_stream ), 2 ) == -1 ) )
	{
		goto on_error;
	}
#endif
	return( 1 );

#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )

on_error:
	if( vhdi_test_tools_vhdimount_stdout_copy != -1 )
	{
		dup2(
		 vhdi_test_tools_vhdimount_stdout_copy,
		 1 );
		close(
		 vhdi_test_tools_vhdimount_stdout_copy );
	}
	if( vhdi_test_tools_vhdimount_stderr_copy != -1 )
	{
		dup2(
		 vhdi_test_tools_vhdimount_stderr_copy,
		 2 );
		close(
		 vhdi_test_tools_vhdimount_stderr_copy );
	}
	file_stream_close(
	 vhdi_test_tools_vhdimount_capture_stream );

	return( -1 );

#endif /* defined( HAVE_UNISTD_H ) && !defined( WINAPI ) */
}

/* Restores stdout and stderr and reads the captured output
 */
static void vhdi_test_tools_vhdimount_capture_stop(
             void )
{
#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )
	size_t read_count = 0;

	fflush(
	 stdout );
	fflush(
	 stderr );

	dup2(
	 vhdi_test_tools_vhdimount_stdout_copy,
	 1 );
	dup2(
	 vhdi_test_tools_vhdimount_stderr_copy,
	 2 );
	close(
	 vhdi_test_tools_vhdimount_stdout_copy );
	close(
	 vhdi_test_tools_vhdimount_stderr_copy );

	if( fseek(
	     vhdi_test_tools_vhdimount_capture_stream,
	     0,
	     SEEK_SET ) == 0 )
	{
		read_count = fread(
		              vhdi_test_tools_vhdimount_output,
		              1,
		              8191,
		              vhdi_test_tools_vhdimount_capture_stream );
	}
	vhdi_test_tools_vhdimount_output[ read_count ] = 0;

	file_stream_close(
	 vhdi_test_tools_vhdimount_capture_stream );
#endif
}

/* Determines if the captured output contains a string
 * Returns 1 if it does or if the output cannot be captured, or 0 if not
 */
static int vhdi_test_tools_vhdimount_output_contains(
            const char *string )
{
#if defined( HAVE_UNISTD_H ) && !defined( WINAPI )
	if( strstr(
	     vhdi_test_tools_vhdimount_output,
	     string ) == NULL )
	{
		return( 0 );
	}
#else
	VHDI_TEST_UNREFERENCED_PARAMETER( string )
#endif
	return( 1 );
}

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )

/* The FUSE functions that mount and run the file system are replaced, so that
 * nothing is mounted and the process is not daemonized
 */
static int vhdi_test_fuse_mount_result                     = 0;
static int vhdi_test_fuse_daemonize_result                 = 0;
static int vhdi_test_fuse_loop_result                      = 0;
static int vhdi_test_fuse_opt_add_arg_attempts_before_fail = -1;

/* The file that is not closed by vhdimount when it fails before the FUSE handle is created
 */
static libvhdi_file_t *vhdi_test_tools_vhdimount_file = NULL;

int fuse_mount(
     struct fuse *fuse_handle VHDI_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point VHDI_TEST_ATTRIBUTE_UNUSED )
{
	VHDI_TEST_UNREFERENCED_PARAMETER( fuse_handle )
	VHDI_TEST_UNREFERENCED_PARAMETER( mount_point )

	return( vhdi_test_fuse_mount_result );
}

void fuse_unmount(
      struct fuse *fuse_handle VHDI_TEST_ATTRIBUTE_UNUSED )
{
	VHDI_TEST_UNREFERENCED_PARAMETER( fuse_handle )
}

int fuse_daemonize(
     int foreground VHDI_TEST_ATTRIBUTE_UNUSED )
{
	VHDI_TEST_UNREFERENCED_PARAMETER( foreground )

	return( vhdi_test_fuse_daemonize_result );
}

int fuse_loop(
     struct fuse *fuse_handle VHDI_TEST_ATTRIBUTE_UNUSED )
{
	VHDI_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	return( vhdi_test_fuse_loop_result );
}

int fuse_opt_add_arg(
     struct fuse_args *arguments,
     const char *argument )
{
	static int (*real_fuse_opt_add_arg)( struct fuse_args *, const char * ) = NULL;

	if( real_fuse_opt_add_arg == NULL )
	{
		real_fuse_opt_add_arg = dlsym(
		                         RTLD_NEXT,
		                         "fuse_opt_add_arg" );

		if( real_fuse_opt_add_arg == NULL )
		{
			return( -1 );
		}
	}
	if( vhdi_test_fuse_opt_add_arg_attempts_before_fail == 0 )
	{
		vhdi_test_fuse_opt_add_arg_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vhdi_test_fuse_opt_add_arg_attempts_before_fail > 0 )
	{
		vhdi_test_fuse_opt_add_arg_attempts_before_fail--;
	}
	return( real_fuse_opt_add_arg(
	         arguments,
	         argument ) );
}

void fuse_opt_free_args(
      struct fuse_args *arguments )
{
	static void (*real_fuse_opt_free_args)( struct fuse_args * ) = NULL;

	/* vhdimount frees the mount handle after this without closing it
	 */
	if( vhdimount_mount_handle != NULL )
	{
		if( mount_file_system_get_file_by_index(
		     vhdimount_mount_handle->file_system,
		     0,
		     &vhdi_test_tools_vhdimount_file,
		     NULL ) != 1 )
		{
			vhdi_test_tools_vhdimount_file = NULL;
		}
	}
	if( real_fuse_opt_free_args == NULL )
	{
		real_fuse_opt_free_args = dlsym(
		                           RTLD_NEXT,
		                           "fuse_opt_free_args" );
	}
	if( real_fuse_opt_free_args != NULL )
	{
		real_fuse_opt_free_args(
		 arguments );
	}
}

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 ) */

/* Runs the main function of vhdimount and captures its output
 * Returns the exit status of the main function
 */
static int vhdi_test_tools_vhdimount_run(
            int argc,
            const system_character_t *argument1,
            const system_character_t *argument2,
            const system_character_t *argument3,
            const system_character_t *argument4 )
{
	system_character_t *argv[ 6 ];

	int result = 0;

	argv[ 0 ] = (system_character_t *) _SYSTEM_STRING( "vhdimount" );
	argv[ 1 ] = (system_character_t *) argument1;
	argv[ 2 ] = (system_character_t *) argument2;
	argv[ 3 ] = (system_character_t *) argument3;
	argv[ 4 ] = (system_character_t *) argument4;
	argv[ 5 ] = NULL;

	optind = 1;

	if( vhdi_test_tools_vhdimount_capture_start() != 1 )
	{
		return( -1 );
	}
	vhdi_test_tools_vhdimount_arm();

	result = VHDI_TEST_TOOLS_VHDIMOUNT_MAIN(
	          argc,
	          argv );

	vhdi_test_tools_vhdimount_disarm();

	vhdi_test_tools_vhdimount_capture_stop();

	/* After a successful run the mount handle is freed by the destroy function of FUSE
	 */
	if( vhdimount_mount_handle != NULL )
	{
		mount_handle_close(
		 vhdimount_mount_handle,
		 NULL );
		mount_handle_free(
		 &vhdimount_mount_handle,
		 NULL );

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )
		vhdi_test_tools_vhdimount_file = NULL;
#endif
	}
#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )
	if( vhdi_test_tools_vhdimount_file != NULL )
	{
		libvhdi_file_free(
		 &vhdi_test_tools_vhdimount_file,
		 NULL );
	}
#endif
	return( result );
}

/* Tests the main function of vhdimount with options and arguments
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_vhdimount_options(
     void )
{
	int result = 0;

	result = vhdi_test_tools_vhdimount_run(
	          2,
	          _SYSTEM_STRING( "-h" ),
	          NULL,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Usage: vhdimount" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdimount_run(
	          2,
	          _SYSTEM_STRING( "-V" ),
	          NULL,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Copyright" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdimount_run(
	          2,
	          _SYSTEM_STRING( "-Z" ),
	          NULL,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Invalid argument: -Z" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdimount_run(
	          1,
	          NULL,
	          NULL,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Missing source image." );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdimount_run(
	          3,
	          _SYSTEM_STRING( "-v" ),
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Missing mount point." );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_tools_vhdimount_run(
	          3,
	          _SYSTEM_STRING( "vhdi_test_tools_vhdimount_missing.vhd" ),
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Unable to open source image" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )

#if defined( HAVE_VHDI_TEST_MEMORY ) && defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )

/* Tests the main function of vhdimount with every call of a memory function failing
 * Returns 1 if successful or 0 if not
 */
static int vhdi_test_tools_vhdimount_run_with_failing_function(
            int *attempts_before_fail )
{
	int result      = 0;
	int test_number = 0;

	for( test_number = 0;
	     test_number < 1024;
	     test_number++ )
	{
		vhdi_test_tools_vhdimount_failing_function = attempts_before_fail;
		vhdi_test_tools_vhdimount_fail_at          = test_number;

		result = vhdi_test_tools_vhdimount_run(
		          3,
		          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
		          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT,
		          NULL,
		          NULL );

		if( vhdi_test_tools_vhdimount_has_failed == 0 )
		{
			break;
		}
		/* The result of some calls, like those of the C library, is not relevant for the tool
		 */
		if( result != EXIT_SUCCESS )
		{
			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_FAILURE );

			result = vhdi_test_tools_vhdimount_output_contains(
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

#endif /* defined( HAVE_VHDI_TEST_MEMORY ) && defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 ) */

/* Tests the main function of vhdimount with the FUSE functions replaced
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_vhdimount_mount(
     void )
{
	int result      = 0;
	int test_number = 0;

	result = vhdi_test_tools_vhdimount_run(
	          3,
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vhdi_test_tools_vhdimount_run(
	          4,
	          _SYSTEM_STRING( "-v" ),
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vhdi_test_tools_vhdimount_run(
	          5,
	          _SYSTEM_STRING( "-X" ),
	          _SYSTEM_STRING( "ro" ),
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = vhdi_test_tools_vhdimount_run(
	          5,
	          _SYSTEM_STRING( "-X" ),
	          _SYSTEM_STRING( "vhdi_test_unsupported_option" ),
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Unable to create fuse handle." );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Each of the 3 FUSE arguments fails to be added
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		vhdi_test_fuse_opt_add_arg_attempts_before_fail = test_number;

		result = vhdi_test_tools_vhdimount_run(
		          5,
		          _SYSTEM_STRING( "-X" ),
		          _SYSTEM_STRING( "ro" ),
		          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
		          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = vhdi_test_tools_vhdimount_output_contains(
		          "Unable add fuse arguments." );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	vhdi_test_fuse_mount_result = -1;

	result = vhdi_test_tools_vhdimount_run(
	          3,
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Unable to fuse mount file system." );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vhdi_test_fuse_mount_result     = 0;
	vhdi_test_fuse_daemonize_result = -1;

	result = vhdi_test_tools_vhdimount_run(
	          3,
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Unable to daemonize fuse." );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* With verbose output vhdimount remains in the foreground
	 */
	result = vhdi_test_tools_vhdimount_run(
	          4,
	          _SYSTEM_STRING( "-v" ),
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	vhdi_test_fuse_daemonize_result = 0;
	vhdi_test_fuse_loop_result      = -1;

	result = vhdi_test_tools_vhdimount_run(
	          3,
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT,
	          NULL,
	          NULL );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = vhdi_test_tools_vhdimount_output_contains(
	          "Unable to run fuse loop." );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vhdi_test_fuse_loop_result = 0;

	vhdi_test_tools_vhdimount_failing_function = &vhdi_test_setvbuf_attempts_before_fail;
	vhdi_test_tools_vhdimount_fail_at          = 0;

	result = vhdi_test_tools_vhdimount_run(
	          3,
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          VHDI_TEST_TOOLS_VHDIMOUNT_MOUNT_POINT,
	          NULL,
	          NULL );

	if( vhdi_test_tools_vhdimount_has_failed != 0 )
	{
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = vhdi_test_tools_vhdimount_output_contains(
		          "Unable to initialize output settings." );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

#if defined( HAVE_VHDI_TEST_MEMORY )

	result = vhdi_test_tools_vhdimount_run_with_failing_function(
	          &vhdi_test_malloc_attempts_before_fail );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( OPTIMIZATION_DISABLED )

	result = vhdi_test_tools_vhdimount_run_with_failing_function(
	          &vhdi_test_memset_attempts_before_fail );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

	return( 1 );

on_error:
	vhdi_test_fuse_mount_result                     = 0;
	vhdi_test_fuse_daemonize_result                 = 0;
	vhdi_test_fuse_loop_result                      = 0;
	vhdi_test_fuse_opt_add_arg_attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 ) */

/* Tests the vhdimount_signal_handler function
 * This test closes stdin
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_tools_vhdimount_signal_handler(
     void )
{
	libcerror_error_t *error               = NULL;
	mount_handle_t *mount_handle           = NULL;
	int result                             = 0;

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) && !defined( WINAPI ) && !defined( __MINGW32__ )
	libvhdi_internal_file_t *internal_file = NULL;
	libvhdi_io_handle_t *io_handle         = NULL;
	libvhdi_file_t *vhdi_file              = NULL;
#endif

	result = mount_handle_initialize(
	          &vhdimount_mount_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          vhdimount_mount_handle,
	          _SYSTEM_STRING( "/vhdi" ),
	          6,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          vhdimount_mount_handle,
	          VHDI_TEST_TOOLS_VHDIMOUNT_SOURCE,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) && !defined( WINAPI ) && !defined( __MINGW32__ )

	result = mount_file_system_get_file_by_index(
	          vhdimount_mount_handle->file_system,
	          0,
	          &vhdi_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file = (libvhdi_internal_file_t *) vhdi_file;
	io_handle     = internal_file->io_handle;

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) && !defined( WINAPI ) && !defined( __MINGW32__ ) */

	/* The output is captured once, since a file that is opened after stdin
	 * was closed can use its file descriptor
	 */
	if( vhdi_test_tools_vhdimount_capture_start() != 1 )
	{
		goto on_error;
	}
	/* Without a mount handle, which closes stdin
	 */
	mount_handle           = vhdimount_mount_handle;
	vhdimount_mount_handle = NULL;

	vhdimount_signal_handler(
	 (vhditools_signal_t) 0 );

	vhdimount_mount_handle = mount_handle;

#if !defined( WINAPI ) && !defined( __MINGW32__ )

	/* With a mount handle, where stdin cannot be closed again, which
	 * the Microsoft C runtime considers an invalid parameter
	 */
	vhdimount_signal_handler(
	 (vhditools_signal_t) 0 );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	/* With a mount handle that cannot be signalled to abort
	 */
	internal_file->io_handle = NULL;

	vhdimount_signal_handler(
	 (vhditools_signal_t) 0 );

	internal_file->io_handle = io_handle;

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) */

	vhdi_test_tools_vhdimount_capture_stop();

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "vhdimount_abort",
	 vhdimount_abort,
	 1 );

#if !defined( WINAPI ) && !defined( __MINGW32__ )

	result = vhdi_test_tools_vhdimount_output_contains(
	          "unable to close stdin" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	result = vhdi_test_tools_vhdimount_output_contains(
	          "unable to signal mount handle to abort" );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) */

	result = mount_handle_close(
	          vhdimount_mount_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &vhdimount_mount_handle,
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
	if( vhdimount_mount_handle != NULL )
	{
		mount_handle_free(
		 &vhdimount_mount_handle,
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

	if( vhdi_test_tools_vhdimount_write_image() != 1 )
	{
		goto on_error;
	}

	VHDI_TEST_RUN(
	 "vhdimount_main",
	 vhdi_test_tools_vhdimount_options );

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 )

	VHDI_TEST_RUN(
	 "vhdimount_main",
	 vhdi_test_tools_vhdimount_mount );

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBFUSE3 ) */

	VHDI_TEST_RUN(
	 "vhdimount_signal_handler",
	 vhdi_test_tools_vhdimount_signal_handler );

	remove(
	 VHDI_TEST_TOOLS_VHDIMOUNT_FILENAME );

	return( EXIT_SUCCESS );

on_error:
	remove(
	 VHDI_TEST_TOOLS_VHDIMOUNT_FILENAME );

	return( EXIT_FAILURE );
}

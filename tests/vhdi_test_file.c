/*
 * Library file type test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vhdi_test_function_hooks.h"
#include "vhdi_test_functions.h"
#include "vhdi_test_getopt.h"
#include "vhdi_test_libbfio.h"
#include "vhdi_test_libcerror.h"
#include "vhdi_test_libclocale.h"
#include "vhdi_test_libcpath.h"
#include "vhdi_test_libuna.h"
#include "vhdi_test_libvhdi.h"
#include "vhdi_test_macros.h"
#include "vhdi_test_memory.h"
#include "vhdi_test_unused.h"

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )
#include "../libvhdi/libvhdi_file.h"
#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

#if !defined( LIBVHDI_HAVE_BFIO )

LIBVHDI_EXTERN \
int libvhdi_file_open_file_io_handle(
     libvhdi_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libcerror_error_t **error );

LIBVHDI_EXTERN \
int libvhdi_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

#endif /* !defined( LIBVHDI_HAVE_BFIO ) */

/* Define to make vhdi_test_file generate verbose output
#define VHDI_TEST_FILE_VERBOSE
 */

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int vhdi_test_file_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "vhdi_test_file_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int vhdi_test_file_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "vhdi_test_file_get_wide_source";
	size_t source_length    = 0;
	size_t wide_source_size = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int vhdi_test_file_open_source(
     libvhdi_file_t **file,
     const system_character_t *source,
     libcerror_error_t **error )
{
	static char *function = "vhdi_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( libvhdi_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvhdi_file_open_wide(
	          *file,
	          source,
	          LIBVHDI_OPEN_READ,
	          error );
#else
	result = libvhdi_file_open(
	          *file,
	          source,
	          LIBVHDI_OPEN_READ,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libvhdi_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Opens the parent input file
 * Returns 1 if successful, 0 if no parent file or -1 on error
 */
int vhdi_test_file_open_parent_file(
     libvhdi_file_t **parent_file,
     const system_character_t *source,
     libvhdi_file_t *file,
     libcerror_error_t **error )
{
	uint8_t guid[ 16 ];

	const system_character_t *basename_end        = NULL;
	const system_character_t *parent_basename_end = NULL;
	system_character_t *parent_filename           = NULL;
	system_character_t *parent_path               = NULL;
	static char *function                         = "vhdi_test_file_open_parent_file";
	size_t basename_length                        = 0;
	size_t parent_basename_length                 = 0;
	size_t parent_filename_size                   = 0;
	size_t parent_path_size                       = 0;
	size_t source_length                          = 0;
	int result                                    = 0;

	if( parent_file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid parent file.",
		 function );

		return( -1 );
	}
	result = libvhdi_file_get_parent_identifier(
	          file,
	          guid,
	          16,
	          error );

	if( result == -1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve parent content identifier.",
		 function );

		goto on_error;
	}
	else if( result != 1 )
	{
		return( 0 );
	}
	source_length = system_string_length(
	                 source );

	basename_end = system_string_search_character_reverse(
	                source,
	                (system_character_t) LIBCPATH_SEPARATOR,
	                source_length + 1 );

	if( basename_end != NULL )
	{
		basename_length = (size_t) ( basename_end - source );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvhdi_file_get_utf16_parent_filename_size(
	          file,
	          &parent_filename_size,
	          error );
#else
	result = libvhdi_file_get_utf8_parent_filename_size(
	          file,
	          &parent_filename_size,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve parent filename size.",
		 function );

		goto on_error;
	}
	if( parent_filename_size == 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_MISSING,
		 "%s: missing parent filename.",
		 function );

		goto on_error;
	}
	if( parent_filename_size > (size_t) ( SSIZE_MAX / sizeof( system_character_t ) ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid parent filename size value exceeds maximum.",
		 function );

		goto on_error;
	}
	parent_filename = system_string_allocate(
	                   parent_filename_size );

	if( parent_filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create parent filename string.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvhdi_file_get_utf16_parent_filename(
	          file,
	          (uint16_t *) parent_filename,
	          parent_filename_size,
	          error );
#else
	result = libvhdi_file_get_utf8_parent_filename(
	          file,
	          (uint8_t *) parent_filename,
	          parent_filename_size,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve parent filename.",
		 function );

		goto on_error;
	}
	parent_basename_end = system_string_search_character_reverse(
	                       parent_filename,
	                       (system_character_t) '\\',
	                       parent_filename_size );

	if( parent_basename_end != NULL )
	{
		parent_basename_length = (size_t) ( parent_basename_end - parent_filename ) + 1;
	}
	if( basename_length == 0 )
	{
		parent_path      = &( parent_filename[ parent_basename_length ] );
		parent_path_size = parent_filename_size - ( parent_basename_length + 1 );
	}
	else
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		if( libcpath_path_join_wide(
		     &parent_path,
		     &parent_path_size,
		     source,
		     basename_length,
		     &( parent_filename[ parent_basename_length ] ),
		     parent_filename_size - ( parent_basename_length + 1 ),
		     error ) != 1 )
#else
		if( libcpath_path_join(
		     &parent_path,
		     &parent_path_size,
		     source,
		     basename_length,
		     &( parent_filename[ parent_basename_length ] ),
		     parent_filename_size - ( parent_basename_length + 1 ),
		     error ) != 1 )
#endif
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
			 "%s: unable to create parent path.",
			 function );

			goto on_error;
		}
	}
	if( libvhdi_file_initialize(
	     parent_file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize parent input file.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libvhdi_file_open_wide(
	     *parent_file,
	     parent_path,
	     LIBVHDI_OPEN_READ,
	     error ) != 1 )
#else
	if( libvhdi_file_open(
	     *parent_file,
	     parent_path,
	     LIBVHDI_OPEN_READ,
	     error ) != 1 )
#endif
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open parent input file: %" PRIs_SYSTEM ".",
		 function,
		 parent_path );

		goto on_error;
	}
	if( libvhdi_file_set_parent_file(
	     file,
	     *parent_file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set parent input file.",
		 function );

		goto on_error;
	}
	if( ( basename_length != 0 )
	 && ( parent_path != NULL ) )
	{
		memory_free(
		 parent_path );

		parent_path = NULL;
	}
	if( parent_filename != NULL )
	{
		memory_free(
		 parent_filename );

		parent_filename = NULL;
	}
	return( 1 );

on_error:
	if( *parent_file != NULL )
	{
		libvhdi_file_free(
		 parent_file,
		 NULL );
	}
	if( ( basename_length != 0 )
	 && ( parent_path != NULL ) )
	{
		memory_free(
		 parent_path );
	}
	if( parent_filename != NULL )
	{
		memory_free(
		 parent_filename );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int vhdi_test_file_close_source(
     libvhdi_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "vhdi_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( libvhdi_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( libvhdi_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libvhdi_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libvhdi_file_t *file            = NULL;
	int result                      = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libvhdi_file_initialize(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_file_free(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_file_initialize(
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

	file = (libvhdi_file_t *) 0x12345678UL;

	result = libvhdi_file_initialize(
	          &file,
	          &error );

	file = NULL;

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
		/* Test libvhdi_file_initialize with malloc failing
		 */
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_file_initialize(
		          &file,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				libvhdi_file_free(
				 &file,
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
			 "file",
			 file );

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
		/* Test libvhdi_file_initialize with memset failing
		 */
		vhdi_test_memset_attempts_before_fail = test_number;

		result = libvhdi_file_initialize(
		          &file,
		          &error );

		if( vhdi_test_memset_attempts_before_fail != -1 )
		{
			vhdi_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				libvhdi_file_free(
				 &file,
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
			 "file",
			 file );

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
	if( file != NULL )
	{
		libvhdi_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_file_free function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvhdi_file_free(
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

/* Tests the libvhdi_file_open function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libvhdi_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = vhdi_test_file_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_file_initialize(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvhdi_file_open(
	          file,
	          narrow_source,
	          LIBVHDI_OPEN_READ,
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
	result = libvhdi_file_open(
	          file,
	          narrow_source,
	          LIBVHDI_OPEN_READ,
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
	result = libvhdi_file_free(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libvhdi_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvhdi_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libvhdi_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = vhdi_test_file_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_file_initialize(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvhdi_file_open_wide(
	          file,
	          wide_source,
	          LIBVHDI_OPEN_READ,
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
	result = libvhdi_file_open_wide(
	          file,
	          wide_source,
	          LIBVHDI_OPEN_READ,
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
	result = libvhdi_file_free(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libvhdi_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libvhdi_file_close function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvhdi_file_close(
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

/* Tests the libvhdi_file_open and libvhdi_file_close functions
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libvhdi_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libvhdi_file_initialize(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvhdi_file_open_wide(
	          file,
	          source,
	          LIBVHDI_OPEN_READ,
	          &error );
#else
	result = libvhdi_file_open(
	          file,
	          source,
	          LIBVHDI_OPEN_READ,
	          &error );
#endif

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_file_close(
	          file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvhdi_file_open_wide(
	          file,
	          source,
	          LIBVHDI_OPEN_READ,
	          &error );
#else
	result = libvhdi_file_open(
	          file,
	          source,
	          LIBVHDI_OPEN_READ,
	          &error );
#endif

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvhdi_file_close(
	          file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libvhdi_file_free(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libvhdi_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvhdi_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_signal_abort(
     libvhdi_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_signal_abort(
	          file,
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
	result = libvhdi_file_signal_abort(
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

/* Tests the libvhdi_file_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_read_buffer(
     libvhdi_file_t *file )
{
	uint8_t buffer[ 16 ];

	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;

	/* Determine size
	 */
	offset = libvhdi_file_seek_offset(
	          file,
	          0,
	          SEEK_END,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	/* Reset offset to 0
	 */
	offset = libvhdi_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( size > 16 )
	{
		read_count = libvhdi_file_read_buffer(
		              file,
		              buffer,
		              16,
		              &error );

		VHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 16 );

		VHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
/* TODO read on size boundary */
/* TODO read beyond size boundary */

	/* Reset offset to 0
	 */
	offset = libvhdi_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libvhdi_file_read_buffer(
	              NULL,
	              buffer,
	              16,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvhdi_file_read_buffer(
	              file,
	              NULL,
	              16,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvhdi_file_read_buffer(
	              file,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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

/* Tests the libvhdi_file_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_seek_offset(
     libvhdi_file_t *file )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libvhdi_file_seek_offset(
	          file,
	          0,
	          SEEK_END,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libvhdi_file_seek_offset(
	          file,
	          1024,
	          SEEK_SET,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libvhdi_file_seek_offset(
	          file,
	          -512,
	          SEEK_CUR,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libvhdi_file_seek_offset(
	          file,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libvhdi_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libvhdi_file_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libvhdi_file_seek_offset(
	          file,
	          -1,
	          SEEK_SET,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libvhdi_file_seek_offset(
	          file,
	          -1,
	          SEEK_CUR,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libvhdi_file_seek_offset(
	          file,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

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

/* Tests the libvhdi_file_get_offset function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_offset(
     libvhdi_file_t *file )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_offset(
	          file,
	          &offset,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_file_get_offset(
	          NULL,
	          &offset,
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

	result = libvhdi_file_get_offset(
	          file,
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

/* Tests the libvhdi_file_get_media_size function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_media_size(
     libvhdi_file_t *file )
{
	libcerror_error_t *error = NULL;
	size64_t media_size      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_media_size(
	          file,
	          &media_size,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_file_get_media_size(
	          NULL,
	          &media_size,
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

	result = libvhdi_file_get_media_size(
	          file,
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

/* Tests the libvhdi_file_get_disk_type function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_disk_type(
     libvhdi_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t disk_type       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_disk_type(
	          file,
	          &disk_type,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_file_get_disk_type(
	          NULL,
	          &disk_type,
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

	result = libvhdi_file_get_disk_type(
	          file,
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

/* Tests the libvhdi_file_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_identifier(
     libvhdi_file_t *file )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_file_get_identifier(
	          NULL,
	          guid_data,
	          16,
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

	result = libvhdi_file_get_identifier(
	          file,
	          NULL,
	          16,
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

	result = libvhdi_file_get_identifier(
	          file,
	          guid_data,
	          0,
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

/* TODO fix
	result = libvhdi_file_get_identifier(
	          file,
	          guid_data,
	          (size_t) SSIZE_MAX + 1,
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
*/

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvhdi_file_get_parent_identifier function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_parent_identifier(
     libvhdi_file_t *file )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_parent_identifier(
	          file,
	          guid_data,
	          16,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvhdi_file_get_parent_identifier(
	          NULL,
	          guid_data,
	          16,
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

/* TODO fix
	result = libvhdi_file_get_parent_identifier(
	          file,
	          NULL,
	          16,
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

	result = libvhdi_file_get_parent_identifier(
	          file,
	          guid_data,
	          0,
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

	result = libvhdi_file_get_parent_identifier(
	          file,
	          guid_data,
	          (size_t) SSIZE_MAX + 1,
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
*/

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvhdi_file_get_utf8_parent_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_utf8_parent_filename_size(
     libvhdi_file_t *file )
{
	libcerror_error_t *error             = NULL;
	size_t utf8_parent_filename_size     = 0;
	int result                           = 0;
	int utf8_parent_filename_size_is_set = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_utf8_parent_filename_size(
	          file,
	          &utf8_parent_filename_size,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_parent_filename_size_is_set = result;

	/* Test error cases
	 */
	result = libvhdi_file_get_utf8_parent_filename_size(
	          NULL,
	          &utf8_parent_filename_size,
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

	if( utf8_parent_filename_size_is_set != 0 )
	{
		result = libvhdi_file_get_utf8_parent_filename_size(
		          file,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvhdi_file_get_utf8_parent_filename function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_utf8_parent_filename(
     libvhdi_file_t *file )
{
	uint8_t utf8_parent_filename[ 512 ];

	libcerror_error_t *error        = NULL;
	int result                      = 0;
	int utf8_parent_filename_is_set = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_utf8_parent_filename(
	          file,
	          utf8_parent_filename,
	          512,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_parent_filename_is_set = result;

	/* Test error cases
	 */
	result = libvhdi_file_get_utf8_parent_filename(
	          NULL,
	          utf8_parent_filename,
	          512,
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

	if( utf8_parent_filename_is_set != 0 )
	{
		result = libvhdi_file_get_utf8_parent_filename(
		          file,
		          NULL,
		          512,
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

		result = libvhdi_file_get_utf8_parent_filename(
		          file,
		          utf8_parent_filename,
		          0,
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

		result = libvhdi_file_get_utf8_parent_filename(
		          file,
		          utf8_parent_filename,
		          (size_t) SSIZE_MAX + 1,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvhdi_file_get_utf16_parent_filename_size function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_utf16_parent_filename_size(
     libvhdi_file_t *file )
{
	libcerror_error_t *error              = NULL;
	size_t utf16_parent_filename_size     = 0;
	int result                            = 0;
	int utf16_parent_filename_size_is_set = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_utf16_parent_filename_size(
	          file,
	          &utf16_parent_filename_size,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_parent_filename_size_is_set = result;

	/* Test error cases
	 */
	result = libvhdi_file_get_utf16_parent_filename_size(
	          NULL,
	          &utf16_parent_filename_size,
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

	if( utf16_parent_filename_size_is_set != 0 )
	{
		result = libvhdi_file_get_utf16_parent_filename_size(
		          file,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvhdi_file_get_utf16_parent_filename function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_utf16_parent_filename(
     libvhdi_file_t *file )
{
	uint16_t utf16_parent_filename[ 512 ];

	libcerror_error_t *error         = NULL;
	int result                       = 0;
	int utf16_parent_filename_is_set = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_utf16_parent_filename(
	          file,
	          utf16_parent_filename,
	          512,
	          &error );

	VHDI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_parent_filename_is_set = result;

	/* Test error cases
	 */
	result = libvhdi_file_get_utf16_parent_filename(
	          NULL,
	          utf16_parent_filename,
	          512,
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

	if( utf16_parent_filename_is_set != 0 )
	{
		result = libvhdi_file_get_utf16_parent_filename(
		          file,
		          NULL,
		          512,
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

		result = libvhdi_file_get_utf16_parent_filename(
		          file,
		          utf16_parent_filename,
		          0,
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

		result = libvhdi_file_get_utf16_parent_filename(
		          file,
		          utf16_parent_filename,
		          (size_t) SSIZE_MAX + 1,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Calculates a VHD ones-complement checksum over data
 */
static uint32_t vhdi_test_file_calculate_vhd_checksum(
                 const uint8_t *data,
                 size_t data_size )
{
	size_t data_offset = 0;
	uint32_t checksum  = 0;

	for( data_offset = 0;
	     data_offset < data_size;
	     data_offset++ )
	{
		checksum += data[ data_offset ];
	}
	return( ~checksum );
}

/* Generates a minimal fixed VHD image in memory (8192 bytes media + 512 bytes footer)
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *vhdi_test_file_generate_vhd_fixed(
                 const uint8_t *guid,
                 size_t *data_size )
{
	uint8_t *data     = NULL;
	uint8_t *footer   = NULL;
	size_t total_size = 8192 + 512;
	uint32_t checksum = 0;

	if( ( guid == NULL )
	 || ( data_size == NULL ) )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    total_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     total_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* Sector 0 = 0xaa, Sector 1 = 0xbb, Sector 8 (block 1) = 0xdd
	 */
	if( memory_set(
	     data,
	     0xaa,
	     512 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	if( memory_set(
	     &( data[ 512 ] ),
	     0xbb,
	     512 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	if( memory_set(
	     &( data[ 4096 ] ),
	     0xdd,
	     512 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	footer = &( data[ 8192 ] );

	if( memory_copy(
	     footer,
	     "conectix",
	     8 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* Features = 2, format version = 0x00010000
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 8 ] ),
	 2 );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 12 ] ),
	 0x00010000UL );
	/* Data offset = 0xffffffffffffffff (fixed disk)
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 16 ] ),
	 (uint64_t) 0xffffffffffffffffULL );
	/* Original size and current size = 8192
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 40 ] ),
	 (uint64_t) 8192 );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 48 ] ),
	 (uint64_t) 8192 );
	/* Disk type = 2 (fixed)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 60 ] ),
	 LIBVHDI_DISK_TYPE_FIXED );

	if( memory_copy(
	     &( footer[ 68 ] ),
	     guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	checksum = vhdi_test_file_calculate_vhd_checksum(
	            footer,
	            512 );

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 checksum );

	*data_size = total_size;

	return( data );
}

/* Generates a minimal differential VHD image in memory (8192 bytes media, 4096 byte blocks)
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *vhdi_test_file_generate_vhd_differential(
                 const uint8_t *guid,
                 const uint8_t *parent_guid,
                 size_t *data_size )
{
	const char *parent_name = "parent.vhd";
	uint8_t *data           = NULL;
	uint8_t *ddh            = NULL;
	uint8_t *footer         = NULL;
	size_t char_index       = 0;
	size_t total_size       = 512 + 1024 + 512 + 512 + 4096 + 512;
	uint32_t checksum       = 0;

	if( ( guid == NULL )
	 || ( parent_guid == NULL )
	 || ( data_size == NULL ) )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    total_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     total_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* Footer copy at offset 0
	 */
	footer = data;

	if( memory_copy(
	     footer,
	     "conectix",
	     8 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 8 ] ),
	 2 );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 12 ] ),
	 0x00010000UL );
	/* Next header (dynamic disk header) at offset 512
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 16 ] ),
	 (uint64_t) 512 );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 40 ] ),
	 (uint64_t) 8192 );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 48 ] ),
	 (uint64_t) 8192 );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 60 ] ),
	 LIBVHDI_DISK_TYPE_DIFFERENTIAL );

	if( memory_copy(
	     &( footer[ 68 ] ),
	     guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	checksum = vhdi_test_file_calculate_vhd_checksum(
	            footer,
	            512 );

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 checksum );

	/* Copy footer to end of file
	 */
	if( memory_copy(
	     &( data[ total_size - 512 ] ),
	     footer,
	     512 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* Dynamic disk header at offset 512 (1024 bytes)
	 */
	ddh = &( data[ 512 ] );

	if( memory_copy(
	     ddh,
	     "cxsparse",
	     8 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	byte_stream_copy_from_uint64_big_endian(
	 &( ddh[ 8 ] ),
	 (uint64_t) 0xffffffffffffffffULL );
	/* Table offset = 1536
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( ddh[ 16 ] ),
	 (uint64_t) 1536 );
	/* Header version = 0x00010000
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( ddh[ 24 ] ),
	 0x00010000UL );
	/* Max table entries = 2, block size = 4096
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( ddh[ 28 ] ),
	 2 );
	byte_stream_copy_from_uint32_big_endian(
	 &( ddh[ 32 ] ),
	 4096 );

	if( memory_copy(
	     &( ddh[ 40 ] ),
	     parent_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* Parent unicode name (UTF-16BE) at offset 64
	 */
	for( char_index = 0;
	     parent_name[ char_index ] != 0;
	     char_index++ )
	{
		ddh[ 64 + ( char_index * 2 ) ]     = 0;
		ddh[ 64 + ( char_index * 2 ) + 1 ] = (uint8_t) parent_name[ char_index ];
	}
	checksum = vhdi_test_file_calculate_vhd_checksum(
	            ddh,
	            1024 );

	byte_stream_copy_from_uint32_big_endian(
	 &( ddh[ 36 ] ),
	 checksum );

	/* BAT at offset 1536 (512 bytes):
	 * Block 0 at sector 4 (offset 2048), Block 1 unallocated (0xffffffff)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 1536 ] ),
	 4 );
	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 1540 ] ),
	 0xffffffffUL );

	/* Block 0 sector bitmap at offset 2048 (512 bytes):
	 * Only sector 0 allocated (0x80 = bit 7 set), sectors 1..3 unallocated
	 */
	data[ 2048 ] = 0x80;

	/* Block 0 data starts at offset 2560: sector 0 = 0xcc
	 */
	if( memory_set(
	     &( data[ 2560 ] ),
	     0xcc,
	     512 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	*data_size = total_size;

	return( data );
}

/* Tests the libvhdi_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_open_file_io_handle(
     void )
{
	uint8_t guid[ 16 ] = {
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x01 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvhdi_file_t *file             = NULL;
	uint8_t *data                    = NULL;
	size_t data_size                 = 0;
	int result                       = 0;

	/* Initialize test
	 */
	data = vhdi_test_file_generate_vhd_fixed(
	        guid,
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_initialize(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libvhdi_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBVHDI_OPEN_WRITE,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular case with closed file_io_handle (opened inside library)
	 */
	result = libvhdi_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already open
	 */
	result = libvhdi_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_close(
	          file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libvhdi_file_free(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libvhdi_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* Tests the libvhdi_file_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_read_buffer_at_offset(
     libvhdi_file_t *file )
{
	uint8_t buffer[ 512 ];

	libcerror_error_t *error = NULL;
	ssize_t read_count       = 0;

	/* Test regular cases
	 */
	read_count = libvhdi_file_read_buffer_at_offset(
	              file,
	              buffer,
	              512,
	              0,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libvhdi_file_read_buffer_at_offset(
	              file,
	              buffer,
	              512,
	              512,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libvhdi_file_read_buffer_at_offset(
	              NULL,
	              buffer,
	              512,
	              0,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvhdi_file_read_buffer_at_offset(
	              file,
	              NULL,
	              512,
	              0,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvhdi_file_read_buffer_at_offset(
	              file,
	              buffer,
	              512,
	              -1,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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

/* Tests the libvhdi_file_get_file_type function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_file_type(
     libvhdi_file_t *file )
{
	libcerror_error_t *error = NULL;
	int file_type            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_file_type(
	          file,
	          &file_type,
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
	result = libvhdi_file_get_file_type(
	          NULL,
	          &file_type,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_get_file_type(
	          file,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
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

/* Tests the libvhdi_file_get_format_version function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_format_version(
     libvhdi_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint16_t major_version   = 0;
	uint16_t minor_version   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_format_version(
	          file,
	          &major_version,
	          &minor_version,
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
	result = libvhdi_file_get_format_version(
	          NULL,
	          &major_version,
	          &minor_version,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_get_format_version(
	          file,
	          NULL,
	          &minor_version,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_get_format_version(
	          file,
	          &major_version,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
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

/* Tests the libvhdi_file_get_bytes_per_sector function
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_get_bytes_per_sector(
     libvhdi_file_t *file )
{
	libcerror_error_t *error  = NULL;
	uint32_t bytes_per_sector = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libvhdi_file_get_bytes_per_sector(
	          file,
	          &bytes_per_sector,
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
	result = libvhdi_file_get_bytes_per_sector(
	          NULL,
	          &bytes_per_sector,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_get_bytes_per_sector(
	          file,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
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

/* Tests libvhdi_file_set_parent_file, differential reads, and parent getters
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_set_parent_file(
     void )
{
	uint8_t child_guid[ 16 ] = {
		0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22 };
	uint8_t parent_guid[ 16 ] = {
		0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11 };
	uint8_t wrong_guid[ 16 ] = {
		0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33 };

	uint8_t buffer[ 1024 ];
	uint8_t guid_data[ 16 ];
	uint8_t utf8_filename[ 64 ];
	uint16_t utf16_filename[ 64 ];

	libbfio_handle_t *child_io_handle  = NULL;
	libbfio_handle_t *parent_io_handle = NULL;
	libbfio_handle_t *wrong_io_handle  = NULL;
	libcerror_error_t *error           = NULL;
	libvhdi_file_t *child_file         = NULL;
	libvhdi_file_t *parent_file        = NULL;
	libvhdi_file_t *wrong_file         = NULL;
	uint8_t *child_data                = NULL;
	uint8_t *parent_data               = NULL;
	uint8_t *wrong_data                = NULL;
	size_t child_data_size             = 0;
	size_t parent_data_size            = 0;
	size_t string_size                 = 0;
	size_t wrong_data_size             = 0;
	ssize_t read_count                 = 0;
	int result                         = 0;

	/* Initialize synthetic Fixed parent, Differential child, and mismatched Fixed image
	 */
	parent_data = vhdi_test_file_generate_vhd_fixed(
	               parent_guid,
	               &parent_data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_data",
	 parent_data );

	child_data = vhdi_test_file_generate_vhd_differential(
	              child_guid,
	              parent_guid,
	              &child_data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "child_data",
	 child_data );

	wrong_data = vhdi_test_file_generate_vhd_fixed(
	              wrong_guid,
	              &wrong_data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "wrong_data",
	 wrong_data );

	result = vhdi_test_open_file_io_handle(
	          &parent_io_handle,
	          parent_data,
	          parent_data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_open_file_io_handle(
	          &child_io_handle,
	          child_data,
	          child_data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_open_file_io_handle(
	          &wrong_io_handle,
	          wrong_data,
	          wrong_data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_initialize(
	          &parent_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_open_file_io_handle(
	          parent_file,
	          parent_io_handle,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_initialize(
	          &child_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_open_file_io_handle(
	          child_file,
	          child_io_handle,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_initialize(
	          &wrong_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_open_file_io_handle(
	          wrong_file,
	          wrong_io_handle,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test fixed VHD reading
	 */
	read_count = libvhdi_file_read_buffer_at_offset(
	              parent_file,
	              buffer,
	              512,
	              0,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	VHDI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 0xaa );

	/* Test differential parent metadata getters
	 */
	result = libvhdi_file_get_parent_identifier(
	          child_file,
	          guid_data,
	          16,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          guid_data,
	          parent_guid,
	          16 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvhdi_file_get_utf8_parent_filename_size(
	          child_file,
	          &string_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 11 );

	result = libvhdi_file_get_utf8_parent_filename(
	          child_file,
	          utf8_filename,
	          64,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_get_utf16_parent_filename_size(
	          child_file,
	          &string_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 11 );

	result = libvhdi_file_get_utf16_parent_filename(
	          child_file,
	          utf16_filename,
	          64,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_parent_file error cases
	 */
	result = libvhdi_file_set_parent_file(
	          NULL,
	          parent_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_set_parent_file(
	          parent_file,
	          parent_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_set_parent_file(
	          child_file,
	          NULL,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_set_parent_file(
	          child_file,
	          wrong_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_parent_file regular case
	 */
	result = libvhdi_file_set_parent_file(
	          child_file,
	          parent_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test parent already set
	 */
	result = libvhdi_file_set_parent_file(
	          child_file,
	          parent_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Read across allocated sector 0 (0xcc) and unallocated sector 1 (parent 0xbb)
	 */
	read_count = libvhdi_file_read_buffer_at_offset(
	              child_file,
	              buffer,
	              1024,
	              0,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 1024 );

	VHDI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 0xcc );

	VHDI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 512 ]",
	 buffer[ 512 ],
	 0xbb );

	/* Read from unallocated block 1 (offset 4096 -> parent 0xdd)
	 */
	read_count = libvhdi_file_read_buffer_at_offset(
	              child_file,
	              buffer,
	              512,
	              4096,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	VHDI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 0xdd );

	/* Clean up
	 */
	result = libvhdi_file_free(
	          &child_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_free(
	          &parent_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_free(
	          &wrong_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_close_file_io_handle(
	          &child_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_close_file_io_handle(
	          &parent_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_close_file_io_handle(
	          &wrong_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 child_data );
	memory_free(
	 parent_data );
	memory_free(
	 wrong_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( child_file != NULL )
	{
		libvhdi_file_free(
		 &child_file,
		 NULL );
	}
	if( parent_file != NULL )
	{
		libvhdi_file_free(
		 &parent_file,
		 NULL );
	}
	if( wrong_file != NULL )
	{
		libvhdi_file_free(
		 &wrong_file,
		 NULL );
	}
	if( child_io_handle != NULL )
	{
		libbfio_handle_free(
		 &child_io_handle,
		 NULL );
	}
	if( parent_io_handle != NULL )
	{
		libbfio_handle_free(
		 &parent_io_handle,
		 NULL );
	}
	if( wrong_io_handle != NULL )
	{
		libbfio_handle_free(
		 &wrong_io_handle,
		 NULL );
	}
	if( child_data != NULL )
	{
		memory_free(
		 child_data );
	}
	if( parent_data != NULL )
	{
		memory_free(
		 parent_data );
	}
	if( wrong_data != NULL )
	{
		memory_free(
		 wrong_data );
	}
	return( 0 );
}

/* Calculates the CRC-32C of data
 * Returns the checksum
 */
static uint32_t vhdi_test_file_calculate_crc32(
                 const uint8_t *data,
                 size_t data_size )
{
	size_t data_offset = 0;
	uint32_t checksum  = 0xffffffffUL;
	uint8_t bit_index  = 0;

	for( data_offset = 0;
	     data_offset < data_size;
	     data_offset++ )
	{
		checksum ^= data[ data_offset ];

		for( bit_index = 0;
		     bit_index < 8;
		     bit_index++ )
		{
			if( ( checksum & 1 ) != 0 )
			{
				checksum = ( checksum >> 1 ) ^ 0x82f63b78UL;
			}
			else
			{
				checksum >>= 1;
			}
		}
	}
	return( checksum ^ 0xffffffffUL );
}

/* Sets the checksum of a VHDX region table
 */
static void vhdi_test_file_set_region_table_checksum(
             uint8_t *data )
{
	uint32_t checksum = 0;

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 0 );

	checksum = vhdi_test_file_calculate_crc32(
	            data,
	            65536 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 checksum );
}

/* Generates a VHDX image with 512 byte sectors, 1 MiB blocks and a 4 MiB media size
 *
 * Block 0 is fully present with 0xaa in sector 0 and 0xbb in sector 1 (pattern added),
 * block 1 is not present and block 2 of a differential image is partially present
 * with only sector 0 (0xcc) stored in the image
 *
 * The file parameters flags are: 0 => dynamic, 1 => fixed and 2 => differential
 *
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *vhdi_test_file_generate_vhdx(
                 uint32_t file_parameters_flags,
                 uint8_t pattern,
                 size_t *data_size )
{
	static const uint8_t item_identifiers[ 6 ][ 16 ] = {
		{ 0x37, 0x67, 0xa1, 0xca, 0x36, 0xfa, 0x43, 0x4d, 0xb3, 0xb6, 0x33, 0xf0, 0xaa, 0x44, 0xe7, 0x6b },
		{ 0x24, 0x42, 0xa5, 0x2f, 0x1b, 0xcd, 0x76, 0x48, 0xb2, 0x11, 0x5d, 0xbe, 0xd8, 0x3b, 0xf4, 0xb8 },
		{ 0x1d, 0xbf, 0x41, 0x81, 0x6f, 0xa9, 0x09, 0x47, 0xba, 0x47, 0xf2, 0x33, 0xa8, 0xfa, 0xab, 0x5f },
		{ 0xc7, 0x48, 0xa3, 0xcd, 0x5d, 0x44, 0x71, 0x44, 0x9c, 0xc9, 0xe9, 0x88, 0x52, 0x51, 0xc5, 0x56 },
		{ 0xab, 0x12, 0xca, 0xbe, 0xe6, 0xb2, 0x23, 0x45, 0x93, 0xef, 0xc3, 0x09, 0xe0, 0x00, 0xc7, 0x46 },
		{ 0x2d, 0x5f, 0xd3, 0xa8, 0x0b, 0xb3, 0x4d, 0x45, 0xab, 0xf7, 0xd3, 0xd8, 0x48, 0x34, 0xab, 0x0c } };

	static const uint8_t region_identifiers[ 2 ][ 16 ] = {
		{ 0x06, 0xa2, 0x7c, 0x8b, 0x90, 0x47, 0x9a, 0x4b, 0xb8, 0xfe, 0x57, 0x5f, 0x05, 0x0f, 0x88, 0x6e },
		{ 0x66, 0x77, 0xc2, 0x2d, 0x23, 0xf6, 0x00, 0x42, 0x9d, 0x64, 0x11, 0x5e, 0x9b, 0xfd, 0x4a, 0x08 } };

	static const uint8_t parent_locator_type[ 16 ] = {
		0xb7, 0xef, 0x4a, 0xb0, 0x9e, 0xd1, 0x81, 0x4a, 0xb7, 0x89, 0x25, 0xb8, 0xe9, 0x44, 0x59, 0x13 };

	static const uint32_t item_sizes[ 6 ] = {
		8, 8, 4, 4, 16, 0 };

	const char *keys[ 2 ]   = { "parent_linkage", "relative_path" };
	const char *values[ 2 ] = { "{00010203-0405-0607-0809-0a0b0c0d0e0f}", ".\\parent.vhdx" };

	uint8_t *data           = NULL;
	uint8_t *entry_data     = NULL;
	uint8_t *item_data      = NULL;
	size_t data_offset      = 0;
	size_t item_offset      = 0;
	size_t total_size       = 4 * 1048576;
	size_t value_index      = 0;
	int byte_index          = 0;
	int entry_index         = 0;
	int number_of_items     = 5;

	data = (uint8_t *) memory_allocate(
	                    total_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     total_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* File type identifier
	 */
	for( byte_index = 0;
	     byte_index < 8;
	     byte_index++ )
	{
		data[ byte_index ] = (uint8_t) "vhdxfile"[ byte_index ];
	}
	/* Image headers at 64 KiB and 128 KiB, the data write identifier is
	 * the GUID 00010203-0405-0607-0809-0a0b0c0d0e0f with the pattern added
	 */
	for( entry_index = 1;
	     entry_index <= 2;
	     entry_index++ )
	{
		entry_data = &( data[ entry_index * 65536 ] );

		entry_data[ 0 ] = (uint8_t) 'h';
		entry_data[ 1 ] = (uint8_t) 'e';
		entry_data[ 2 ] = (uint8_t) 'a';
		entry_data[ 3 ] = (uint8_t) 'd';
		entry_data[ 8 ] = (uint8_t) entry_index;

		for( byte_index = 0;
		     byte_index < 16;
		     byte_index++ )
		{
			entry_data[ 32 + byte_index ] = (uint8_t) ( byte_index + pattern );
		}
		/* The GUID is stored in little-endian
		 */
		entry_data[ 32 ] = (uint8_t) ( 3 + pattern );
		entry_data[ 33 ] = (uint8_t) ( 2 + pattern );
		entry_data[ 34 ] = (uint8_t) ( 1 + pattern );
		entry_data[ 35 ] = (uint8_t) ( 0 + pattern );
		entry_data[ 36 ] = (uint8_t) ( 5 + pattern );
		entry_data[ 37 ] = (uint8_t) ( 4 + pattern );
		entry_data[ 38 ] = (uint8_t) ( 7 + pattern );
		entry_data[ 39 ] = (uint8_t) ( 6 + pattern );

		/* Format version
		 */
		entry_data[ 66 ] = 1;
	}
	/* Region tables at 192 KiB and 256 KiB
	 */
	for( entry_index = 3;
	     entry_index <= 4;
	     entry_index++ )
	{
		entry_data = &( data[ entry_index * 65536 ] );

		entry_data[ 0 ] = (uint8_t) 'r';
		entry_data[ 1 ] = (uint8_t) 'e';
		entry_data[ 2 ] = (uint8_t) 'g';
		entry_data[ 3 ] = (uint8_t) 'i';
		entry_data[ 8 ] = 2;

		for( value_index = 0;
		     value_index < 2;
		     value_index++ )
		{
			for( byte_index = 0;
			     byte_index < 16;
			     byte_index++ )
			{
				entry_data[ 16 + ( value_index * 32 ) + byte_index ] = region_identifiers[ value_index ][ byte_index ];
			}
			/* Metadata region at 320 KiB and BAT region at 448 KiB
			 */
			byte_stream_copy_from_uint64_little_endian(
			 &( entry_data[ 32 + ( value_index * 32 ) ] ),
			 (uint64_t) ( 5 + ( value_index * 2 ) ) * 65536 );

			byte_stream_copy_from_uint32_little_endian(
			 &( entry_data[ 40 + ( value_index * 32 ) ] ),
			 65536 );
		}
		vhdi_test_file_set_region_table_checksum(
		 entry_data );
	}
	/* Metadata table at 320 KiB with the items at 384 KiB
	 */
	entry_data = &( data[ 5 * 65536 ] );

	for( byte_index = 0;
	     byte_index < 8;
	     byte_index++ )
	{
		entry_data[ byte_index ] = (uint8_t) "metadata"[ byte_index ];
	}
	if( ( file_parameters_flags & 2 ) != 0 )
	{
		number_of_items = 6;
	}
	entry_data[ 10 ] = (uint8_t) number_of_items;

	item_offset = 65536;

	for( entry_index = 0;
	     entry_index < number_of_items;
	     entry_index++ )
	{
		for( byte_index = 0;
		     byte_index < 16;
		     byte_index++ )
		{
			entry_data[ 32 + ( entry_index * 32 ) + byte_index ] = item_identifiers[ entry_index ][ byte_index ];
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( entry_data[ 48 + ( entry_index * 32 ) ] ),
		 (uint32_t) item_offset );

		byte_stream_copy_from_uint32_little_endian(
		 &( entry_data[ 52 + ( entry_index * 32 ) ] ),
		 item_sizes[ entry_index ] );

		item_offset += 64;
	}
	item_data = &( data[ 6 * 65536 ] );

	/* File parameters, virtual disk size, logical and physical sector size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 item_data,
	 1048576 );
	byte_stream_copy_from_uint32_little_endian(
	 &( item_data[ 4 ] ),
	 file_parameters_flags );
	byte_stream_copy_from_uint64_little_endian(
	 &( item_data[ 64 ] ),
	 (uint64_t) 4 * 1048576 );
	byte_stream_copy_from_uint32_little_endian(
	 &( item_data[ 128 ] ),
	 512 );
	byte_stream_copy_from_uint32_little_endian(
	 &( item_data[ 192 ] ),
	 4096 );

	/* Virtual disk identifier
	 */
	for( byte_index = 0;
	     byte_index < 16;
	     byte_index++ )
	{
		item_data[ 256 + byte_index ] = (uint8_t) ( 0x40 + byte_index );
	}
	if( ( file_parameters_flags & 2 ) != 0 )
	{
		/* Parent locator with 2 entries and UTF-16 little-endian strings
		 */
		item_data = &( data[ ( 6 * 65536 ) + 320 ] );

		for( byte_index = 0;
		     byte_index < 16;
		     byte_index++ )
		{
			item_data[ byte_index ] = parent_locator_type[ byte_index ];
		}
		item_data[ 18 ] = 2;
		data_offset       = 20 + ( 2 * 12 );

		for( entry_index = 0;
		     entry_index < 2;
		     entry_index++ )
		{
			entry_data = &( item_data[ 20 + ( entry_index * 12 ) ] );

			byte_stream_copy_from_uint32_little_endian(
			 entry_data,
			 (uint32_t) data_offset );

			for( value_index = 0;
			     keys[ entry_index ][ value_index ] != 0;
			     value_index++ )
			{
				item_data[ data_offset ] = (uint8_t) keys[ entry_index ][ value_index ];
				data_offset             += 2;
			}
			byte_stream_copy_from_uint16_little_endian(
			 &( entry_data[ 8 ] ),
			 (uint16_t) ( value_index * 2 ) );

			byte_stream_copy_from_uint32_little_endian(
			 &( entry_data[ 4 ] ),
			 (uint32_t) data_offset );

			for( value_index = 0;
			     values[ entry_index ][ value_index ] != 0;
			     value_index++ )
			{
				item_data[ data_offset ] = (uint8_t) values[ entry_index ][ value_index ];
				data_offset             += 2;
			}
			byte_stream_copy_from_uint16_little_endian(
			 &( entry_data[ 10 ] ),
			 (uint16_t) ( value_index * 2 ) );
		}
		/* Size of the parent locator item
		 */
		byte_stream_copy_from_uint32_little_endian(
		 &( data[ ( 5 * 65536 ) + 52 + ( 5 * 32 ) ] ),
		 (uint32_t) data_offset );
	}
	/* BAT at 448 KiB: block 0 is fully present at 1 MiB
	 */
	entry_data = &( data[ 7 * 65536 ] );

	byte_stream_copy_from_uint64_little_endian(
	 entry_data,
	 (uint64_t) ( 1048576 | 6 ) );

	if( ( file_parameters_flags & 2 ) != 0 )
	{
		/* Block 2 is partially present at 3 MiB and the sector bitmap block
		 * at 2 MiB, which is stored after the 4096 entries of the chunk
		 */
		byte_stream_copy_from_uint64_little_endian(
		 &( entry_data[ 2 * 8 ] ),
		 (uint64_t) ( ( 3 * 1048576 ) | 7 ) );
		byte_stream_copy_from_uint64_little_endian(
		 &( entry_data[ 4096 * 8 ] ),
		 (uint64_t) ( ( 2 * 1048576 ) | 6 ) );

		/* The sector bitmap of a block is 256 bytes of size
		 */
		data[ ( 2 * 1048576 ) + ( 2 * 256 ) ] = 0x01;
	}
	for( byte_index = 0;
	     byte_index < 512;
	     byte_index++ )
	{
		data[ 1048576 + byte_index ]         = (uint8_t) ( 0xaa + pattern );
		data[ 1048576 + 512 + byte_index ]   = (uint8_t) ( 0xbb + pattern );
		data[ ( 3 * 1048576 ) + byte_index ] = 0xcc;
	}
	*data_size = total_size;

	return( data );
}

/* Generates a VHD image of the dynamic disk type
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *vhdi_test_file_generate_vhd_dynamic(
                 size_t *data_size )
{
	uint8_t guid[ 16 ] = {
		0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22 };

	uint8_t *data     = NULL;
	uint8_t *footer   = NULL;
	uint32_t checksum = 0;

	data = vhdi_test_file_generate_vhd_differential(
	        guid,
	        guid,
	        data_size );

	if( data == NULL )
	{
		return( NULL );
	}
	footer = &( data[ *data_size - 512 ] );

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 60 ] ),
	 LIBVHDI_DISK_TYPE_DYNAMIC );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 0 );

	checksum = vhdi_test_file_calculate_vhd_checksum(
	            footer,
	            512 );

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 checksum );

	return( data );
}

/* Sets the media size of a VHD image and updates the checksum of its file footer
 */
static void vhdi_test_file_set_vhd_media_size(
             uint8_t *data,
             size_t data_size,
             uint64_t media_size )
{
	uint8_t *footer = &( data[ data_size - 512 ] );

	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 40 ] ),
	 media_size );
	byte_stream_copy_from_uint64_big_endian(
	 &( footer[ 48 ] ),
	 media_size );
	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 0 );

	byte_stream_copy_from_uint32_big_endian(
	 &( footer[ 64 ] ),
	 vhdi_test_file_calculate_vhd_checksum(
	  footer,
	  512 ) );
}

/* Opens a file of test data
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_file_open_data(
            libvhdi_file_t **file,
            libbfio_handle_t **file_io_handle,
            uint8_t *data,
            size_t data_size,
            libcerror_error_t **error )
{
	if( vhdi_test_open_file_io_handle(
	     file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libvhdi_file_initialize(
	     file,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libvhdi_file_open_file_io_handle(
	     *file,
	     *file_io_handle,
	     LIBVHDI_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libvhdi_file_free(
		 file,
		 NULL );
	}
	libbfio_handle_free(
	 file_io_handle,
	 NULL );

	return( -1 );
}

/* Frees a file of test data
 */
static void vhdi_test_file_free_data(
             libvhdi_file_t **file,
             libbfio_handle_t **file_io_handle )
{
	if( *file != NULL )
	{
		libvhdi_file_free(
		 file,
		 NULL );
	}
	if( *file_io_handle != NULL )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );
	}
}

/* Reads a single byte at a specific offset
 * Returns the byte value or -1 on error
 */
static int vhdi_test_file_read_byte_at_offset(
            libvhdi_file_t *file,
            off64_t offset,
            libcerror_error_t **error )
{
	uint8_t buffer[ 1 ];

	if( libvhdi_file_read_buffer_at_offset(
	     file,
	     buffer,
	     1,
	     offset,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( (int) buffer[ 0 ] );
}

/* Tests reading VHDX and VHD images
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_read_images(
     void )
{
	uint8_t expected_identifier[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

	uint32_t expected_disk_types[ 3 ] = {
		LIBVHDI_DISK_TYPE_DYNAMIC, LIBVHDI_DISK_TYPE_FIXED, LIBVHDI_DISK_TYPE_DIFFERENTIAL };

	uint8_t buffer[ 1536 ];
	uint8_t guid_data[ 16 ];
	uint8_t utf8_filename[ 32 ];

	libbfio_handle_t *file_io_handle        = NULL;
	libbfio_handle_t *parent_file_io_handle = NULL;
	libcerror_error_t *error                = NULL;
	libvhdi_file_t *file                    = NULL;
	libvhdi_file_t *parent_file             = NULL;
	uint8_t *data                           = NULL;
	uint8_t *parent_data                    = NULL;
	size64_t media_size                     = 0;
	size_t data_size                        = 0;
	size_t parent_data_size                 = 0;
	size_t string_size                      = 0;
	ssize_t read_count                      = 0;
	off64_t offset                          = 0;
	int seek_index                          = 0;
	uint32_t bytes_per_sector               = 0;
	uint32_t file_parameters_flags          = 0;
	uint8_t expected_byte                   = 0;
	uint16_t major_version                  = 0;
	uint16_t minor_version                  = 0;
	uint32_t disk_type                      = 0;
	int file_type                           = 0;
	int header_index                        = 0;
	int result                              = 0;

	parent_data = vhdi_test_file_generate_vhdx(
	               0,
	               0,
	               &parent_data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_data",
	 parent_data );

	result = vhdi_test_file_open_data(
	          &parent_file,
	          &parent_file_io_handle,
	          parent_data,
	          parent_data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( file_parameters_flags = 0;
	     file_parameters_flags <= 2;
	     file_parameters_flags++ )
	{
		data = vhdi_test_file_generate_vhdx(
		        file_parameters_flags,
		        1,
		        &data_size );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "data",
		 data );

		result = vhdi_test_file_open_data(
		          &file,
		          &file_io_handle,
		          data,
		          data_size,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvhdi_file_get_file_type(
		          file,
		          &file_type,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "file_type",
		 file_type,
		 LIBVHDI_FILE_TYPE_VHDX );

		result = libvhdi_file_get_format_version(
		          file,
		          &major_version,
		          &minor_version,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_UINT16(
		 "major_version",
		 major_version,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_UINT16(
		 "minor_version",
		 minor_version,
		 0 );

		result = libvhdi_file_get_disk_type(
		          file,
		          &disk_type,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_UINT32(
		 "disk_type",
		 disk_type,
		 expected_disk_types[ file_parameters_flags ] );

		result = libvhdi_file_get_media_size(
		          file,
		          &media_size,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_UINT64(
		 "media_size",
		 (uint64_t) media_size,
		 (uint64_t) 4 * 1048576 );

		result = libvhdi_file_get_bytes_per_sector(
		          file,
		          &bytes_per_sector,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_UINT32(
		 "bytes_per_sector",
		 bytes_per_sector,
		 512 );

		result = libvhdi_file_get_identifier(
		          file,
		          guid_data,
		          16,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "guid_data[ 0 ]",
		 guid_data[ 0 ],
		 1 );

		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "guid_data[ 15 ]",
		 guid_data[ 15 ],
		 16 );

		result = libvhdi_file_get_parent_identifier(
		          file,
		          guid_data,
		          16,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 ( file_parameters_flags == 2 ) ? 1 : 0 );

		if( file_parameters_flags == 2 )
		{
			result = memory_compare(
			          guid_data,
			          expected_identifier,
			          16 );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = libvhdi_file_get_utf8_parent_filename(
			          file,
			          utf8_filename,
			          32,
			          &error );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = memory_compare(
			          utf8_filename,
			          ".\\parent.vhdx",
			          14 );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = libvhdi_file_get_utf16_parent_filename_size(
			          file,
			          &string_size,
			          &error );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			VHDI_TEST_ASSERT_EQUAL_SIZE(
			 "string_size",
			 string_size,
			 (size_t) 14 );

			/* A differential image cannot be read without its parent
			 */
			read_count = libvhdi_file_read_buffer_at_offset(
			              file,
			              buffer,
			              512,
			              0,
			              &error );

			VHDI_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) -1 );

			VHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			result = libvhdi_file_set_parent_file(
			          file,
			          parent_file,
			          &error );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		/* Read across sectors of block 0
		 */
		read_count = libvhdi_file_read_buffer_at_offset(
		              file,
		              buffer,
		              1536,
		              0,
		              &error );

		VHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 1536 );

		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 0 ]",
		 buffer[ 0 ],
		 0xab );

		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 512 ]",
		 buffer[ 512 ],
		 0xbc );

		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 1024 ]",
		 buffer[ 1024 ],
		 0 );

		result = libvhdi_file_get_offset(
		          file,
		          &offset,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) 1536 );

		/* Block 1 is not present: sparse or stored in the parent, which is also sparse
		 */
		result = vhdi_test_file_read_byte_at_offset(
		          file,
		          1048576,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		/* Read across the boundary of block 1 and block 2
		 */
		read_count = libvhdi_file_read_buffer_at_offset(
		              file,
		              buffer,
		              1536,
		              ( 2 * 1048576 ) - 512,
		              &error );

		VHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 1536 );

		expected_byte = 0;

		if( file_parameters_flags == 2 )
		{
			expected_byte = 0xcc;
		}
		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 512 ]",
		 buffer[ 512 ],
		 expected_byte );

		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 1024 ]",
		 buffer[ 1024 ],
		 0 );

		/* Read at the end of the media
		 */
		read_count = libvhdi_file_read_buffer_at_offset(
		              file,
		              buffer,
		              1536,
		              ( 4 * 1048576 ) - 512,
		              &error );

		VHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 512 );

		read_count = libvhdi_file_read_buffer(
		              file,
		              buffer,
		              1536,
		              &error );

		VHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		VHDI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Seek relative to the end and the current offset
		 */
		offset = libvhdi_file_seek_offset(
		          file,
		          -512,
		          SEEK_END,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) ( 4 * 1048576 ) - 512 );

		offset = libvhdi_file_seek_offset(
		          file,
		          -512,
		          SEEK_CUR,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) ( 4 * 1048576 ) - 1024 );

		for( seek_index = 0;
		     seek_index < 2;
		     seek_index++ )
		{
			/* Unsupported whence and an offset before the start
			 */
			offset = libvhdi_file_seek_offset(
			          file,
			          -1,
			          ( seek_index == 0 ) ? 88 : SEEK_SET,
			          &error );

			VHDI_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 (int64_t) offset,
			 (int64_t) -1 );

			VHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = libvhdi_file_get_offset(
		          file,
		          &offset,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) ( 4 * 1048576 ) - 1024 );

		vhdi_test_file_free_data(
		 &file,
		 &file_io_handle );

		memory_free(
		 data );

		data = NULL;
	}
	/* The image header with the highest sequence number is used
	 */
	for( header_index = 1;
	     header_index <= 2;
	     header_index++ )
	{
		data = vhdi_test_file_generate_vhdx(
		        0,
		        0,
		        &data_size );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "data",
		 data );

		/* Change the data write identifier of one of the image headers
		 * and give it sequence number 3
		 */
		data[ ( header_index * 65536 ) + 8 ]  = 3;
		data[ ( header_index * 65536 ) + 47 ] = 0x77;

		result = vhdi_test_file_open_data(
		          &file,
		          &file_io_handle,
		          data,
		          data_size,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvhdi_file_get_identifier(
		          file,
		          guid_data,
		          16,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "guid_data[ 15 ]",
		 guid_data[ 15 ],
		 0x77 );

		vhdi_test_file_free_data(
		 &file,
		 &file_io_handle );

		memory_free(
		 data );

		data = NULL;
	}
	/* Test a dynamic VHD image
	 */
	data = vhdi_test_file_generate_vhd_dynamic(
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = vhdi_test_file_open_data(
	          &file,
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_file_read_byte_at_offset(
	          file,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0xcc );

	result = vhdi_test_file_read_byte_at_offset(
	          file,
	          512,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vhdi_test_file_read_byte_at_offset(
	          file,
	          4096,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	/* Test a media size of 7680 bytes, which is not a multiple of the block size,
	 * with the second block stored at the start of the file
	 */
	vhdi_test_file_set_vhd_media_size(
	 data,
	 data_size,
	 7680 );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 1540 ] ),
	 0 );

	/* Sector 6 of the second block, after the sector bitmap of 512 bytes
	 */
	data[ 512 + ( 6 * 512 ) ] = 0xdd;

	result = vhdi_test_file_open_data(
	          &file,
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvhdi_file_read_buffer_at_offset(
	              file,
	              buffer,
	              1536,
	              7168,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	VHDI_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 0xdd );

	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	/* Test a block size that is larger than what the sector bitmap covers
	 */
	vhdi_test_file_set_vhd_media_size(
	 data,
	 data_size,
	 4 * 1048576 );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 512 + 32 ] ),
	 ( 2 * 1048576 ) + 512 );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 512 + 36 ] ),
	 0 );

	byte_stream_copy_from_uint32_big_endian(
	 &( data[ 512 + 36 ] ),
	 vhdi_test_file_calculate_vhd_checksum(
	  &( data[ 512 ] ),
	  1024 ) );

	result = vhdi_test_file_open_data(
	          &file,
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvhdi_file_read_buffer_at_offset(
	              file,
	              buffer,
	              512,
	              2 * 1048576,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_file_io_handle );

	memory_free(
	 data );
	memory_free(
	 parent_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_file_io_handle );

	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( parent_data != NULL )
	{
		memory_free(
		 parent_data );
	}
	return( 0 );
}

/* Writes data to a file
 * Returns 1 if successful or -1 on error
 */
static int vhdi_test_file_write_data(
            const char *filename,
            const uint8_t *data,
            size_t data_size )
{
	FILE *file_stream = NULL;
	size_t write_size = 0;

	file_stream = file_stream_open(
	               filename,
	               "wb" );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_size = fwrite(
	              data,
	              1,
	              data_size,
	              file_stream );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_size != data_size )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests opening and closing a file by name
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_open_by_name(
     void )
{
	uint8_t guid[ 16 ] = {
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x01 };

	const char *filename     = "vhdi_test_file_open.vhd";
	libcerror_error_t *error = NULL;
	libvhdi_file_t *file     = NULL;
	uint8_t *data            = NULL;
	size_t data_size         = 0;
	int result               = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int test_number          = 0;
#endif

	/* Initialize test
	 */
	data = vhdi_test_file_generate_vhd_fixed(
	        guid,
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = vhdi_test_file_write_data(
	          filename,
	          data,
	          data_size );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 data );

	data = NULL;

	result = libvhdi_file_initialize(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libvhdi_file_open(
	          NULL,
	          filename,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_open(
	          file,
	          NULL,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_open(
	          file,
	          "",
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_open(
	          file,
	          filename,
	          0,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_open(
	          file,
	          filename,
	          LIBVHDI_OPEN_WRITE,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_open(
	          file,
	          "vhdi_test_file_missing.vhd",
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VHDI_TEST_MEMORY )

	/* Test libvhdi_file_open with malloc failing
	 */
	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_file_open(
		          file,
		          filename,
		          LIBVHDI_OPEN_READ,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			break;
		}
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_file_close(
	          file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test libvhdi_file_close with memset failing in clearing the IO handle
	 */
	result = libvhdi_file_open(
	          file,
	          filename,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vhdi_test_memset_attempts_before_fail = 0;

	result = libvhdi_file_close(
	          file,
	          &error );

	if( vhdi_test_memset_attempts_before_fail != -1 )
	{
		vhdi_test_memset_attempts_before_fail = -1;
	}
	else
	{
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

	/* Test regular cases
	 */
	result = libvhdi_file_open(
	          file,
	          filename,
	          LIBVHDI_OPEN_READ,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vhdi_test_file_read_byte_at_offset(
	          file,
	          512,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0xbb );

	result = libvhdi_file_close(
	          file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libvhdi_file_free(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 filename );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libvhdi_file_free(
		 &file,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	remove(
	 filename );

	return( 0 );
}

/* Tests opening damaged images
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_open_damaged_images(
     void )
{
	/* The image type: 0 => VHD dynamic and 1 => VHDX
	 * the offset of the byte to change and its value
	 */
	struct
	{
		int image_type;
		size_t offset;
		uint8_t value;
	}
	damage[ ] = {
		/* VHD file footer signature
		 */
		{ 0, 6656, 0 },
		/* VHD dynamic disk header signature
		 */
		{ 0, 512, 0 },
		/* VHD dynamic disk header block size of 0
		 */
		{ 0, 512 + 34, 0 },
		/* VHDX first and second image header signature
		 */
		{ 1, 0x10000, 0 },
		{ 1, 0x20000, 0 },
		/* VHDX first and second region table signature
		 */
		{ 1, 0x30000, 0 },
		{ 1, 0x40000, 0 },
		/* VHDX metadata region type identifier, table signature and item offset
		 */
		{ 1, 0x30000 + 16, 0 },
		{ 1, 0x50000, 0 },
		{ 1, 0x50000 + 48 + 2, 0x7f },
		/* VHDX block allocation table region type identifier
		 */
		{ 1, 0x30000 + 48, 0 },
		/* VHDX file parameters block size and logical sector size
		 */
		{ 1, 0x60000 + 2, 0 },
		{ 1, 0x60000 + 128 + 1, 0 },
		/* VHDX block size of 1.5 MiB, for which the number of entries per chunk is unsupported
		 */
		{ 1, 0x60000 + 2, 0x18 },
		/* VHDX without logical sector size metadata item
		 */
		{ 1, 0x50000 + 32 + 64, 0 } };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvhdi_file_t *file             = NULL;
	uint8_t *data                    = NULL;
	size_t data_size                 = 0;
	int damage_index                 = 0;
	int result                       = 0;

	for( damage_index = 0;
	     damage_index < (int) ( sizeof( damage ) / sizeof( damage[ 0 ] ) );
	     damage_index++ )
	{
		if( damage[ damage_index ].image_type == 0 )
		{
			data = vhdi_test_file_generate_vhd_dynamic(
			        &data_size );
		}
		else
		{
			data = vhdi_test_file_generate_vhdx(
			        0,
			        0,
			        &data_size );
		}
		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "data",
		 data );

		data[ damage[ damage_index ].offset ] = damage[ damage_index ].value;

		if( ( damage[ damage_index ].image_type == 1 )
		 && ( damage[ damage_index ].offset >= 0x30010 )
		 && ( damage[ damage_index ].offset < 0x40000 ) )
		{
			vhdi_test_file_set_region_table_checksum(
			 &( data[ 0x30000 ] ) );
		}
		result = vhdi_test_file_open_data(
		          &file,
		          &file_io_handle,
		          data,
		          data_size,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		memory_free(
		 data );

		data = NULL;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* The test file IO handle, which fails a specific operation
 */
typedef struct vhdi_test_file_io_handle vhdi_test_file_io_handle_t;

struct vhdi_test_file_io_handle
{
	const uint8_t *data;
	size_t data_size;
	off64_t offset;
	int is_open;
	int reads_before_fail;
	int fail_open;
	int fail_close;
	int fail_is_open;
	int fail_get_size;
	int fail_seek_end;
};

static int vhdi_test_file_io_handle_open(
            intptr_t *io_handle,
            int access_flags VHDI_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error VHDI_TEST_ATTRIBUTE_UNUSED )
{
	VHDI_TEST_UNREFERENCED_PARAMETER( access_flags )
	VHDI_TEST_UNREFERENCED_PARAMETER( error )

	if( ( (vhdi_test_file_io_handle_t *) io_handle )->fail_open != 0 )
	{
		return( -1 );
	}
	( (vhdi_test_file_io_handle_t *) io_handle )->is_open = 1;

	return( 1 );
}

static int vhdi_test_file_io_handle_close(
            intptr_t *io_handle,
            libcerror_error_t **error VHDI_TEST_ATTRIBUTE_UNUSED )
{
	VHDI_TEST_UNREFERENCED_PARAMETER( error )

	( (vhdi_test_file_io_handle_t *) io_handle )->is_open = 0;

	if( ( (vhdi_test_file_io_handle_t *) io_handle )->fail_close != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

static ssize_t vhdi_test_file_io_handle_read(
                intptr_t *io_handle,
                uint8_t *buffer,
                size_t size,
                libcerror_error_t **error VHDI_TEST_ATTRIBUTE_UNUSED )
{
	vhdi_test_file_io_handle_t *test_io_handle = (vhdi_test_file_io_handle_t *) io_handle;

	VHDI_TEST_UNREFERENCED_PARAMETER( error )

	if( test_io_handle->reads_before_fail == 0 )
	{
		return( -1 );
	}
	else if( test_io_handle->reads_before_fail > 0 )
	{
		test_io_handle->reads_before_fail--;
	}
	if( (size64_t) test_io_handle->offset >= (size64_t) test_io_handle->data_size )
	{
		return( 0 );
	}
	if( size > ( test_io_handle->data_size - (size_t) test_io_handle->offset ) )
	{
		size = test_io_handle->data_size - (size_t) test_io_handle->offset;
	}
	if( memory_copy(
	     buffer,
	     &( test_io_handle->data[ test_io_handle->offset ] ),
	     size ) == NULL )
	{
		return( -1 );
	}
	test_io_handle->offset += (off64_t) size;

	return( (ssize_t) size );
}

static off64_t vhdi_test_file_io_handle_seek_offset(
                intptr_t *io_handle,
                off64_t offset,
                int whence,
                libcerror_error_t **error VHDI_TEST_ATTRIBUTE_UNUSED )
{
	vhdi_test_file_io_handle_t *test_io_handle = (vhdi_test_file_io_handle_t *) io_handle;

	VHDI_TEST_UNREFERENCED_PARAMETER( error )

	if( whence == SEEK_CUR )
	{
		offset += test_io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		if( test_io_handle->fail_seek_end != 0 )
		{
			return( -1 );
		}
		offset += (off64_t) test_io_handle->data_size;
	}
	test_io_handle->offset = offset;

	return( offset );
}

static int vhdi_test_file_io_handle_is_open(
            intptr_t *io_handle,
            libcerror_error_t **error VHDI_TEST_ATTRIBUTE_UNUSED )
{
	VHDI_TEST_UNREFERENCED_PARAMETER( error )

	if( ( (vhdi_test_file_io_handle_t *) io_handle )->fail_is_open != 0 )
	{
		return( -1 );
	}
	return( ( (vhdi_test_file_io_handle_t *) io_handle )->is_open );
}

static int vhdi_test_file_io_handle_get_size(
            intptr_t *io_handle,
            size64_t *size,
            libcerror_error_t **error VHDI_TEST_ATTRIBUTE_UNUSED )
{
	VHDI_TEST_UNREFERENCED_PARAMETER( error )

	if( ( (vhdi_test_file_io_handle_t *) io_handle )->fail_get_size != 0 )
	{
		return( -1 );
	}
	*size = (size64_t) ( (vhdi_test_file_io_handle_t *) io_handle )->data_size;

	return( 1 );
}

/* Tests opening and reading with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_failing_file_io_handle(
     void )
{
	uint8_t buffer[ 1024 ];

	vhdi_test_file_io_handle_t test_io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvhdi_file_t *file             = NULL;
	libvhdi_file_t *parent_file      = NULL;
	libbfio_handle_t *parent_handle  = NULL;
	uint8_t *data                    = NULL;
	uint8_t *parent_data             = NULL;
	size_t data_size                 = 0;
	size_t parent_data_size          = 0;
	ssize_t read_count               = 0;
	int image_type                   = 0;
	int number_of_reads              = 0;
	int result                       = 0;

	parent_data = vhdi_test_file_generate_vhdx(
	               0,
	               0,
	               &parent_data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_data",
	 parent_data );

	result = vhdi_test_file_open_data(
	          &parent_file,
	          &parent_handle,
	          parent_data,
	          parent_data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The image type: 0 => VHD dynamic and 1 => VHDX differential
	 */
	for( image_type = 0;
	     image_type <= 1;
	     image_type++ )
	{
		if( image_type == 0 )
		{
			data = vhdi_test_file_generate_vhd_dynamic(
			        &data_size );
		}
		else
		{
			data = vhdi_test_file_generate_vhdx(
			        2,
			        1,
			        &data_size );
		}
		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "data",
		 data );

		if( memory_set(
		     &test_io_handle,
		     0,
		     sizeof( vhdi_test_file_io_handle_t ) ) == NULL )
		{
			goto on_error;
		}
		test_io_handle.data      = data;
		test_io_handle.data_size = data_size;

		result = libbfio_handle_initialize(
		          &file_io_handle,
		          (intptr_t *) &test_io_handle,
		          NULL,
		          NULL,
		          &vhdi_test_file_io_handle_open,
		          &vhdi_test_file_io_handle_close,
		          &vhdi_test_file_io_handle_read,
		          NULL,
		          &vhdi_test_file_io_handle_seek_offset,
		          NULL,
		          &vhdi_test_file_io_handle_is_open,
		          &vhdi_test_file_io_handle_get_size,
		          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvhdi_file_initialize(
		          &file,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Fail to determine if open, to open and to retrieve the size
		 */
		for( number_of_reads = 0;
		     number_of_reads < 3;
		     number_of_reads++ )
		{
			test_io_handle.fail_is_open      = ( number_of_reads == 0 );
			test_io_handle.fail_open         = ( number_of_reads == 1 );
			test_io_handle.fail_get_size     = ( number_of_reads == 2 );
			test_io_handle.reads_before_fail = -1;

			result = libvhdi_file_open_file_io_handle(
			          file,
			          file_io_handle,
			          LIBVHDI_OPEN_READ,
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
		}
		test_io_handle.fail_get_size = 0;

		/* Fail every read of open and of the first read of the media data
		 */
		for( number_of_reads = 0;
		     number_of_reads < 64;
		     number_of_reads++ )
		{
			test_io_handle.reads_before_fail = number_of_reads;

			result = libvhdi_file_open_file_io_handle(
			          file,
			          file_io_handle,
			          LIBVHDI_OPEN_READ,
			          &error );

			if( result != 1 )
			{
				VHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				VHDI_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );

				VHDI_TEST_ASSERT_EQUAL_INT(
				 "test_io_handle.is_open",
				 test_io_handle.is_open,
				 0 );

				continue;
			}
			if( image_type == 1 )
			{
				result = libvhdi_file_set_parent_file(
				          file,
				          parent_file,
				          &error );

				VHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			/* Read data of the block that is partially stored in the image
			 */
			read_count = libvhdi_file_read_buffer_at_offset(
			              file,
			              buffer,
			              1024,
			              ( image_type == 0 ) ? 0 : ( 2 * 1048576 ),
			              &error );

			if( read_count != 1024 )
			{
				VHDI_TEST_ASSERT_EQUAL_SSIZE(
				 "read_count",
				 read_count,
				 (ssize_t) -1 );

				VHDI_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			result = libvhdi_file_close(
			          file,
			          &error );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = libvhdi_file_free(
			          &file,
			          &error );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libvhdi_file_initialize(
			          &file,
			          &error );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( read_count == 1024 )
			{
				break;
			}
		}
		VHDI_TEST_ASSERT_LESS_THAN_INT(
		 "number_of_reads",
		 number_of_reads,
		 64 );

		VHDI_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_reads",
		 number_of_reads,
		 3 );

		VHDI_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 0 ]",
		 buffer[ 0 ],
		 0xcc );

		/* Fail to close
		 */
		test_io_handle.reads_before_fail = -1;

		result = libvhdi_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBVHDI_OPEN_READ,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		test_io_handle.fail_close = 1;

		result = libvhdi_file_free(
		          &file,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		test_io_handle.fail_close = 0;

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_free(
		 data );

		data = NULL;
	}
	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_handle );

	memory_free(
	 parent_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_handle );

	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( parent_data != NULL )
	{
		memory_free(
		 parent_data );
	}
	return( 0 );
}

/* Tests checking the file signature of short data and with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_check_file_signature(
     void )
{
	/* The size of the data, its signature offset and the expected result
	 */
	static const int cases[ 7 ][ 3 ] = {
		{ 1024, 0, 1 },
		{ 1024, 512, 1 },
		{ 1024, -1, 0 },
		{ 4, -1, 0 },
		{ 512, 0, 0 },
		{ 515, 3, 1 },
		{ 0, -1, 0 } };

	const char *filename = "vhdi_test_file_signature.vhd";
	uint8_t data[ 1024 ];

	vhdi_test_file_io_handle_t test_io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	const char *signature            = NULL;
	int case_index                   = 0;
	int result                       = 0;

#if defined( HAVE_VHDI_TEST_MEMORY )
	int test_number                  = 0;
#endif

	for( case_index = 0;
	     case_index < 7;
	     case_index++ )
	{
		if( memory_set(
		     data,
		     0,
		     1024 ) == NULL )
		{
			goto on_error;
		}
		if( cases[ case_index ][ 1 ] >= 0 )
		{
			signature = ( cases[ case_index ][ 1 ] == 0 ) ? "vhdxfile" : "conectix";

			if( memory_copy(
			     &( data[ cases[ case_index ][ 1 ] ] ),
			     signature,
			     8 ) == NULL )
			{
				goto on_error;
			}
		}
		result = vhdi_test_file_write_data(
		          filename,
		          data,
		          (size_t) cases[ case_index ][ 0 ] );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvhdi_check_file_signature(
		          filename,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 cases[ case_index ][ 2 ] );

		if( result == -1 )
		{
			VHDI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	remove(
	 filename );

	result = libvhdi_check_file_signature(
	          filename,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test with a file IO handle that fails
	 */
	if( memory_set(
	     &test_io_handle,
	     0,
	     sizeof( vhdi_test_file_io_handle_t ) ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	test_io_handle.data      = data;
	test_io_handle.data_size = 1024;

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &test_io_handle,
	          NULL,
	          NULL,
	          &vhdi_test_file_io_handle_open,
	          &vhdi_test_file_io_handle_close,
	          &vhdi_test_file_io_handle_read,
	          NULL,
	          &vhdi_test_file_io_handle_seek_offset,
	          NULL,
	          &vhdi_test_file_io_handle_is_open,
	          &vhdi_test_file_io_handle_get_size,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Fail to determine if open, to open, to retrieve the size, to read the
	 * signature at the start and at the end, to close and to seek the end
	 */
	for( case_index = 0;
	     case_index < 7;
	     case_index++ )
	{
		test_io_handle.fail_is_open      = ( case_index == 0 );
		test_io_handle.fail_open         = ( case_index == 1 );
		test_io_handle.fail_get_size     = ( case_index == 2 );
		test_io_handle.reads_before_fail = ( case_index == 3 ) ? 0 : ( ( case_index == 4 ) ? 1 : -1 );
		test_io_handle.fail_close        = ( case_index == 5 );
		test_io_handle.fail_seek_end     = ( case_index == 6 );

		result = libvhdi_check_file_signature_file_io_handle(
		          file_io_handle,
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
	}
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_VHDI_TEST_MEMORY )

	/* Test libvhdi_check_file_signature with malloc failing
	 */
	result = vhdi_test_file_write_data(
	          filename,
	          data,
	          1024 );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		vhdi_test_malloc_attempts_before_fail = test_number;

		result = libvhdi_check_file_signature(
		          filename,
		          &error );

		if( vhdi_test_malloc_attempts_before_fail != -1 )
		{
			vhdi_test_malloc_attempts_before_fail = -1;

			break;
		}
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 filename );

#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	remove(
	 filename );

	return( 0 );
}

#if defined( HAVE_VHDI_TEST_MEMORY )

/* Tests opening and reading with memory functions that fail
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_failing_memory(
     void )
{
	int *attempts_before_fail[ 4 ] = {
		&vhdi_test_malloc_attempts_before_fail,
		&vhdi_test_memset_attempts_before_fail,
		&vhdi_test_memcpy_attempts_before_fail,
		&vhdi_test_realloc_attempts_before_fail };

	uint8_t buffer[ 1024 ];

	libbfio_handle_t *file_io_handle        = NULL;
	libbfio_handle_t *parent_file_io_handle = NULL;
	libcerror_error_t *error                = NULL;
	libvhdi_file_t *file                    = NULL;
	libvhdi_file_t *parent_file             = NULL;
	uint8_t *data                           = NULL;
	uint8_t *parent_data                    = NULL;
	size_t data_size                        = 0;
	size_t parent_data_size                 = 0;
	ssize_t read_count                      = 0;
	int function_index                      = 0;
	int image_type                          = 0;
	int result                              = 0;
	int test_number                         = 0;

	parent_data = vhdi_test_file_generate_vhdx(
	               0,
	               0,
	               &parent_data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_data",
	 parent_data );

	result = vhdi_test_file_open_data(
	          &parent_file,
	          &parent_file_io_handle,
	          parent_data,
	          parent_data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The image type: 0 => VHD dynamic and 1 => VHDX differential
	 */
	for( image_type = 0;
	     image_type <= 1;
	     image_type++ )
	{
		if( image_type == 0 )
		{
			data = vhdi_test_file_generate_vhd_dynamic(
			        &data_size );
		}
		else
		{
			data = vhdi_test_file_generate_vhdx(
			        2,
			        1,
			        &data_size );
		}
		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "data",
		 data );

		result = vhdi_test_open_file_io_handle(
		          &file_io_handle,
		          data,
		          data_size,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( function_index = 0;
		     function_index < 4;
		     function_index++ )
		{
#if !defined( OPTIMIZATION_DISABLED )
			/* The compiler can replace calls to memset and memcpy with inline
			 * code or remove the check of their return value
			 */
			if( ( function_index == 1 )
			 || ( function_index == 2 ) )
			{
				continue;
			}
#endif
			/* Fail every call of open
			 */
			for( test_number = 0;
			     test_number < 512;
			     test_number++ )
			{
				result = libvhdi_file_initialize(
				          &file,
				          &error );

				VHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*( attempts_before_fail[ function_index ] ) = test_number;

				result = libvhdi_file_open_file_io_handle(
				          file,
				          file_io_handle,
				          LIBVHDI_OPEN_READ,
				          &error );

				if( *( attempts_before_fail[ function_index ] ) != -1 )
				{
					*( attempts_before_fail[ function_index ] ) = -1;

					VHDI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					result = libvhdi_file_free(
					          &file,
					          &error );

					VHDI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					break;
				}
				VHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				VHDI_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );

				result = libvhdi_file_free(
				          &file,
				          &error );

				VHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			VHDI_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 512 );

			/* Fail every call of the first read
			 */
			for( test_number = 0;
			     test_number < 512;
			     test_number++ )
			{
				result = libvhdi_file_initialize(
				          &file,
				          &error );

				VHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libvhdi_file_open_file_io_handle(
				          file,
				          file_io_handle,
				          LIBVHDI_OPEN_READ,
				          &error );

				VHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( image_type == 1 )
				{
					result = libvhdi_file_set_parent_file(
					          file,
					          parent_file,
					          &error );

					VHDI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				*( attempts_before_fail[ function_index ] ) = test_number;

				read_count = libvhdi_file_read_buffer_at_offset(
				              file,
				              buffer,
				              1024,
				              ( image_type == 0 ) ? 0 : ( 2 * 1048576 ),
				              &error );

				result = ( *( attempts_before_fail[ function_index ] ) != -1 );

				*( attempts_before_fail[ function_index ] ) = -1;

				if( result != 0 )
				{
					VHDI_TEST_ASSERT_EQUAL_SSIZE(
					 "read_count",
					 read_count,
					 (ssize_t) 1024 );
				}
				else
				{
					VHDI_TEST_ASSERT_EQUAL_SSIZE(
					 "read_count",
					 read_count,
					 (ssize_t) -1 );

					VHDI_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				result = libvhdi_file_free(
				          &file,
				          &error );

				VHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( read_count == 1024 )
				{
					break;
				}
			}
			VHDI_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 512 );
		}
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_free(
		 data );

		data = NULL;
	}
	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_file_io_handle );

	memory_free(
	 parent_data );

	return( 1 );

on_error:
	vhdi_test_malloc_attempts_before_fail  = -1;
	vhdi_test_memset_attempts_before_fail  = -1;
	vhdi_test_memcpy_attempts_before_fail  = -1;
	vhdi_test_realloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_file_io_handle );

	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( parent_data != NULL )
	{
		memory_free(
		 parent_data );
	}
	return( 0 );
}

#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

#define VHDI_TEST_FILE_NUMBER_OF_LOCKING_FUNCTIONS	16

/* Calls one of the file functions that use the read/write lock
 * Returns the result of the function, where -1 represents an error
 */
static int vhdi_test_file_call_function(
            int function_index,
            libvhdi_file_t *file,
            libvhdi_file_t *parent_file,
            libcerror_error_t **error )
{
	uint8_t data[ 64 ];
	uint16_t utf16_string[ 32 ];

	size64_t size64   = 0;
	size_t size       = 0;
	off64_t offset    = 0;
	uint32_t value_32 = 0;
	uint16_t major    = 0;
	uint16_t minor    = 0;
	int value         = 0;

	switch( function_index )
	{
		case 0:
			return( libvhdi_file_get_file_type( file, &value, error ) );

		case 1:
			return( libvhdi_file_get_format_version( file, &major, &minor, error ) );

		case 2:
			return( libvhdi_file_get_disk_type( file, &value_32, error ) );

		case 3:
			return( libvhdi_file_get_media_size( file, &size64, error ) );

		case 4:
			return( libvhdi_file_get_bytes_per_sector( file, &value_32, error ) );

		case 5:
			return( libvhdi_file_get_identifier( file, data, 16, error ) );

		case 6:
			return( libvhdi_file_get_parent_identifier( file, data, 16, error ) );

		case 7:
			return( libvhdi_file_get_utf8_parent_filename_size( file, &size, error ) );

		case 8:
			return( libvhdi_file_get_utf8_parent_filename( file, data, 64, error ) );

		case 9:
			return( libvhdi_file_get_utf16_parent_filename_size( file, &size, error ) );

		case 10:
			return( libvhdi_file_get_utf16_parent_filename( file, utf16_string, 32, error ) );

		case 11:
			return( libvhdi_file_get_offset( file, &offset, error ) );

		case 12:
			return( (int) libvhdi_file_seek_offset( file, 0, SEEK_SET, error ) );

		case 13:
			return( (int) libvhdi_file_read_buffer( file, data, 64, error ) );

		case 14:
			return( (int) libvhdi_file_read_buffer_at_offset( file, data, 64, 0, error ) );

		case 15:
			return( libvhdi_file_set_parent_file( file, parent_file, error ) );
	}
	return( -2 );
}

/* Tests the file functions with internal values that are missing or already set
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_internal_file_values(
     void )
{
	uint8_t buffer[ 64 ];

	libbfio_handle_t *file_io_handle                 = NULL;
	libbfio_handle_t *parent_file_io_handle          = NULL;
	libcerror_error_t *error                         = NULL;
	libvhdi_file_t *file                             = NULL;
	libvhdi_file_t *parent_file                      = NULL;
	libvhdi_internal_file_t *internal_file           = NULL;
	libvhdi_block_allocation_table_t *saved_table    = NULL;
	libvhdi_io_handle_t *io_handle                   = NULL;
	libvhdi_metadata_values_t *metadata_values       = NULL;
	libvhdi_region_table_t *region_table             = NULL;
	libvhdi_region_table_t *empty_region_table         = NULL;
	libfcache_cache_t *block_descriptors_cache       = NULL;
	libfdata_vector_t *block_descriptors_vector      = NULL;
	libbfio_handle_t *saved_file_io_handle           = NULL;
	uint8_t *data                                    = NULL;
	uint8_t *parent_data                             = NULL;
	size_t data_size                                 = 0;
	size_t parent_data_size                          = 0;
	ssize_t read_count                               = 0;
	uint32_t block_size                              = 0;
	uint32_t bytes_per_sector                        = 0;
	int function_index                               = 0;
	int result                                       = 0;

	/* Initialize test
	 */
	parent_data = vhdi_test_file_generate_vhdx(
	               0,
	               0,
	               &parent_data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_data",
	 parent_data );

	result = vhdi_test_file_open_data(
	          &parent_file,
	          &parent_file_io_handle,
	          parent_data,
	          parent_data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data = vhdi_test_file_generate_vhdx(
	        2,
	        1,
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = vhdi_test_file_open_data(
	          &file,
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file = (libvhdi_internal_file_t *) file;
	io_handle     = internal_file->io_handle;

	/* Test functions with a missing IO handle
	 */
	internal_file->io_handle = NULL;

	for( function_index = 0;
	     function_index < VHDI_TEST_FILE_NUMBER_OF_LOCKING_FUNCTIONS;
	     function_index++ )
	{
		result = vhdi_test_file_call_function(
		          function_index,
		          file,
		          parent_file,
		          &error );

		internal_file->io_handle = io_handle;

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		internal_file->io_handle = NULL;
	}
	internal_file->io_handle = io_handle;

	/* Test functions with a missing file IO handle
	 */
	saved_file_io_handle = internal_file->file_io_handle;

	for( function_index = 11;
	     function_index <= 14;
	     function_index++ )
	{
		internal_file->file_io_handle = NULL;

		result = vhdi_test_file_call_function(
		          function_index,
		          file,
		          parent_file,
		          &error );

		internal_file->file_io_handle = saved_file_io_handle;

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test functions with missing metadata values and image header
	 */
	metadata_values = internal_file->metadata_values;

	for( function_index = 6;
	     function_index <= 10;
	     function_index++ )
	{
		internal_file->metadata_values = NULL;

		result = vhdi_test_file_call_function(
		          function_index,
		          file,
		          parent_file,
		          &error );

		internal_file->metadata_values = metadata_values;

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libvhdi_internal_file_read_buffer_from_file_io_handle
	 */
	result = libvhdi_file_set_parent_file(
	          file,
	          parent_file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvhdi_internal_file_read_buffer_from_file_io_handle(
	              NULL,
	              file_io_handle,
	              buffer,
	              64,
	              &error );

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	block_size       = io_handle->block_size;
	bytes_per_sector = io_handle->bytes_per_sector;

	for( function_index = 0;
	     function_index < 4;
	     function_index++ )
	{
		internal_file->io_handle    = ( function_index == 0 ) ? NULL : io_handle;
		io_handle->bytes_per_sector = ( function_index == 1 ) ? 0 : bytes_per_sector;
		io_handle->block_size       = ( function_index == 2 ) ? 0 : block_size;
		internal_file->current_offset = ( function_index == 3 ) ? -1 : 0;

		read_count = libvhdi_internal_file_read_buffer_from_file_io_handle(
		              internal_file,
		              file_io_handle,
		              buffer,
		              64,
		              &error );

		internal_file->io_handle      = io_handle;
		io_handle->bytes_per_sector   = bytes_per_sector;
		io_handle->block_size         = block_size;
		internal_file->current_offset = 0;

		VHDI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* A differential image cannot be read without its parent
	 */
	internal_file->parent_file = NULL;

	read_count = libvhdi_internal_file_read_buffer_from_file_io_handle(
	              internal_file,
	              file_io_handle,
	              buffer,
	              64,
	              &error );

	internal_file->parent_file = parent_file;

	VHDI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test libvhdi_file_signal_abort with a missing IO handle
	 */
	internal_file->io_handle = NULL;

	result = libvhdi_file_signal_abort(
	          file,
	          &error );

	internal_file->io_handle = io_handle;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvhdi_internal_file_seek_offset
	 */
	VHDI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) libvhdi_internal_file_seek_offset( NULL, 0, SEEK_SET, &error ),
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test libvhdi_internal_file_open_read with values already set
	 */
	result = libvhdi_internal_file_open_read(
	          internal_file,
	          file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_internal_file_open_read_image_header(
	          internal_file,
	          file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_internal_file_open_read_region_table(
	          internal_file,
	          file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_internal_file_open_read_metadata_values(
	          internal_file,
	          file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_internal_file_open_read_block_allocation_table(
	          internal_file,
	          file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libvhdi_internal_file_open_read_block_allocation_table with the
	 * vector or the cache already set and values missing
	 */
	saved_table              = internal_file->block_allocation_table;
	block_descriptors_vector = internal_file->block_descriptors_vector;
	block_descriptors_cache  = internal_file->block_descriptors_cache;
	region_table             = internal_file->region_table;

	/* A region table without entries
	 */
	result = libvhdi_region_table_initialize(
	          &empty_region_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_index = 0;
	     function_index < 6;
	     function_index++ )
	{
		internal_file->block_allocation_table   = NULL;
		internal_file->block_descriptors_vector = ( function_index == 0 ) ? block_descriptors_vector : NULL;
		internal_file->block_descriptors_cache  = ( function_index == 1 ) ? block_descriptors_cache : NULL;
		io_handle->block_size                   = ( function_index == 2 ) ? 0 : block_size;
		internal_file->metadata_values          = ( function_index == 3 ) ? NULL : metadata_values;
		internal_file->region_table             = ( function_index == 4 ) ? NULL : empty_region_table;

		result = libvhdi_internal_file_open_read_block_allocation_table(
		          internal_file,
		          file_io_handle,
		          &error );

		internal_file->block_allocation_table   = saved_table;
		internal_file->block_descriptors_vector = block_descriptors_vector;
		internal_file->block_descriptors_cache  = block_descriptors_cache;
		io_handle->block_size                   = block_size;
		internal_file->metadata_values          = metadata_values;
		internal_file->region_table             = region_table;

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libvhdi_internal_file_open_read_metadata_values without a
	 * region table and with a region table without entries
	 */
	for( function_index = 0;
	     function_index < 2;
	     function_index++ )
	{
		internal_file->metadata_values = NULL;
		internal_file->region_table    = ( function_index == 0 ) ? NULL : empty_region_table;

		result = libvhdi_internal_file_open_read_metadata_values(
		          internal_file,
		          file_io_handle,
		          &error );

		internal_file->metadata_values = metadata_values;
		internal_file->region_table    = region_table;

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test functions with a NULL file or a missing IO handle
	 */
	internal_file->io_handle = NULL;

	for( function_index = 0;
	     function_index < 10;
	     function_index++ )
	{
		libvhdi_internal_file_t *test_file = ( function_index < 5 ) ? NULL : internal_file;

		switch( function_index % 5 )
		{
			case 0:
				result = libvhdi_internal_file_open_read( test_file, file_io_handle, &error );
				break;

			case 1:
				result = libvhdi_internal_file_open_read_dynamic_disk_header( test_file, file_io_handle, &error );
				break;

			case 2:
				result = libvhdi_internal_file_open_read_metadata_values( test_file, file_io_handle, &error );
				break;

			case 3:
				result = libvhdi_internal_file_open_read_block_allocation_table( test_file, file_io_handle, &error );
				break;

			default:
				result = (int) libvhdi_internal_file_seek_offset( test_file, 0, SEEK_SET, &error );
				break;
		}
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	internal_file->io_handle = io_handle;

	result = libvhdi_internal_file_open_read_image_header(
	          NULL,
	          file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_internal_file_open_read_region_table(
	          NULL,
	          file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvhdi_region_table_free(
	          &empty_region_table,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	/* Test libvhdi_internal_file_open_read_dynamic_disk_header with the
	 * dynamic disk header already set
	 */
	memory_free(
	 data );

	data = vhdi_test_file_generate_vhd_dynamic(
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = vhdi_test_file_open_data(
	          &file,
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvhdi_internal_file_open_read_dynamic_disk_header(
	          (libvhdi_internal_file_t *) file,
	          file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_file_io_handle );

	memory_free(
	 data );
	memory_free(
	 parent_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_region_table != NULL )
	{
		libvhdi_region_table_free(
		 &empty_region_table,
		 NULL );
	}
	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_file_io_handle );

	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( parent_data != NULL )
	{
		memory_free(
		 parent_data );
	}
	return( 0 );
}

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_LIBVHDI_MULTI_THREAD_SUPPORT )

/* Tests the file functions with read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_failing_read_write_lock(
     void )
{
	int *attempts_before_fail[ 3 ] = {
		&vhdi_test_pthread_rwlock_rdlock_attempts_before_fail,
		&vhdi_test_pthread_rwlock_wrlock_attempts_before_fail,
		&vhdi_test_pthread_rwlock_unlock_attempts_before_fail };

	libbfio_handle_t *file_io_handle        = NULL;
	libbfio_handle_t *parent_file_io_handle = NULL;
	libcerror_error_t *error                = NULL;
	libvhdi_file_t *file                    = NULL;
	libvhdi_file_t *parent_file             = NULL;
	uint8_t *data                           = NULL;
	uint8_t *parent_data                    = NULL;
	size_t data_size                        = 0;
	size_t parent_data_size                 = 0;
	int function_index                      = 0;
	int lock_index                          = 0;
	int number_of_failures                  = 0;
	int result                              = 0;
	int test_number                         = 0;

	/* Initialize test
	 */
	parent_data = vhdi_test_file_generate_vhdx(
	               0,
	               0,
	               &parent_data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "parent_data",
	 parent_data );

	result = vhdi_test_file_open_data(
	          &parent_file,
	          &parent_file_io_handle,
	          parent_data,
	          parent_data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data = vhdi_test_file_generate_vhdx(
	        2,
	        1,
	        &data_size );

	VHDI_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = vhdi_test_file_open_data(
	          &file,
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Function 15, set parent file, needs to be the first function since
	 * the read functions require the parent to be set
	 */
	for( function_index = VHDI_TEST_FILE_NUMBER_OF_LOCKING_FUNCTIONS - 1;
	     function_index >= 0;
	     function_index-- )
	{
		number_of_failures = 0;

		for( lock_index = 0;
		     lock_index < 3;
		     lock_index++ )
		{
			for( test_number = 0;
			     test_number < 8;
			     test_number++ )
			{
				/* Set parent file requires a file without a parent
				 */
				( (libvhdi_internal_file_t *) file )->parent_file = ( function_index == 15 ) ? NULL : parent_file;

				*( attempts_before_fail[ lock_index ] ) = test_number;

				result = vhdi_test_file_call_function(
				          function_index,
				          file,
				          parent_file,
				          &error );

				if( *( attempts_before_fail[ lock_index ] ) != -1 )
				{
					*( attempts_before_fail[ lock_index ] ) = -1;

					VHDI_TEST_ASSERT_NOT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					break;
				}
				number_of_failures++;

				VHDI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				VHDI_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
		/* Each function grabs and releases the lock
		 */
		VHDI_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_failures",
		 number_of_failures,
		 1 );
	}
	/* Test libvhdi_file_close with the lock functions failing
	 */
	vhdi_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libvhdi_file_close(
	          file,
	          &error );

	vhdi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	vhdi_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvhdi_file_close(
	          file,
	          &error );

	vhdi_test_pthread_rwlock_unlock_attempts_before_fail = -1;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libvhdi_file_free(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libvhdi_file_initialize with the lock initialization failing
	 */
	vhdi_test_pthread_rwlock_init_attempts_before_fail = 0;

	result = libvhdi_file_initialize(
	          &file,
	          &error );

	vhdi_test_pthread_rwlock_init_attempts_before_fail = -1;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	libcerror_error_free(
	 &error );

	/* Test libvhdi_file_free with the lock destruction failing
	 */
	result = libvhdi_file_initialize(
	          &file,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vhdi_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libvhdi_file_free(
	          &file,
	          &error );

	vhdi_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VHDI_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VHDI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_file_io_handle );

	memory_free(
	 data );
	memory_free(
	 parent_data );

	return( 1 );

on_error:
	vhdi_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	vhdi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	vhdi_test_pthread_rwlock_unlock_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vhdi_test_file_free_data(
	 &file,
	 &file_io_handle );

	vhdi_test_file_free_data(
	 &parent_file,
	 &parent_file_io_handle );

	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( parent_data != NULL )
	{
		memory_free(
		 parent_data );
	}
	return( 0 );
}

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_LIBVHDI_MULTI_THREAD_SUPPORT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_BINDTEXTDOMAIN )

/* Tests the libvhdi_file_initialize function with bindtextdomain failing
 * This test needs to run before the library is initialized
 * Returns 1 if successful or 0 if not
 */
int vhdi_test_file_initialize_with_failing_bindtextdomain(
     void )
{
	libcerror_error_t *error = NULL;
	libvhdi_file_t *file     = NULL;
	int result               = 0;

	vhdi_test_bindtextdomain_attempts_before_fail = 0;

	result = libvhdi_file_initialize(
	          &file,
	          &error );

	if( vhdi_test_bindtextdomain_attempts_before_fail != -1 )
	{
		vhdi_test_bindtextdomain_attempts_before_fail = -1;

		libvhdi_file_free(
		 &file,
		 NULL );
	}
	else
	{
		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VHDI_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		VHDI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libvhdi_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_BINDTEXTDOMAIN ) */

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
	libcerror_error_t *error    = NULL;
	libvhdi_file_t *file        = NULL;
	libvhdi_file_t *parent_file = NULL;
	system_character_t *source  = NULL;
	system_integer_t option     = 0;
	int result                  = 0;

	while( ( option = vhdi_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( VHDI_TEST_FILE_VERBOSE )
	libvhdi_notify_set_verbose(
	 1 );
	libvhdi_notify_set_stream(
	 stderr,
	 NULL );
#endif

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_BINDTEXTDOMAIN )

	VHDI_TEST_RUN(
	 "libvhdi_file_initialize",
	 vhdi_test_file_initialize_with_failing_bindtextdomain );

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_BINDTEXTDOMAIN ) */

	VHDI_TEST_RUN(
	 "libvhdi_file_initialize",
	 vhdi_test_file_initialize );

	VHDI_TEST_RUN(
	 "libvhdi_file_free",
	 vhdi_test_file_free );

	VHDI_TEST_RUN(
	 "libvhdi_file_open_file_io_handle",
	 vhdi_test_file_open_file_io_handle );

	VHDI_TEST_RUN(
	 "libvhdi_file_set_parent_file",
	 vhdi_test_file_set_parent_file );

	VHDI_TEST_RUN(
	 "libvhdi_file_read_buffer",
	 vhdi_test_file_read_images );

	VHDI_TEST_RUN(
	 "libvhdi_check_file_signature_file_io_handle",
	 vhdi_test_file_check_file_signature );

	VHDI_TEST_RUN(
	 "libvhdi_file_open",
	 vhdi_test_file_open_by_name );

	VHDI_TEST_RUN(
	 "libvhdi_file_open_file_io_handle",
	 vhdi_test_file_open_damaged_images );

	VHDI_TEST_RUN(
	 "libvhdi_file_open_file_io_handle",
	 vhdi_test_file_failing_file_io_handle );

#if defined( HAVE_VHDI_TEST_MEMORY )

	VHDI_TEST_RUN(
	 "libvhdi_file_open_file_io_handle",
	 vhdi_test_file_failing_memory );

#endif /* defined( HAVE_VHDI_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

	VHDI_TEST_RUN(
	 "libvhdi_internal_file_open_read",
	 vhdi_test_internal_file_values );

#if defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_LIBVHDI_MULTI_THREAD_SUPPORT )

	VHDI_TEST_RUN(
	 "libvhdi_file_free",
	 vhdi_test_file_failing_read_write_lock );

#endif /* defined( VHDI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && defined( HAVE_LIBVHDI_MULTI_THREAD_SUPPORT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_open",
		 vhdi_test_file_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_open_wide",
		 vhdi_test_file_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		VHDI_TEST_RUN(
		 "libvhdi_file_close",
		 vhdi_test_file_close );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_open_close",
		 vhdi_test_file_open_close,
		 source );

		/* Initialize test
		 */
		result = vhdi_test_file_open_source(
		          &file,
		          source,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        VHDI_TEST_ASSERT_IS_NOT_NULL(
	         "file",
	         file );

	        VHDI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = vhdi_test_file_open_parent_file(
		          &parent_file,
		          source,
		          file,
		          &error );

		VHDI_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

	        VHDI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_signal_abort",
		 vhdi_test_file_signal_abort,
		 file );

#if defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT )

		/* TODO: add tests for libvhdi_internal_file_open_read */

#endif /* defined( __GNUC__ ) && !defined( LIBVHDI_DLL_IMPORT ) */

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_read_buffer",
		 vhdi_test_file_read_buffer,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_read_buffer_at_offset",
		 vhdi_test_file_read_buffer_at_offset,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_seek_offset",
		 vhdi_test_file_seek_offset,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_offset",
		 vhdi_test_file_get_offset,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_file_type",
		 vhdi_test_file_get_file_type,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_format_version",
		 vhdi_test_file_get_format_version,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_media_size",
		 vhdi_test_file_get_media_size,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_bytes_per_sector",
		 vhdi_test_file_get_bytes_per_sector,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_disk_type",
		 vhdi_test_file_get_disk_type,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_identifier",
		 vhdi_test_file_get_identifier,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_parent_identifier",
		 vhdi_test_file_get_parent_identifier,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_utf8_parent_filename_size",
		 vhdi_test_file_get_utf8_parent_filename_size,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_utf8_parent_filename",
		 vhdi_test_file_get_utf8_parent_filename,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_utf16_parent_filename_size",
		 vhdi_test_file_get_utf16_parent_filename_size,
		 file );

		VHDI_TEST_RUN_WITH_ARGS(
		 "libvhdi_file_get_utf16_parent_filename",
		 vhdi_test_file_get_utf16_parent_filename,
		 file );

		/* Clean up
		 */
		result = vhdi_test_file_close_source(
		          &file,
		          &error );

		VHDI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VHDI_TEST_ASSERT_IS_NULL(
	         "file",
	         file );

	        VHDI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		if( parent_file != NULL )
		{
			result = vhdi_test_file_close_source(
			          &parent_file,
			          &error );

			VHDI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

		        VHDI_TEST_ASSERT_IS_NULL(
		         "error",
		         error );
		}
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		vhdi_test_file_close_source(
		 &file,
		 NULL );
	}
	if( parent_file != NULL )
	{
		vhdi_test_file_close_source(
		 &parent_file,
		 NULL );
	}
	return( EXIT_FAILURE );
}

